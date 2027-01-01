/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2027   Qwt contributors
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

/*
    Tests for the monotonic curve query API of QwtPlotCurve:

     - adjacentPoint() returns the index of the first sample beyond a
       coordinate in search direction, or -1 when there is none.
     - interpolatedValueAt() linearly interpolates the dependent coordinate
       and returns NaN when no finite result can be computed.

    Both ascending and descending monotonic series are supported for
    horizontal ( x ) and vertical ( y ) queries. Duplicate coordinates resolve
    to the last sample at that coordinate in search direction.
 */

#include <QtTest/QtTest>
#include <QApplication>
#include <QPointF>
#include <QRectF>
#include <QString>
#include <QVector>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>

#include <qwt_plot_curve.h>
#include <qwt_series_data.h>

namespace
{
double coordinateOf(const QPointF& point, Qt::Orientation orientation)
{
    return orientation == Qt::Horizontal ? point.x() : point.y();
}

double dependentOf(const QPointF& point, Qt::Orientation orientation)
{
    return orientation == Qt::Horizontal ? point.y() : point.x();
}

QString queryText(Qt::Orientation orientation, double value)
{
    const char* name = orientation == Qt::Horizontal ? "horizontal" : "vertical";
    return QString("%1 query at %2").arg(name).arg(value, 0, 'g', 17);
}

void verifyAdjacent(const QwtPlotCurve& curve, Qt::Orientation orientation, double value, int expected)
{
    const int actual = curve.adjacentPoint(orientation, value);

    QVERIFY2(actual == expected,
             qPrintable(queryText(orientation, value)
                        + QString(": adjacentPoint expected %1, got %2").arg(expected).arg(actual)));
}

void verifyInterpolated(const QwtPlotCurve& curve, Qt::Orientation orientation, double value, double expected)
{
    const double actual = curve.interpolatedValueAt(orientation, value);
    const QString context = queryText(orientation, value);

    if (std::isnan(expected)) {
        QVERIFY2(std::isnan(actual),
                 qPrintable(context + QString(": interpolatedValueAt expected NaN, got %1").arg(actual, 0, 'g', 17)));
        return;
    }

    QVERIFY2(std::isfinite(actual),
             qPrintable(context
                        + QString(": interpolatedValueAt expected %1, got non-finite %2")
                              .arg(expected, 0, 'g', 17)
                              .arg(actual, 0, 'g', 17)));

    const double tolerance = 1.0e-9 * std::max(1.0, std::fabs(expected));
    QVERIFY2(std::fabs(actual - expected) <= tolerance,
             qPrintable(context
                        + QString(": interpolatedValueAt expected %1, got %2")
                              .arg(expected, 0, 'g', 17)
                              .arg(actual, 0, 'g', 17)));
}

bool isDescending(const QVector<QPointF>& points, Qt::Orientation orientation)
{
    return coordinateOf(points.last(), orientation) < coordinateOf(points.first(), orientation);
}

// Linear scan reference for adjacentPoint(), including the duplicate coordinate rule
int linearAdjacentPoint(const QVector<QPointF>& points, Qt::Orientation orientation, double value)
{
    if (points.isEmpty())
        return -1;

    const bool descending = isDescending(points, orientation);
    for (int i = 0; i < points.size(); ++i) {
        const double coordinate = coordinateOf(points[ i ], orientation);
        if (descending ? (coordinate < value) : (coordinate > value))
            return i;
    }

    return -1;
}

// Linear scan reference for interpolatedValueAt(), including the duplicate coordinate rule
double linearInterpolatedValueAt(const QVector<QPointF>& points, Qt::Orientation orientation, double value)
{
    if (points.isEmpty() || !std::isfinite(value))
        return qQNaN();

    const double first = coordinateOf(points.first(), orientation);
    const double last = coordinateOf(points.last(), orientation);
    const double lower = std::min(first, last);
    const double upper = std::max(first, last);

    if (!(upper > lower) || value < lower || value > upper)
        return qQNaN();

    const bool descending = last < first;
    int index = -1;
    for (int i = 0; i < points.size(); ++i) {
        const double coordinate = coordinateOf(points[ i ], orientation);
        if (descending ? (coordinate < value) : (coordinate > value)) {
            index = i;
            break;
        }
    }

    if (index < 0) {
        // At or past the last sample: only an exact hit on the last coordinate is valid
        return value == last ? dependentOf(points.last(), orientation) : qQNaN();
    }

    if (index == 0)
        return qQNaN();

    const QPointF& p1 = points[ index - 1 ];
    const QPointF& p2 = points[ index ];

    const double c1 = coordinateOf(p1, orientation);
    const double c2 = coordinateOf(p2, orientation);
    if (c2 == c1)
        return qQNaN();

    const double t = (value - c1) / (c2 - c1);
    return dependentOf(p1, orientation) + t * (dependentOf(p2, orientation) - dependentOf(p1, orientation));
}

// Random monotonic series with duplicate coordinates; the independent coordinate
// grows in steps of 0, 0.25, 0.5, 1 or 2 ( plus an offset of 0.125 )
QVector<QPointF> makeMonotonicPoints(int count, bool descending, bool vertical, std::mt19937& rng)
{
    std::uniform_real_distribution<double> startDistribution(-5.0, 5.0);
    std::uniform_real_distribution<double> dependentDistribution(-100.0, 100.0);
    std::uniform_real_distribution<double> unitDistribution(0.0, 1.0);
    const double steps[] = { 0.25, 0.5, 1.0, 2.0 };

    QVector<double> independent;
    independent.reserve(count);

    double current = startDistribution(rng);
    independent.append(current);

    for (int i = 1; i < count; ++i) {
        const bool duplicate = unitDistribution(rng) < 0.25;
        if (!duplicate) {
            current += steps[ static_cast<size_t>(rng()) % 4 ];
            if (unitDistribution(rng) < 0.5)
                current += 0.125;
        }
        independent.append(current);
    }

    QVector<QPointF> points;
    points.reserve(count);

    for (int i = 0; i < count; ++i) {
        const double independentValue = independent[ descending ? count - 1 - i : i ];
        const double dependentValue = dependentDistribution(rng);
        if (vertical)
            points.append(QPointF(dependentValue, independentValue));
        else
            points.append(QPointF(independentValue, dependentValue));
    }

    return points;
}

/*
    Series that counts sample() calls. boundingRect() is O(1) and does not
    access samples, so the counter measures the query implementation only.
 */
class CountingSeries : public QwtSeriesData< QPointF >
{
public:
    explicit CountingSeries(size_t count) : m_count(count)
    {
    }

    size_t size() const override
    {
        return m_count;
    }

    QPointF sample(size_t index) const override
    {
        ++m_sampleCalls;

        const double x = static_cast<double>(index);
        return QPointF(x, 2.0 * x + 3.0);
    }

    QRectF boundingRect() const override
    {
        const double last = static_cast<double>(m_count - 1);
        return QRectF(0.0, 3.0, last, 2.0 * last);
    }

    void resetSampleCalls() const
    {
        m_sampleCalls = 0;
    }

    size_t sampleCalls() const
    {
        return m_sampleCalls;
    }

private:
    size_t m_count;
    mutable size_t m_sampleCalls = 0;
};

struct Query
{
    Qt::Orientation orientation;
    double value;
    int expectedIndex;
    double expectedValue;
};
}

class TestCurveQuery : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void horizontalAscending();
    void horizontalDescending();
    void verticalAscending();
    void verticalDescending();
    void emptyAndNullData();
    void singlePoint();
    void constantSpan();
    void duplicateCoordinates();
    void duplicateAtEndpoints();
    void nonFiniteValues();
    void overflowReturnsNaN();
    void allNonFiniteSamples();
    void mixedNonFiniteSamples_safe();
    void randomMonotonic_matchesLinearReference();
    void logarithmicComplexity();
};

void TestCurveQuery::horizontalAscending()
{
    QVector<QPointF> points;
    points << QPointF(0.0, 0.0) << QPointF(1.0, 10.0) << QPointF(2.0, 20.0) << QPointF(3.0, 30.0);

    QwtPlotCurve curve;
    curve.setSamples(points);

    verifyAdjacent(curve, Qt::Horizontal, -1.0, 0);
    verifyAdjacent(curve, Qt::Horizontal, 0.0, 1);
    verifyAdjacent(curve, Qt::Horizontal, 0.5, 1);
    verifyAdjacent(curve, Qt::Horizontal, 1.0, 2);
    verifyAdjacent(curve, Qt::Horizontal, 2.5, 3);
    verifyAdjacent(curve, Qt::Horizontal, 3.0, -1);
    verifyAdjacent(curve, Qt::Horizontal, 4.0, -1);

    verifyInterpolated(curve, Qt::Horizontal, -1.0, qQNaN());
    verifyInterpolated(curve, Qt::Horizontal, -0.001, qQNaN());
    verifyInterpolated(curve, Qt::Horizontal, 0.0, 0.0);
    verifyInterpolated(curve, Qt::Horizontal, 0.5, 5.0);
    verifyInterpolated(curve, Qt::Horizontal, 1.0, 10.0);
    verifyInterpolated(curve, Qt::Horizontal, 1.5, 15.0);
    verifyInterpolated(curve, Qt::Horizontal, 2.0, 20.0);
    verifyInterpolated(curve, Qt::Horizontal, 2.5, 25.0);
    verifyInterpolated(curve, Qt::Horizontal, 3.0, 30.0);
    verifyInterpolated(curve, Qt::Horizontal, 3.001, qQNaN());
    verifyInterpolated(curve, Qt::Horizontal, 4.0, qQNaN());
}

void TestCurveQuery::horizontalDescending()
{
    QVector<QPointF> points;
    points << QPointF(3.0, 0.0) << QPointF(2.0, 10.0) << QPointF(1.0, 20.0) << QPointF(0.0, 30.0);

    QwtPlotCurve curve;
    curve.setSamples(points);

    verifyAdjacent(curve, Qt::Horizontal, 4.0, 0);
    verifyAdjacent(curve, Qt::Horizontal, 3.0, 1);
    verifyAdjacent(curve, Qt::Horizontal, 2.5, 1);
    verifyAdjacent(curve, Qt::Horizontal, 2.0, 2);
    verifyAdjacent(curve, Qt::Horizontal, 0.5, 3);
    verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
    verifyAdjacent(curve, Qt::Horizontal, -1.0, -1);

    verifyInterpolated(curve, Qt::Horizontal, 4.0, qQNaN());
    verifyInterpolated(curve, Qt::Horizontal, 3.0, 0.0);
    verifyInterpolated(curve, Qt::Horizontal, 2.5, 5.0);
    verifyInterpolated(curve, Qt::Horizontal, 2.0, 10.0);
    verifyInterpolated(curve, Qt::Horizontal, 1.5, 15.0);
    verifyInterpolated(curve, Qt::Horizontal, 1.0, 20.0);
    verifyInterpolated(curve, Qt::Horizontal, 0.5, 25.0);
    verifyInterpolated(curve, Qt::Horizontal, 0.0, 30.0);
    verifyInterpolated(curve, Qt::Horizontal, -0.001, qQNaN());
    verifyInterpolated(curve, Qt::Horizontal, 3.001, qQNaN());
}

void TestCurveQuery::verticalAscending()
{
    QVector<QPointF> points;
    points << QPointF(0.0, 0.0) << QPointF(10.0, 1.0) << QPointF(20.0, 2.0) << QPointF(30.0, 3.0);

    QwtPlotCurve curve;
    curve.setSamples(points);

    verifyAdjacent(curve, Qt::Vertical, -0.5, 0);
    verifyAdjacent(curve, Qt::Vertical, 0.0, 1);
    verifyAdjacent(curve, Qt::Vertical, 0.5, 1);
    verifyAdjacent(curve, Qt::Vertical, 1.0, 2);
    verifyAdjacent(curve, Qt::Vertical, 2.5, 3);
    verifyAdjacent(curve, Qt::Vertical, 3.0, -1);
    verifyAdjacent(curve, Qt::Vertical, 4.0, -1);

    verifyInterpolated(curve, Qt::Vertical, -0.5, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 0.0, 0.0);
    verifyInterpolated(curve, Qt::Vertical, 0.5, 5.0);
    verifyInterpolated(curve, Qt::Vertical, 1.0, 10.0);
    verifyInterpolated(curve, Qt::Vertical, 1.5, 15.0);
    verifyInterpolated(curve, Qt::Vertical, 2.0, 20.0);
    verifyInterpolated(curve, Qt::Vertical, 2.5, 25.0);
    verifyInterpolated(curve, Qt::Vertical, 3.0, 30.0);
    verifyInterpolated(curve, Qt::Vertical, 3.5, qQNaN());
}

void TestCurveQuery::verticalDescending()
{
    QVector<QPointF> points;
    points << QPointF(0.0, 3.0) << QPointF(10.0, 2.0) << QPointF(20.0, 1.0) << QPointF(30.0, 0.0);

    QwtPlotCurve curve;
    curve.setSamples(points);

    verifyAdjacent(curve, Qt::Vertical, 3.5, 0);
    verifyAdjacent(curve, Qt::Vertical, 3.0, 1);
    verifyAdjacent(curve, Qt::Vertical, 2.5, 1);
    verifyAdjacent(curve, Qt::Vertical, 2.0, 2);
    verifyAdjacent(curve, Qt::Vertical, 0.5, 3);
    verifyAdjacent(curve, Qt::Vertical, 0.0, -1);
    verifyAdjacent(curve, Qt::Vertical, -0.5, -1);

    verifyInterpolated(curve, Qt::Vertical, 3.5, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 3.0, 0.0);
    verifyInterpolated(curve, Qt::Vertical, 2.5, 5.0);
    verifyInterpolated(curve, Qt::Vertical, 2.0, 10.0);
    verifyInterpolated(curve, Qt::Vertical, 1.5, 15.0);
    verifyInterpolated(curve, Qt::Vertical, 1.0, 20.0);
    verifyInterpolated(curve, Qt::Vertical, 0.5, 25.0);
    verifyInterpolated(curve, Qt::Vertical, 0.0, 30.0);
    verifyInterpolated(curve, Qt::Vertical, -0.5, qQNaN());
}

void TestCurveQuery::emptyAndNullData()
{
    QwtPlotCurve curve;
    QVERIFY(curve.data() != nullptr); // constructor installs an empty series

    // Empty series installed by the constructor
    verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
    verifyAdjacent(curve, Qt::Vertical, 0.0, -1);
    verifyAdjacent(curve, Qt::Horizontal, qQNaN(), -1);
    verifyInterpolated(curve, Qt::Horizontal, 0.0, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 0.0, qQNaN());

    // No series at all
    curve.setData(nullptr);
    QVERIFY(curve.data() == nullptr);

    verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
    verifyAdjacent(curve, Qt::Vertical, 0.0, -1);
    verifyInterpolated(curve, Qt::Horizontal, 0.0, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 0.0, qQNaN());

    curve.setSamples(QVector<QPointF>());
    QVERIFY(curve.data() != nullptr);

    verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
    verifyAdjacent(curve, Qt::Vertical, 0.0, -1);
    verifyInterpolated(curve, Qt::Horizontal, 0.0, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 0.0, qQNaN());

    curve.setSamples(QVector<double>(), QVector<double>());

    verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
    verifyAdjacent(curve, Qt::Vertical, 0.0, -1);
    verifyInterpolated(curve, Qt::Horizontal, 0.0, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 0.0, qQNaN());
}

void TestCurveQuery::singlePoint()
{
    QVector<QPointF> points;
    points << QPointF(5.0, 7.0);

    QwtPlotCurve curve;
    curve.setSamples(points);

    // A single sample has no search direction and is treated as ascending
    verifyAdjacent(curve, Qt::Horizontal, 4.0, 0);
    verifyAdjacent(curve, Qt::Horizontal, 5.0, -1);
    verifyAdjacent(curve, Qt::Horizontal, 6.0, -1);
    verifyAdjacent(curve, Qt::Vertical, 6.0, 0);
    verifyAdjacent(curve, Qt::Vertical, 7.0, -1);
    verifyAdjacent(curve, Qt::Vertical, 8.0, -1);

    // A single sample never spans a coordinate
    verifyInterpolated(curve, Qt::Horizontal, 5.0, qQNaN());
    verifyInterpolated(curve, Qt::Horizontal, 4.0, qQNaN());
    verifyInterpolated(curve, Qt::Horizontal, 6.0, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 7.0, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 6.0, qQNaN());
    verifyInterpolated(curve, Qt::Vertical, 8.0, qQNaN());
}

void TestCurveQuery::constantSpan()
{
    { // Horizontal line: x spans, y is constant
        QVector<QPointF> points;
        points << QPointF(0.0, 5.0) << QPointF(1.0, 5.0) << QPointF(2.0, 5.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, -1.0, 0);
        verifyAdjacent(curve, Qt::Horizontal, 0.0, 1);
        verifyAdjacent(curve, Qt::Horizontal, 1.0, 2);
        verifyAdjacent(curve, Qt::Horizontal, 2.0, -1);
        verifyAdjacent(curve, Qt::Horizontal, 3.0, -1);

        // Constant coordinates are treated as ascending
        verifyAdjacent(curve, Qt::Vertical, 4.0, 0);
        verifyAdjacent(curve, Qt::Vertical, 5.0, -1);
        verifyAdjacent(curve, Qt::Vertical, 6.0, -1);

        verifyInterpolated(curve, Qt::Horizontal, -0.5, qQNaN());
        verifyInterpolated(curve, Qt::Horizontal, 0.0, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 1.0, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 2.0, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 2.5, qQNaN());

        // No height span: vertical queries are rejected
        verifyInterpolated(curve, Qt::Vertical, 4.5, qQNaN());
        verifyInterpolated(curve, Qt::Vertical, 5.0, qQNaN());
        verifyInterpolated(curve, Qt::Vertical, 5.5, qQNaN());
    }

    { // Vertical line: y spans, x is constant
        QVector<QPointF> points;
        points << QPointF(5.0, 0.0) << QPointF(5.0, 1.0) << QPointF(5.0, 2.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Vertical, -1.0, 0);
        verifyAdjacent(curve, Qt::Vertical, 0.0, 1);
        verifyAdjacent(curve, Qt::Vertical, 1.0, 2);
        verifyAdjacent(curve, Qt::Vertical, 2.0, -1);
        verifyAdjacent(curve, Qt::Vertical, 3.0, -1);

        verifyInterpolated(curve, Qt::Vertical, -1.0, qQNaN());
        verifyInterpolated(curve, Qt::Vertical, 0.0, 5.0);
        verifyInterpolated(curve, Qt::Vertical, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Vertical, 1.0, 5.0);
        verifyInterpolated(curve, Qt::Vertical, 2.0, 5.0);
        verifyInterpolated(curve, Qt::Vertical, 3.0, qQNaN());

        // No width span: horizontal queries are rejected
        verifyInterpolated(curve, Qt::Horizontal, 4.5, qQNaN());
        verifyInterpolated(curve, Qt::Horizontal, 5.0, qQNaN());
        verifyInterpolated(curve, Qt::Horizontal, 5.5, qQNaN());
    }
}

void TestCurveQuery::duplicateCoordinates()
{
    { // Horizontal, ascending
        QVector<QPointF> points;
        points << QPointF(0.0, 0.0) << QPointF(1.0, 10.0) << QPointF(1.0, 20.0) << QPointF(1.0, 30.0)
               << QPointF(2.0, 40.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, 0.0, 1);
        verifyAdjacent(curve, Qt::Horizontal, 0.5, 1);
        verifyAdjacent(curve, Qt::Horizontal, 1.0, 4);
        verifyAdjacent(curve, Qt::Horizontal, 1.5, 4);
        verifyAdjacent(curve, Qt::Horizontal, 2.0, -1);

        verifyInterpolated(curve, Qt::Horizontal, 0.0, 0.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 1.0, 30.0); // last duplicate
        verifyInterpolated(curve, Qt::Horizontal, 1.5, 35.0);
        verifyInterpolated(curve, Qt::Horizontal, 2.0, 40.0);
        verifyInterpolated(curve, Qt::Horizontal, 3.0, qQNaN());
    }

    { // Horizontal, descending
        QVector<QPointF> points;
        points << QPointF(2.0, 40.0) << QPointF(1.0, 30.0) << QPointF(1.0, 20.0) << QPointF(1.0, 10.0)
               << QPointF(0.0, 0.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, 3.0, 0);
        verifyAdjacent(curve, Qt::Horizontal, 2.0, 1);
        verifyAdjacent(curve, Qt::Horizontal, 1.5, 1);
        verifyAdjacent(curve, Qt::Horizontal, 1.0, 4);
        verifyAdjacent(curve, Qt::Horizontal, 0.5, 4);
        verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
        verifyAdjacent(curve, Qt::Horizontal, -1.0, -1);

        verifyInterpolated(curve, Qt::Horizontal, 2.0, 40.0);
        verifyInterpolated(curve, Qt::Horizontal, 1.5, 35.0);
        verifyInterpolated(curve, Qt::Horizontal, 1.0, 10.0); // last duplicate in search direction
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.0, 0.0);
        verifyInterpolated(curve, Qt::Horizontal, -1.0, qQNaN());
    }

    { // Vertical, ascending
        QVector<QPointF> points;
        points << QPointF(0.0, 0.0) << QPointF(10.0, 1.0) << QPointF(20.0, 1.0) << QPointF(30.0, 1.0)
               << QPointF(40.0, 2.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Vertical, 0.0, 1);
        verifyAdjacent(curve, Qt::Vertical, 0.5, 1);
        verifyAdjacent(curve, Qt::Vertical, 1.0, 4);
        verifyAdjacent(curve, Qt::Vertical, 1.5, 4);
        verifyAdjacent(curve, Qt::Vertical, 2.0, -1);

        verifyInterpolated(curve, Qt::Vertical, 0.0, 0.0);
        verifyInterpolated(curve, Qt::Vertical, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Vertical, 1.0, 30.0); // last duplicate
        verifyInterpolated(curve, Qt::Vertical, 1.5, 35.0);
        verifyInterpolated(curve, Qt::Vertical, 2.0, 40.0);
        verifyInterpolated(curve, Qt::Vertical, 3.0, qQNaN());
    }

    { // Vertical, descending
        QVector<QPointF> points;
        points << QPointF(40.0, 2.0) << QPointF(30.0, 1.0) << QPointF(20.0, 1.0) << QPointF(10.0, 1.0)
               << QPointF(0.0, 0.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Vertical, 3.0, 0);
        verifyAdjacent(curve, Qt::Vertical, 2.0, 1);
        verifyAdjacent(curve, Qt::Vertical, 1.5, 1);
        verifyAdjacent(curve, Qt::Vertical, 1.0, 4);
        verifyAdjacent(curve, Qt::Vertical, 0.5, 4);
        verifyAdjacent(curve, Qt::Vertical, 0.0, -1);
        verifyAdjacent(curve, Qt::Vertical, -1.0, -1);

        verifyInterpolated(curve, Qt::Vertical, 2.0, 40.0);
        verifyInterpolated(curve, Qt::Vertical, 1.5, 35.0);
        verifyInterpolated(curve, Qt::Vertical, 1.0, 10.0); // last duplicate in search direction
        verifyInterpolated(curve, Qt::Vertical, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Vertical, 0.0, 0.0);
        verifyInterpolated(curve, Qt::Vertical, -1.0, qQNaN());
    }
}

void TestCurveQuery::duplicateAtEndpoints()
{
    { // Ascending, duplicate at the first coordinate
        QVector<QPointF> points;
        points << QPointF(0.0, 0.0) << QPointF(0.0, 10.0) << QPointF(1.0, 20.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, 0.0, 2);
        verifyInterpolated(curve, Qt::Horizontal, -0.1, qQNaN());
        verifyInterpolated(curve, Qt::Horizontal, 0.0, 10.0); // last duplicate
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 15.0);
        verifyInterpolated(curve, Qt::Horizontal, 1.0, 20.0);
    }

    { // Ascending, duplicate at the last coordinate
        QVector<QPointF> points;
        points << QPointF(0.0, 0.0) << QPointF(1.0, 10.0) << QPointF(1.0, 20.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, 0.0, 1);
        verifyAdjacent(curve, Qt::Horizontal, 1.0, -1);
        verifyInterpolated(curve, Qt::Horizontal, 0.0, 0.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 1.0, 20.0); // last duplicate
        verifyInterpolated(curve, Qt::Horizontal, 1.1, qQNaN());
    }

    { // Descending, duplicate at the first coordinate
        QVector<QPointF> points;
        points << QPointF(1.0, 20.0) << QPointF(1.0, 10.0) << QPointF(0.0, 0.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, 1.0, 2);
        verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
        verifyInterpolated(curve, Qt::Horizontal, 1.1, qQNaN());
        verifyInterpolated(curve, Qt::Horizontal, 1.0, 10.0); // last duplicate
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 5.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.0, 0.0);
    }

    { // Descending, duplicate at the last coordinate
        QVector<QPointF> points;
        points << QPointF(1.0, 20.0) << QPointF(0.0, 10.0) << QPointF(0.0, 0.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, 1.0, 1);
        verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
        verifyInterpolated(curve, Qt::Horizontal, 1.0, 20.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 15.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.0, 0.0); // last duplicate
        verifyInterpolated(curve, Qt::Horizontal, -0.1, qQNaN());
    }
}

void TestCurveQuery::nonFiniteValues()
{
    const double nan = qQNaN();
    const double inf = std::numeric_limits< double >::infinity();

    {
        QVector<QPointF> points;
        points << QPointF(0.0, 0.0) << QPointF(1.0, 10.0) << QPointF(2.0, 20.0) << QPointF(3.0, 30.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyInterpolated(curve, Qt::Horizontal, nan, nan);
        verifyInterpolated(curve, Qt::Vertical, nan, nan);
        verifyInterpolated(curve, Qt::Horizontal, inf, nan);
        verifyInterpolated(curve, Qt::Horizontal, -inf, nan);
        verifyInterpolated(curve, Qt::Vertical, inf, nan);
        verifyInterpolated(curve, Qt::Vertical, -inf, nan);

        // NaN is never a valid upper bound
        verifyAdjacent(curve, Qt::Horizontal, nan, -1);
        verifyAdjacent(curve, Qt::Vertical, nan, -1);
    }

    { // A sample with a non-finite dependent coordinate
        QVector<QPointF> points;
        points << QPointF(0.0, 0.0) << QPointF(1.0, 1.0) << QPointF(2.0, inf) << QPointF(3.0, 3.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyInterpolated(curve, Qt::Horizontal, 0.0, 0.0);
        verifyInterpolated(curve, Qt::Horizontal, 0.5, 0.5);
        // The bracket of 1.0 ends at the Inf sample, so no finite result is claimed
        verifyInterpolated(curve, Qt::Horizontal, 1.0, nan);
        verifyInterpolated(curve, Qt::Horizontal, 1.5, nan); // bracket contains Inf
        verifyInterpolated(curve, Qt::Horizontal, 2.0, nan); // exact hit on the Inf sample
        verifyInterpolated(curve, Qt::Horizontal, 2.5, nan);
        verifyInterpolated(curve, Qt::Horizontal, 3.0, 3.0);
    }
}

void TestCurveQuery::overflowReturnsNaN()
{
    { // The interpolated dependent value overflows
        QVector<QPointF> points;
        points << QPointF(0.0, 1.0e308) << QPointF(2.0, -1.0e308);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyInterpolated(curve, Qt::Horizontal, 1.0, qQNaN());
    }

    { // The coordinate difference overflows
        QVector<QPointF> points;
        points << QPointF(-1.0e308, 0.0) << QPointF(1.0e308, 1.0);

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyInterpolated(curve, Qt::Horizontal, 0.0, qQNaN());
    }
}

void TestCurveQuery::allNonFiniteSamples()
{
    { // All NaN
        QVector<QPointF> points;
        for (int i = 0; i < 5; ++i)
            points << QPointF(qQNaN(), qQNaN());

        QwtPlotCurve curve;
        curve.setSamples(points);

        verifyAdjacent(curve, Qt::Horizontal, 0.0, -1);
        verifyAdjacent(curve, Qt::Vertical, 0.0, -1);
        verifyAdjacent(curve, Qt::Horizontal, qQNaN(), -1);
        verifyInterpolated(curve, Qt::Horizontal, 0.0, qQNaN());
        verifyInterpolated(curve, Qt::Vertical, 0.0, qQNaN());
        verifyInterpolated(curve, Qt::Horizontal, qQNaN(), qQNaN());
    }

    { // All +Inf
        const double inf = std::numeric_limits< double >::infinity();
        QVector<QPointF> points;
        for (int i = 0; i < 5; ++i)
            points << QPointF(inf, inf);

        QwtPlotCurve curve;
        curve.setSamples(points);

        const Qt::Orientation orientations[] = { Qt::Horizontal, Qt::Vertical };
        for (Qt::Orientation orientation : orientations) {
            const int index = curve.adjacentPoint(orientation, 0.0);
            QVERIFY(index >= -1 && index < points.size());
            verifyInterpolated(curve, orientation, 0.0, qQNaN());
            verifyInterpolated(curve, orientation, qQNaN(), qQNaN());
            verifyInterpolated(curve, orientation, inf, qQNaN());
        }
    }
}

void TestCurveQuery::mixedNonFiniteSamples_safe()
{
    const double nan = qQNaN();
    const double inf = std::numeric_limits< double >::infinity();

    QVector<QPointF> points;
    points << QPointF(0.0, 0.0) << QPointF(1.0, nan) << QPointF(2.0, 2.0) << QPointF(3.0, 3.0)
           << QPointF(4.0, nan) << QPointF(5.0, 5.0);

    QwtPlotCurve curve;
    curve.setSamples(points);

    const double queries[] = { -1.0, 0.0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, nan, inf, -inf };
    const Qt::Orientation orientations[] = { Qt::Horizontal, Qt::Vertical };

    for (double value : queries) {
        for (Qt::Orientation orientation : orientations) {
            const int index = curve.adjacentPoint(orientation, value);
            QVERIFY2(index >= -1 && index < points.size(),
                     qPrintable(queryText(orientation, value) + QString(": index %1 out of range").arg(index)));

            const double result = curve.interpolatedValueAt(orientation, value);
            QVERIFY2(!std::isinf(result),
                     qPrintable(queryText(orientation, value)
                                + QString(": returned Inf (%1)").arg(result, 0, 'g', 17)));
        }
    }

    // A bracket of finite samples is still interpolated, a bracket touching a
    // non-finite sample yields NaN instead of garbage or Inf
    verifyInterpolated(curve, Qt::Horizontal, 2.5, 2.5);
    verifyInterpolated(curve, Qt::Horizontal, 5.0, 5.0);
    verifyInterpolated(curve, Qt::Horizontal, 1.5, nan);
    verifyInterpolated(curve, Qt::Horizontal, 3.5, nan);
}

void TestCurveQuery::randomMonotonic_matchesLinearReference()
{
    std::mt19937 rng(20270101u);

    for (int variant = 0; variant < 4; ++variant) {
        const bool vertical = (variant & 1) != 0;
        const bool descending = (variant & 2) != 0;
        const Qt::Orientation orientation = vertical ? Qt::Vertical : Qt::Horizontal;

        for (int iteration = 0; iteration < 80; ++iteration) {
            const int count = 2 + static_cast<int>(rng() % 63);
            const QVector<QPointF> points = makeMonotonicPoints(count, descending, vertical, rng);

            QwtPlotCurve curve;
            if (iteration % 2 == 0) {
                curve.setSamples(points);
            } else {
                QVector<double> xValues(count);
                QVector<double> yValues(count);
                for (int i = 0; i < count; ++i) {
                    xValues[ i ] = points[ i ].x();
                    yValues[ i ] = points[ i ].y();
                }
                curve.setSamples(xValues, yValues);
            }

            const double first = coordinateOf(points.first(), orientation);
            const double last = coordinateOf(points.last(), orientation);
            const double lower = std::min(first, last);
            const double upper = std::max(first, last);

            QVector<double> queries;
            queries.reserve(3 * count + 5);

            for (int i = 0; i < count; ++i) {
                const double coordinate = coordinateOf(points[ i ], orientation);
                queries.append(coordinate);
                queries.append(coordinate - 0.125);
                queries.append(coordinate + 0.125);
            }
            queries.append(lower - 1.0);
            queries.append(upper + 1.0);
            queries.append(0.5 * (lower + upper));
            queries.append(qQNaN());

            for (double value : queries) {
                verifyAdjacent(curve, orientation, value, linearAdjacentPoint(points, orientation, value));
                verifyInterpolated(curve, orientation, value, linearInterpolatedValueAt(points, orientation, value));
            }

            for (int i = 0; i + 1 < count; ++i) {
                const double c1 = coordinateOf(points[ i ], orientation);
                const double c2 = coordinateOf(points[ i + 1 ], orientation);
                if (c1 == c2)
                    continue;

                const double mid = 0.5 * (c1 + c2);
                verifyAdjacent(curve, orientation, mid, linearAdjacentPoint(points, orientation, mid));
                verifyInterpolated(curve, orientation, mid, linearInterpolatedValueAt(points, orientation, mid));
            }
        }
    }
}

void TestCurveQuery::logarithmicComplexity()
{
    const size_t count = static_cast< size_t >(1) << 20;

    CountingSeries* series = new CountingSeries(count);

    QwtPlotCurve curve;
    curve.setSamples(series);
    QVERIFY(curve.dataSize() == count);

    const double lastX = static_cast<double>(count - 1);
    const double lastY = 2.0 * lastX + 3.0;

    QVector<Query> queries;
    queries.append(Query{ Qt::Horizontal, 1000.25, 1001, 2003.5 });
    queries.append(Query{ Qt::Horizontal, 0.0, 1, 3.0 });
    queries.append(Query{ Qt::Horizontal, lastX, -1, lastY });
    queries.append(Query{ Qt::Horizontal, -0.5, 0, qQNaN() });
    queries.append(Query{ Qt::Horizontal, lastX + 0.5, -1, qQNaN() });
    queries.append(Query{ Qt::Vertical, 2003.5, 1001, 1000.25 });
    queries.append(Query{ Qt::Vertical, 3.0, 1, 0.0 });
    queries.append(Query{ Qt::Vertical, lastY, -1, lastX });
    queries.append(Query{ Qt::Vertical, 2.5, 0, qQNaN() });
    queries.append(Query{ Qt::Vertical, lastY + 0.5, -1, qQNaN() });

    // For 2^20 samples a binary search needs ~20 sample() calls. A linear scan
    // would need up to 2^20 calls, so a limit of 64 clearly separates both.
    const size_t MAX_SAMPLE_CALLS = 64;

    for (const Query& query : queries) {
        series->resetSampleCalls();
        const int index = curve.adjacentPoint(query.orientation, query.value);
        const size_t adjacentCalls = series->sampleCalls();

        QVERIFY2(index == query.expectedIndex,
                 qPrintable(queryText(query.orientation, query.value)
                            + QString(": adjacentPoint expected %1, got %2").arg(query.expectedIndex).arg(index)));
        QVERIFY2(adjacentCalls < MAX_SAMPLE_CALLS,
                 qPrintable(queryText(query.orientation, query.value)
                            + QString(": adjacentPoint called sample() %1 times").arg(adjacentCalls)));

        series->resetSampleCalls();
        const double value = curve.interpolatedValueAt(query.orientation, query.value);
        const size_t interpolationCalls = series->sampleCalls();

        if (std::isnan(query.expectedValue)) {
            QVERIFY2(std::isnan(value),
                     qPrintable(queryText(query.orientation, query.value)
                                + QString(": interpolatedValueAt expected NaN, got %1").arg(value, 0, 'g', 17)));
        } else {
            const double tolerance = 1.0e-9 * std::max(1.0, std::fabs(query.expectedValue));
            QVERIFY2(std::fabs(value - query.expectedValue) <= tolerance,
                     qPrintable(queryText(query.orientation, query.value)
                                + QString(": interpolatedValueAt expected %1, got %2")
                                      .arg(query.expectedValue, 0, 'g', 17)
                                      .arg(value, 0, 'g', 17)));
        }
        QVERIFY2(interpolationCalls < MAX_SAMPLE_CALLS,
                 qPrintable(queryText(query.orientation, query.value)
                            + QString(": interpolatedValueAt called sample() %1 times").arg(interpolationCalls)));
    }
}

QTEST_MAIN(TestCurveQuery)

#include "tst_curve_query.moc"
