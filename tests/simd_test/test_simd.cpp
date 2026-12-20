/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2026   ChenZongYan <czy.t@163.com>
 *****************************************************************************/

#include "test_simd.h"

#include <QtTest/QtTest>

#include <QByteArray>
#include <QPointF>
#include <QPolygonF>
#include <QRectF>
#include <QVector>

#include <algorithm>
#include <cmath>
#include <cfloat>
#include <cstring>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <type_traits>

#include "qwt_interval.h"
#include "qwt_point_data.h"
#include "qwt_point_mapper.h"
#include "qwt_raw_point_data.h"
#include "qwt_scale_map.h"
#include "qwt_series_data.h"
#include "qwt_simd_argminmax.h"
#include "qwt_simd_bounds.h"
#include "qwt_simd_point_reduce.h"
#include "qwt_simd_runtime.h"
#include "qwt_transform.h"

namespace
{

struct RefArgMinMax
{
    RefArgMinMax()
        : minIdx(-1)
        , maxIdx(-1)
        , minVal(DBL_MAX)
        , maxVal(-DBL_MAX)
    {
    }

    int minIdx;
    int maxIdx;
    double minVal;
    double maxVal;
};

// Independent scalar reference implementing the public result contract.
RefArgMinMax referenceArgMinMax(const double* data, int count)
{
    RefArgMinMax result;
    if (data == nullptr || count <= 0)
        return result;

    for (int i = 0; i < count; i++) {
        const double value = data[ i ];
        if (!std::isfinite(value))
            continue;

        if (result.minIdx < 0) {
            result.minIdx = result.maxIdx = i;
            result.minVal = result.maxVal = value;
            continue;
        }

        if (value < result.minVal) {
            result.minVal = value;
            result.minIdx = i;
        }
        if (value > result.maxVal) {
            result.maxVal = value;
            result.maxIdx = i;
        }
    }

    return result;
}

void compareWithReference(const QVector< double >& values)
{
    const RefArgMinMax expected = referenceArgMinMax(values.constData(), values.size());
    const QwtArgMinMaxResult actual = qwtSimdArgMinMax(values.constData(), values.size());

    QCOMPARE(actual.minIdx, expected.minIdx);
    QCOMPARE(actual.maxIdx, expected.maxIdx);
    QCOMPARE(actual.minVal, expected.minVal);
    QCOMPARE(actual.maxVal, expected.maxVal);
}

bool sameTextIgnoreCase(const QByteArray& a, const char* b)
{
    return a.compare(QByteArray(b), Qt::CaseInsensitive) == 0;
}

}  // namespace

namespace
{

std::uint64_t bitsOf(double value)
{
    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

bool sameDoubleBits(double a, double b)
{
    return bitsOf(a) == bitsOf(b);
}

bool sameDoubleAllowSignedZero(double a, double b)
{
    if (a == 0.0 && b == 0.0)
        return true;
    return sameDoubleBits(a, b);
}

bool samePointBits(const QPointF& a, const QPointF& b)
{
    return sameDoubleBits(a.x(), b.x()) && sameDoubleBits(a.y(), b.y());
}

bool samePolygonBits(const QPolygonF& a, const QPolygonF& b)
{
    if (a.size() != b.size())
        return false;
    for (int i = 0; i < a.size(); i++) {
        if (!samePointBits(a[ i ], b[ i ]))
            return false;
    }
    return true;
}

QRectF expectedBounds(const QVector< QPointF >& points)
{
    bool valid = false;
    double minX = 0.0, maxX = 0.0, minY = 0.0, maxY = 0.0;

    for (const QPointF& point : points) {
        if (!std::isfinite(point.x()) || !std::isfinite(point.y()))
            continue;

        if (!valid) {
            valid = true;
            minX = maxX = point.x();
            minY = maxY = point.y();
        } else {
            if (point.x() < minX)
                minX = point.x();
            if (point.x() > maxX)
                maxX = point.x();
            if (point.y() < minY)
                minY = point.y();
            if (point.y() > maxY)
                maxY = point.y();
        }
    }

    if (!valid)
        return QRectF(1.0, 1.0, -2.0, -2.0);

    // The contract is the mathematical extrema, constructed once.
    QRectF rect;
    rect.setLeft(minX);
    rect.setRight(maxX);
    rect.setTop(minY);
    rect.setBottom(maxY);
    return rect;
}

bool sameRectAllowSignedZero(const QRectF& a, const QRectF& b)
{
    return sameDoubleAllowSignedZero(a.left(), b.left())
        && sameDoubleAllowSignedZero(a.right(), b.right())
        && sameDoubleAllowSignedZero(a.top(), b.top())
        && sameDoubleAllowSignedZero(a.bottom(), b.bottom());
}

bool sameRectBits(const QRectF& a, const QRectF& b)
{
    return sameDoubleBits(a.left(), b.left())
        && sameDoubleBits(a.right(), b.right())
        && sameDoubleBits(a.top(), b.top())
        && sameDoubleBits(a.bottom(), b.bottom());
}

void verifyBounds(QwtSeriesData< QPointF >& series,
                  const QVector< QPointF >& referencePoints,
                  bool compareGeneric = true)
{
    const QRectF expected = expectedBounds(referencePoints);
    const QRectF actual = series.boundingRect();

    QVERIFY2(sameRectAllowSignedZero(actual, expected),
             qPrintable(QString("bounds mismatch: actual=(%1,%2,%3,%4) expected=(%5,%6,%7,%8)")
                            .arg(actual.left()).arg(actual.top()).arg(actual.width()).arg(actual.height())
                            .arg(expected.left()).arg(expected.top()).arg(expected.width()).arg(expected.height())));

    // Calling it a second time exercises the cache without changing the result.
    const QRectF cached = series.boundingRect();
    QVERIFY(sameRectAllowSignedZero(cached, actual));

    if (!compareGeneric)
        return;

    const QRectF generic = qwtBoundingRect(series);
    if (expected.width() < 0.0) {
        QVERIFY2(sameRectBits(actual, QRectF(1.0, 1.0, -2.0, -2.0)),
                 "all-invalid series must return the exact invalid rectangle");
        QVERIFY2(sameRectBits(generic, QRectF(1.0, 1.0, -2.0, -2.0)),
                 "generic path must return the exact invalid rectangle");
        return;
    }

    if (!std::isfinite(expected.left()) || !std::isfinite(expected.right())
        || !std::isfinite(expected.top()) || !std::isfinite(expected.bottom())
        || !std::isfinite(expected.width()) || !std::isfinite(expected.height())) {
        return;
    }

    const double scale = qMax(1.0, qMax(qMax(qAbs(expected.left()), qAbs(expected.right())),
                                        qMax(qAbs(expected.top()), qAbs(expected.bottom()))));
    const double tolerance = 128.0 * DBL_EPSILON * qMax(scale, qMax(expected.width(), expected.height()));

    QVERIFY2(qAbs(generic.left() - expected.left()) <= tolerance, "generic left corner differs beyond ULP tolerance");
    QVERIFY2(qAbs(generic.right() - expected.right()) <= tolerance, "generic right corner differs beyond ULP tolerance");
    QVERIFY2(qAbs(generic.top() - expected.top()) <= tolerance, "generic top corner differs beyond ULP tolerance");
    QVERIFY2(qAbs(generic.bottom() - expected.bottom()) <= tolerance, "generic bottom corner differs beyond ULP tolerance");
}

class TestSyntheticData : public QwtSyntheticPointData
{
public:
    explicit TestSyntheticData(int size = 100)
        : QwtSyntheticPointData(static_cast< size_t >(size))
    {
        setInterval(QwtInterval(0.0, 10.0));
    }

    double y(double x) const override
    {
        return std::sin(x) + 0.25 * x;
    }
};

class PlainPointSeries : public QwtSeriesData< QPointF >
{
public:
    explicit PlainPointSeries(const QVector< QPointF >& points)
        : m_points(points)
    {
    }

    size_t size() const override
    {
        return static_cast< size_t >(m_points.size());
    }

    QPointF sample(size_t index) const override
    {
        return m_points[ static_cast< int >(index) ];
    }

    QRectF boundingRect() const override
    {
        return qwtBoundingRect(*this);
    }

private:
    QVector< QPointF > m_points;
};

class DerivedPointSeriesData : public QwtPointSeriesData
{
public:
    explicit DerivedPointSeriesData(const QVector< QPointF >& backing)
        : m_backing(backing)
    {
    }

    size_t size() const override
    {
        return static_cast< size_t >(m_backing.size());
    }

    QPointF sample(size_t index) const override
    {
        return m_backing[ static_cast< int >(index) ] + QPointF(0.5, -0.25);
    }

private:
    QVector< QPointF > m_backing;
};

class DerivedPointArrayData : public QwtPointArrayData< double >
{
public:
    DerivedPointArrayData(const QVector< double >& x, const QVector< double >& y)
        : QwtPointArrayData< double >(x, y)
    {
    }

    size_t size() const override
    {
        return static_cast< size_t >(qMin(xData().size(), yData().size()));
    }

    QPointF sample(size_t index) const override
    {
        const int i = static_cast< int >(index);
        return QPointF(xData()[ i ] * 0.5 + 1.0, yData()[ i ] + 2.0);
    }
};

}  // namespace

void TestSimd::initTestCase()
{
    const QByteArray forced = qgetenv("QWT_SIMD_LEVEL");
    QwtSimd::Level requested = QwtSimd::activeLevel();

    if (!forced.isEmpty()) {
        if (sameTextIgnoreCase(forced, "scalar"))
            requested = QwtSimd::Scalar;
        else if (sameTextIgnoreCase(forced, "sse42"))
            requested = QwtSimd::Sse42;
        else if (sameTextIgnoreCase(forced, "avx2"))
            requested = QwtSimd::Avx2;
        else
            QFAIL("QWT_SIMD_LEVEL must be scalar, sse42 or avx2");

        if (requested > QwtSimd::hardwareLevel()) {
            QSKIP("Requested SIMD level is not supported by this CPU/OS; "
                  "the dispatcher would clamp it to a lower level.");
        }
        QCOMPARE(QwtSimd::activeLevel(), requested);
    } else {
        QCOMPARE(QwtSimd::activeLevel(), QwtSimd::hardwareLevel());
    }

    QVERIFY(QwtSimd::levelName(QwtSimd::activeLevel()) != nullptr);
    QCOMPARE(QByteArray(QwtSimd::activeLevelName()),
             QByteArray(QwtSimd::levelName(QwtSimd::activeLevel())));

    qInfo() << "SIMD active level:" << QwtSimd::activeLevelName()
            << "hardware:" << QwtSimd::levelName(QwtSimd::hardwareLevel());
}

void TestSimd::testSimdLevelSelection()
{
    QVERIFY(QwtSimd::Scalar < QwtSimd::Sse42);
    QVERIFY(QwtSimd::Sse42 < QwtSimd::Avx2);
    QCOMPARE(QByteArray(QwtSimd::levelName(QwtSimd::Scalar)), QByteArray("scalar"));
    QCOMPARE(QByteArray(QwtSimd::levelName(QwtSimd::Sse42)), QByteArray("sse42"));
    QCOMPARE(QByteArray(QwtSimd::levelName(QwtSimd::Avx2)), QByteArray("avx2"));
}

void TestSimd::testArgMinMaxLengths()
{
    const int lengths[] = { 0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 31, 32, 33, 127, 1024 };

    for (int length : lengths) {
        QVector< double > values(length);
        for (int i = 0; i < length; i++) {
            // A non-monotone sequence with local extrema and negative values.
            values[ i ] = std::sin(i * 0.37) * 100.0 + (i % 7) - 3.25;
        }
        compareWithReference(values);
    }
}

void TestSimd::testArgMinMaxPatterns()
{
    QVector< double > increasing;
    QVector< double > decreasing;
    QVector< double > plateau(33, 5.0);
    QVector< double > alternating;
    QVector< double > constantNegative(17, -42.5);

    for (int i = 0; i < 1024; i++) {
        increasing += static_cast< double >(i) - 500.0;
        decreasing += 500.0 - static_cast< double >(i);
        alternating += (i % 2 == 0) ? 1.0 : -1.0;
    }

    compareWithReference(increasing);
    compareWithReference(decreasing);
    compareWithReference(plateau);
    compareWithReference(alternating);
    compareWithReference(constantNegative);

    // Fixed-seed pseudo random values, including negative zero.
    QVector< double > randomValues(4099);
    unsigned int state = 0x12345678u;
    for (int i = 0; i < randomValues.size(); i++) {
        state = state * 1664525u + 1013904223u;
        const int signedValue = static_cast< int >(state);
        randomValues[ i ] = signedValue / 131072.0;
        if (i == 100)
            randomValues[ i ] = -0.0;
    }
    compareWithReference(randomValues);

    // Unaligned input pointer: bitwise identical to the aligned reference.
    QVector< double > storage(randomValues.size() + 1, 0.0);
    for (int i = 0; i < randomValues.size(); i++)
        storage[ i + 1 ] = randomValues[ i ];
    const double* unaligned = storage.constData() + 1;
    const RefArgMinMax unalignedExpected = referenceArgMinMax(unaligned, randomValues.size());
    const QwtArgMinMaxResult unalignedActual = qwtSimdArgMinMax(unaligned, randomValues.size());
    QCOMPARE(unalignedActual.minIdx, unalignedExpected.minIdx);
    QCOMPARE(unalignedActual.maxIdx, unalignedExpected.maxIdx);
    QCOMPARE(unalignedActual.minVal, unalignedExpected.minVal);
    QCOMPARE(unalignedActual.maxVal, unalignedExpected.maxVal);
}

void TestSimd::testArgMinMaxNonFinite()
{
    const double nan = std::numeric_limits< double >::quiet_NaN();
    const double inf = std::numeric_limits< double >::infinity();

    QVector< double > values;
    values << nan << 4.0 << 2.0 << 9.0;
    compareWithReference(values);

    values.clear();
    values << 4.0 << 2.0 << nan << 9.0;
    compareWithReference(values);

    values.clear();
    values << 4.0 << 2.0 << 9.0 << nan;
    compareWithReference(values);

    values.clear();
    values << 4.0 << inf << 2.0 << 9.0 << -inf;
    compareWithReference(values);

    values.clear();
    values << nan << inf << -inf << nan;
    compareWithReference(values);

    // Non-finite elements must not hide finite extrema of either sign.
    values.clear();
    values << -inf << DBL_MAX << nan << -DBL_MAX << inf;
    compareWithReference(values);

    // NaNs in each vector lane position for several lengths.
    for (int length = 1; length <= 37; length++) {
        for (int nanPos = 0; nanPos < length; nanPos += 5) {
            QVector< double > withNan(length);
            for (int i = 0; i < length; i++)
                withNan[ i ] = std::cos(i * 0.7) * 50.0;
            withNan[ nanPos ] = nan;
            compareWithReference(withNan);
        }
    }
}

void TestSimd::testArgMinMaxExtremes()
{
    const double nan = std::numeric_limits< double >::quiet_NaN();
    const double inf = std::numeric_limits< double >::infinity();
    const double denormMin = std::numeric_limits< double >::denorm_min();

    QVector< double > values;
    values << DBL_MAX;
    compareWithReference(values);

    values.clear();
    values << -DBL_MAX;
    compareWithReference(values);

    values.clear();
    values << DBL_MAX << DBL_MAX << DBL_MAX;
    compareWithReference(values);

    values.clear();
    values << -DBL_MAX << -DBL_MAX << -DBL_MAX;
    compareWithReference(values);

    values.clear();
    values << 0.0 << denormMin << -denormMin << 0.0 << -0.0;
    compareWithReference(values);

    values.clear();
    values << nan << DBL_MAX << -DBL_MAX << inf;
    compareWithReference(values);

    // DBL_MAX must be recognised as a sample, not mistaken for an empty result.
    const QwtArgMinMaxResult onlyMax = qwtSimdArgMinMax(values.constData() + 1, 1);
    QCOMPARE(onlyMax.minIdx, 0);
    QCOMPARE(onlyMax.maxIdx, 0);
    QCOMPARE(onlyMax.minVal, DBL_MAX);
    QCOMPARE(onlyMax.maxVal, DBL_MAX);
}

void TestSimd::testArgMinMaxTieBreaks()
{
    const double nan = std::numeric_limits< double >::quiet_NaN();

    const double tieValues[] = { 5.0, 1.0, 5.0, 5.0, 1.0, 5.0, 5.0, 5.0 };
    const QVector< double > ties(tieValues, tieValues + 8);
    const QwtArgMinMaxResult result = qwtSimdArgMinMax(ties.constData(), ties.size());
    QCOMPARE(result.minIdx, 1);
    QCOMPARE(result.maxIdx, 0);
    QCOMPARE(result.minVal, 1.0);
    QCOMPARE(result.maxVal, 5.0);
    compareWithReference(ties);

    // Plateau extending over multiple SIMD lanes and the scalar tail.
    for (int length = 1; length <= 74; length++) {
        QVector< double > plateau(length, 7.5);
        compareWithReference(plateau);
    }

    // Equal extrema preceded by NaNs: the first finite index must win.
    QVector< double > withNaNs;
    withNaNs << nan << nan << 3.0 << nan << 3.0 << 3.0 << nan;
    compareWithReference(withNaNs);
}

void TestSimd::testArgMinMaxInvalidInput()
{
    const QwtArgMinMaxResult nullResult = qwtSimdArgMinMax(nullptr, 4);
    QCOMPARE(nullResult.minIdx, -1);
    QCOMPARE(nullResult.maxIdx, -1);
    QCOMPARE(nullResult.minVal, DBL_MAX);
    QCOMPARE(nullResult.maxVal, -DBL_MAX);

    const double value = 1.0;
    const QwtArgMinMaxResult zeroResult = qwtSimdArgMinMax(&value, 0);
    QCOMPARE(zeroResult.minIdx, -1);
    QCOMPARE(zeroResult.maxIdx, -1);
    QCOMPARE(zeroResult.minVal, DBL_MAX);
    QCOMPARE(zeroResult.maxVal, -DBL_MAX);

    const QwtArgMinMaxResult negativeResult = qwtSimdArgMinMax(&value, -7);
    QCOMPARE(negativeResult.minIdx, -1);
    QCOMPARE(negativeResult.maxIdx, -1);

    const double allNanValues[] = {
        std::numeric_limits< double >::quiet_NaN(),
        std::numeric_limits< double >::infinity(),
        -std::numeric_limits< double >::infinity()
    };
    const QwtArgMinMaxResult allNan = qwtSimdArgMinMax(allNanValues, 3);
    QCOMPARE(allNan.minIdx, -1);
    QCOMPARE(allNan.maxIdx, -1);
    QCOMPARE(allNan.minVal, DBL_MAX);
    QCOMPARE(allNan.maxVal, -DBL_MAX);
}

void TestSimd::testRawPointViewContainers()
{
    const int n = 9;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    QVector< QPointF > points;
    for (int i = 0; i < n; i++) {
        xd << i * 0.5 - 2.0;
        yd << std::sin(i * 0.4) * 3.0;
        xf << static_cast< float >(xd.last());
        yf << static_cast< float >(yd.last());
        points << QPointF(xd.last(), yd.last());
    }

    {
        QwtPointSeriesData series(points);
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::Aos));
        QCOMPARE(view.size, n);
        QVERIFY(view.hasX());
        QVERIFY(!view.isFloat());
        QCOMPARE(view.points, series.samples().constData());
        for (int i = 0; i < n; i++) {
            QVERIFY(samePointBits(view.points[ i ], points[ i ]));
            QVERIFY(sameDoubleBits(qwtRawPointXAt(view, i), points[ i ].x()));
            QVERIFY(sameDoubleBits(qwtRawPointYAt(view, i), points[ i ].y()));
        }
    }
    {
        QwtPointArrayData< double > series(xd, yd);
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::SoaDouble));
        QCOMPARE(view.size, n);
        QVERIFY(view.hasX());
        QCOMPARE(view.xDouble, series.xData().constData());
        QCOMPARE(view.yDouble, series.yData().constData());
        for (int i = 0; i < n; i++) {
            QVERIFY(sameDoubleBits(view.xDouble[ i ], xd[ i ]));
            QVERIFY(sameDoubleBits(view.yDouble[ i ], yd[ i ]));
        }
    }
    {
        QwtPointArrayData< float > series(xf, yf);
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::SoaFloat));
        QCOMPARE(view.size, n);
        QVERIFY(view.hasX());
        QVERIFY(view.isFloat());
        QCOMPARE(view.xFloat, series.xData().constData());
        QCOMPARE(view.yFloat, series.yData().constData());
        for (int i = 0; i < n; i++) {
            QCOMPARE(view.xFloat[ i ], xf[ i ]);
            QCOMPARE(view.yFloat[ i ], yf[ i ]);
            QVERIFY(sameDoubleBits(qwtRawPointXAt(view, i), static_cast< double >(xf[ i ])));
            QVERIFY(sameDoubleBits(qwtRawPointYAt(view, i), static_cast< double >(yf[ i ])));
        }
    }
    {
        QwtCPointerData< double > series(xd.constData(), yd.constData(), static_cast< size_t >(n));
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::SoaDouble));
        QCOMPARE(view.xDouble, xd.constData());
        QCOMPARE(view.yDouble, yd.constData());
        QCOMPARE(view.size, n);
    }
    {
        QwtCPointerData< float > series(xf.constData(), yf.constData(), static_cast< size_t >(n));
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::SoaFloat));
        QCOMPARE(view.xFloat, xf.constData());
        QCOMPARE(view.yFloat, yf.constData());
        QCOMPARE(view.size, n);
    }
    {
        QwtValuePointData< double > series(yd);
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::YOnlyDouble));
        QVERIFY(!view.hasX());
        QCOMPARE(view.yDouble, series.yData().constData());
        for (int i = 0; i < n; i++) {
            QVERIFY(sameDoubleBits(qwtRawPointXAt(view, i), static_cast< double >(i)));
            QVERIFY(sameDoubleBits(qwtRawPointYAt(view, i), yd[ i ]));
        }
    }
    {
        QwtValuePointData< float > series(yf);
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::YOnlyFloat));
        QVERIFY(!view.hasX());
        QVERIFY(view.isFloat());
        QCOMPARE(view.yFloat, series.yData().constData());
        for (int i = 0; i < n; i++) {
            QVERIFY(sameDoubleBits(qwtRawPointXAt(view, i), static_cast< double >(i)));
            QVERIFY(sameDoubleBits(qwtRawPointYAt(view, i), static_cast< double >(yf[ i ])));
        }
    }
    {
        QwtCPointerValueData< double > series(yd.constData(), static_cast< size_t >(n));
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::YOnlyDouble));
        QCOMPARE(view.yDouble, yd.constData());
        QCOMPARE(view.size, n);
    }
    {
        QwtCPointerValueData< float > series(yf.constData(), static_cast< size_t >(n));
        const QwtRawPointView view = qwtRawPointView(&series);
        QVERIFY(view.isValid());
        QCOMPARE(static_cast< int >(view.format), static_cast< int >(QwtRawPointView::YOnlyFloat));
        QCOMPARE(view.yFloat, yf.constData());
        QCOMPARE(view.size, n);
    }
    {
        QwtPointSeriesData empty;
        const QwtRawPointView view = qwtRawPointView(&empty);
        QVERIFY(view.isValid());
        QCOMPARE(view.size, 0);
    }
}

void TestSimd::testRawPointViewRejectsDerived()
{
    QVector< QPointF > points;
    QVector< double > xd, yd;
    for (int i = 0; i < 6; i++) {
        points << QPointF(i + 0.25, i * i - 2.0);
        xd << i + 0.25;
        yd << i * i - 2.0;
    }

    PlainPointSeries plain(points);
    QVERIFY(!qwtRawPointView(&plain).isValid());

    DerivedPointSeriesData derivedSeries(points);
    QVERIFY(!qwtRawPointView(&derivedSeries).isValid());

    DerivedPointArrayData derivedArray(xd, yd);
    QVERIFY(!qwtRawPointView(&derivedArray).isValid());

    TestSyntheticData synthetic(23);
    QVERIFY(!qwtRawPointView(&synthetic).isValid());

    QVERIFY(!qwtRawPointView(nullptr).isValid());
}

namespace
{

void buildBoundsData(int n, QVector< QPointF >& points, QVector< double >& xd,
                     QVector< double >& yd, QVector< float >& xf, QVector< float >& yf)
{
    points.clear();
    xd.clear();
    yd.clear();
    xf.clear();
    yf.clear();

    for (int i = 0; i < n; i++) {
        // Values are multiples of 0.25 and therefore exactly representable as float.
        const double x = i * 0.5 - 3.25;
        const double y = std::round((std::sin(i * 0.31) * 8.0 + (i % 5)) * 4.0) * 0.25;
        xd << x;
        yd << y;
        xf << static_cast< float >(x);
        yf << static_cast< float >(y);
        points << QPointF(x, y);
    }
}

}  // namespace

void TestSimd::testBoundsAllContainers()
{
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildBoundsData(37, points, xd, yd, xf, yf);

    QVector< QPointF > valueDouble;
    QVector< QPointF > valueFloat;
    for (int i = 0; i < points.size(); i++) {
        valueDouble << QPointF(i, yd[ i ]);
        valueFloat << QPointF(i, static_cast< double >(yf[ i ]));
    }

    QwtPointSeriesData aos(points);
    verifyBounds(aos, points);

    QwtPointArrayData< double > arrDouble(xd, yd);
    verifyBounds(arrDouble, points);

    QwtPointArrayData< float > arrFloat(xf, yf);
    verifyBounds(arrFloat, points);

    QVector< double > cd = xd;
    QVector< double > rd = yd;
    QwtCPointerData< double > ptrDouble(cd.constData(), rd.constData(), static_cast< size_t >(cd.size()));
    verifyBounds(ptrDouble, points);

    QVector< float > cf = xf;
    QVector< float > rf = yf;
    QwtCPointerData< float > ptrFloat(cf.constData(), rf.constData(), static_cast< size_t >(cf.size()));
    verifyBounds(ptrFloat, points);

    QwtValuePointData< double > valueD(yd);
    verifyBounds(valueD, valueDouble);

    QwtValuePointData< float > valueF(yf);
    verifyBounds(valueF, valueFloat);

    QwtCPointerValueData< double > ptrValueD(rd.constData(), static_cast< size_t >(rd.size()));
    verifyBounds(ptrValueD, valueDouble);

    QwtCPointerValueData< float > ptrValueF(rf.constData(), static_cast< size_t >(rf.size()));
    verifyBounds(ptrValueF, valueFloat);
}

void TestSimd::testBoundsNonFiniteAndEmpty()
{
    const double nan = std::numeric_limits< double >::quiet_NaN();
    const double inf = std::numeric_limits< double >::infinity();

    QVector< double > xd, yd;
    for (int i = 0; i < 64; i++) {
        xd << i * 0.25 - 4.0;
        yd << ((i * 17) % 23) * 0.5 - 3.0;
    }
    xd[ 0 ] = nan;
    yd[ 1 ] = inf;
    xd[ 17 ] = inf;
    yd[ 18 ] = nan;
    yd[ 63 ] = -inf;
    xd[ 64 / 2 ] = -inf;

    QVector< float > xf, yf;
    for (int i = 0; i < xd.size(); i++) {
        xf << static_cast< float >(xd[ i ]);
        yf << static_cast< float >(yd[ i ]);
    }

    QVector< QPointF > points;
    for (int i = 0; i < xd.size(); i++)
        points << QPointF(xd[ i ], yd[ i ]);

    QVector< QPointF > valueDouble;
    QVector< QPointF > valueFloat;
    for (int i = 0; i < xd.size(); i++) {
        valueDouble << QPointF(i, yd[ i ]);
        valueFloat << QPointF(i, static_cast< double >(yf[ i ]));
    }

    QwtPointSeriesData aos(points);
    verifyBounds(aos, points);

    QwtPointArrayData< double > arrDouble(xd, yd);
    verifyBounds(arrDouble, points);

    QwtPointArrayData< float > arrFloat(xf, yf);
    verifyBounds(arrFloat, points);

    QwtValuePointData< double > valueD(yd);
    verifyBounds(valueD, valueDouble);

    QwtValuePointData< float > valueF(yf);
    verifyBounds(valueF, valueFloat);

    // 1% NaNs over a larger array must not disturb the extrema.
    QVector< QPointF > dirty;
    QVector< double > dirtyY;
    for (int i = 0; i < 4099; i++) {
        const double x = i * 0.25;
        double y = (i % 53) * 0.5;
        if (i % 101 == 7)
            y = nan;
        dirty << QPointF(x, y);
        dirtyY << y;
    }
    QwtPointSeriesData dirtySeries(dirty);
    verifyBounds(dirtySeries, dirty);
    QwtValuePointData< double > dirtyValue(dirtyY);
    QVector< QPointF > dirtyValuePoints;
    for (int i = 0; i < dirtyY.size(); i++)
        dirtyValuePoints << QPointF(i, dirtyY[ i ]);
    verifyBounds(dirtyValue, dirtyValuePoints);

    // Empty and all-invalid containers return the exact invalid rectangle.
    QVector< QPointF > emptyPoints;
    QwtPointSeriesData emptySeries;
    verifyBounds(emptySeries, emptyPoints);

    QVector< double > noX, noY;
    QwtPointArrayData< double > emptyArr(noX, noY);
    verifyBounds(emptyArr, emptyPoints);

    QVector< QPointF > allInvalid;
    for (int i = 0; i < 19; i++)
        allInvalid << QPointF(i % 2 == 0 ? nan : i, i % 3 == 0 ? inf : -inf);
    QwtPointSeriesData invalidSeries(allInvalid);
    verifyBounds(invalidSeries, allInvalid);

    // A single valid sample surrounded by invalid ones keeps its exact extent.
    QVector< QPointF > single;
    for (int i = 0; i < 19; i++)
        single << QPointF(nan, inf);
    single[ 9 ] = QPointF(-7.5, 12.25);
    QwtPointSeriesData singleSeries(single);
    verifyBounds(singleSeries, single);
}

void TestSimd::testBoundsExtremes()
{
    const double maxD = std::numeric_limits< double >::max();
    const double minD = std::numeric_limits< double >::lowest();

    QVector< QPointF > points;
    points << QPointF(maxD, -maxD) << QPointF(-maxD, maxD)
           << QPointF(0.0, 0.0) << QPointF(-0.0, -0.0)
           << QPointF(1e308, -1e308) << QPointF(-1e308, 1e308);

    QwtPointSeriesData aos(points);
    verifyBounds(aos, points, false);

    QVector< double > xd, yd;
    for (const QPointF& p : points) {
        xd << p.x();
        yd << p.y();
    }
    QwtPointArrayData< double > arr(xd, yd);
    verifyBounds(arr, points, false);

    QVector< QPointF > single;
    single << QPointF(3.5, -9.25);
    QwtPointSeriesData singleSeries(single);
    verifyBounds(singleSeries, single);
}

void TestSimd::testBoundsDerivedFallback()
{
    QVector< QPointF > points;
    QVector< double > xd, yd;
    for (int i = 0; i < 50; i++) {
        points << QPointF(i * 0.5 - 5.0, std::cos(i * 0.2) * 4.0);
        xd << i * 0.5;
        yd << i * 0.25 - 2.0;
    }

    PlainPointSeries plain(points);
    const QRectF plainGeneric = qwtBoundingRect(plain);
    QVERIFY(sameRectBits(plain.boundingRect(), plainGeneric));

    DerivedPointSeriesData derived(points);
    QVERIFY(!qwtRawPointView(&derived).isValid());
    QVERIFY(sameRectBits(derived.boundingRect(), qwtBoundingRect(derived)));

    DerivedPointArrayData derivedArray(xd, yd);
    QVERIFY(!qwtRawPointView(&derivedArray).isValid());
    QVERIFY(sameRectBits(derivedArray.boundingRect(), qwtBoundingRect(derivedArray)));

    // The derived sample() values must be used, not the base vectors.
    QVector< QPointF > transformed;
    for (int i = 0; i < xd.size(); i++)
        transformed << QPointF(xd[ i ] * 0.5 + 1.0, yd[ i ] + 2.0);
    const QRectF transformedExpected = expectedBounds(transformed);
    const QRectF transformedActual = derivedArray.boundingRect();
    const double scale = qMax(1.0, qMax(qAbs(transformedExpected.left()), qAbs(transformedExpected.right())));
    const double tolerance = 128.0 * DBL_EPSILON * scale;
    QVERIFY(qAbs(transformedActual.left() - transformedExpected.left()) <= tolerance);
    QVERIFY(qAbs(transformedActual.right() - transformedExpected.right()) <= tolerance);

    TestSyntheticData synthetic(101);
    QVERIFY(!qwtRawPointView(&synthetic).isValid());
    QVERIFY(sameRectBits(synthetic.boundingRect(), qwtBoundingRect(synthetic)));
}

void TestSimd::testBoundsCache()
{
    QVector< QPointF > first;
    QVector< QPointF > second;
    for (int i = 0; i < 30; i++) {
        first << QPointF(i, i * 2);
        second << QPointF(-i - 1, 100 - i * 3);
    }

    QwtPointSeriesData series(first);
    const QRectF firstRect = series.boundingRect();
    QVERIFY(sameRectAllowSignedZero(firstRect, expectedBounds(first)));

    series.setSamples(second);
    const QRectF secondRect = series.boundingRect();
    QVERIFY(sameRectAllowSignedZero(secondRect, expectedBounds(second)));
    QVERIFY(!sameRectBits(firstRect, secondRect));

    series.setSamples(QVector< QPointF >());
    QVERIFY(sameRectBits(series.boundingRect(), QRectF(1.0, 1.0, -2.0, -2.0)));

    series.setSamples(first);
    QVERIFY(sameRectAllowSignedZero(series.boundingRect(), expectedBounds(first)));
}

namespace
{

double testRoundValueF(double value)
{
    return (value >= 0.0) ? std::floor(value + 0.5) : std::ceil(value - 0.5);
}

QPolygonF referenceMinMax(const QVector< QPointF >& points,
                          const QwtScaleMap& xMap, const QwtScaleMap& yMap,
                          bool roundPoints, double dpr)
{
    QPolygonF polyline;
    const int n = points.size();
    if (n <= 0)
        return polyline;

    const int xPixels = qAbs(qRound((xMap.p2() - xMap.p1()) * dpr)) + 1;
    const int numBuckets = qMax(2, 2 * xPixels);

    const bool linear = xMap.isLinear() && yMap.isLinear();
    const double xCnv = xMap.cnv();
    const double xOff = xMap.p1() - xMap.ts1() * xCnv;
    const double yCnv = yMap.cnv();
    const double yOff = yMap.p1() - yMap.ts1() * yCnv;

    auto mapPoint = [ & ](const QPointF& point, double& px, double& py) -> bool {
        if (!std::isfinite(point.x()) || !std::isfinite(point.y()))
            return false;
        if (linear) {
            px = point.x() * xCnv + xOff;
            py = point.y() * yCnv + yOff;
        } else {
            px = xMap.transform(point.x());
            py = yMap.transform(point.y());
        }
        return true;
    };

    if (n <= numBuckets * 2) {
        // Below the activation threshold MinMax falls back to plain mapping.
        for (const QPointF& point : points) {
            if (roundPoints)
                return QPolygonF();  // not used by the test corpus
            polyline << QPointF(xMap.transform(point.x()), yMap.transform(point.y()));
        }
        return polyline;
    }

    const double bucketSize = static_cast< double >(n) / numBuckets;

    for (int b = 0; b < numBuckets; b++) {
        const int start = static_cast< int >(b * bucketSize);
        const int end = qMin(static_cast< int >((b + 1) * bucketSize) - 1, n - 1);

        double minX = 0.0, maxX = 0.0;
        double minY = DBL_MAX, maxY = -DBL_MAX;
        int minIdx = -1, maxIdx = -1;

        for (int i = start; i <= end; i++) {
            double px = 0.0, py = 0.0;
            if (!mapPoint(points[ i ], px, py))
                continue;

            if (minIdx < 0) {
                minIdx = maxIdx = i;
                minX = maxX = px;
                minY = maxY = py;
            } else {
                if (py < minY) {
                    minY = py;
                    minX = px;
                    minIdx = i;
                }
                if (py > maxY) {
                    maxY = py;
                    maxX = px;
                    maxIdx = i;
                }
            }
        }

        if (minIdx < 0)
            continue;

        double x1 = minX, y1 = minY, x2 = maxX, y2 = maxY;
        if (minIdx > maxIdx) {
            qSwap(x1, x2);
            qSwap(y1, y2);
        }
        if (roundPoints) {
            x1 = testRoundValueF(x1 * dpr) / dpr;
            y1 = testRoundValueF(y1 * dpr) / dpr;
            x2 = testRoundValueF(x2 * dpr) / dpr;
            y2 = testRoundValueF(y2 * dpr) / dpr;
        }

        polyline << QPointF(x1, y1);
        if (x1 != x2 || y1 != y2)
            polyline << QPointF(x2, y2);
    }

    return polyline;
}

QPolygonF runMinMax(QwtSeriesData< QPointF >& series,
                    const QwtScaleMap& xMap, const QwtScaleMap& yMap,
                    bool roundPoints, double dpr,
                    int from = 0, int to = -1)
{
    QwtPointMapper mapper;
    QwtPointMapper::TransformationFlags flags = QwtPointMapper::MinMaxReduce;
    if (roundPoints)
        flags |= QwtPointMapper::RoundPoints;
    mapper.setFlags(flags);
    mapper.setDevicePixelRatio(dpr);
    mapper.setBoundingRect(QRectF(0.0, 0.0,
                                  qAbs(xMap.p2() - xMap.p1()),
                                  qAbs(yMap.p2() - yMap.p1())));

    if (to < 0)
        to = static_cast< int >(series.size()) - 1;
    return mapper.toPolygonF(xMap, yMap, &series, from, to);
}

QwtScaleMap makeLinearMap(double s1, double s2, double p1, double p2)
{
    QwtScaleMap map;
    map.setScaleInterval(s1, s2);
    map.setPaintInterval(p1, p2);
    return map;
}

void buildDyadicPoints(int n, QVector< QPointF >& points,
                       QVector< double >& xd, QVector< double >& yd,
                       QVector< float >& xf, QVector< float >& yf)
{
    points.clear();
    xd.clear();
    yd.clear();
    xf.clear();
    yf.clear();

    for (int i = 0; i < n; i++) {
        const double x = static_cast< double >(i);
        const double y = std::round((std::sin(i * 0.031) * 20.0
                                     + std::sin(i * 0.17) * 3.0) * 8.0) / 8.0;
        points << QPointF(x, y);
        xd << x;
        yd << y;
        xf << static_cast< float >(x);
        yf << static_cast< float >(y);
    }
}

QVector< QPointF > valuePointsFromY(const QVector< double >& y)
{
    QVector< QPointF > points;
    for (int i = 0; i < y.size(); i++)
        points << QPointF(i, y[ i ]);
    return points;
}

QVector< QPointF > valuePointsFromY(const QVector< float >& y)
{
    QVector< QPointF > points;
    for (int i = 0; i < y.size(); i++)
        points << QPointF(i, static_cast< double >(y[ i ]));
    return points;
}

void verifyMinMaxSeries(QwtSeriesData< QPointF >& series,
                        const QVector< QPointF >& referencePoints,
                        const QwtScaleMap& xMap, const QwtScaleMap& yMap,
                        bool roundPoints, double dpr,
                        const char* label)
{
    const QPolygonF expected = referenceMinMax(referencePoints, xMap, yMap, roundPoints, dpr);
    const QPolygonF actual = runMinMax(series, xMap, yMap, roundPoints, dpr);
    QVERIFY2(samePolygonBits(actual, expected),
             qPrintable(QString("%1: output mismatch (%2 vs %3 points)")
                            .arg(QString::fromLatin1(label))
                            .arg(actual.size()).arg(expected.size())));
    QVERIFY2(actual.size() == expected.size(),
             qPrintable(QString("%1: size mismatch (%2 vs %3)")
                            .arg(QString::fromLatin1(label))
                            .arg(actual.size()).arg(expected.size())));
}

}  // namespace

void TestSimd::testMinMaxReferenceLayouts()
{
    const int n = 20000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 0.0, 600.0);

    QwtPointSeriesData aos(points);
    verifyMinMaxSeries(aos, points, xMap, yMap, false, 1.0, "aos");

    QwtPointArrayData< double > arrDouble(xd, yd);
    verifyMinMaxSeries(arrDouble, points, xMap, yMap, false, 1.0, "soa_double");

    QwtPointArrayData< float > arrFloat(xf, yf);
    verifyMinMaxSeries(arrFloat, points, xMap, yMap, false, 1.0, "soa_float");

    QVector< QPointF > valueDouble = valuePointsFromY(yd);
    QwtValuePointData< double > valueD(yd);
    verifyMinMaxSeries(valueD, valueDouble, xMap, yMap, false, 1.0, "value_double");

    QVector< QPointF > valueFloat = valuePointsFromY(yf);
    QwtValuePointData< float > valueF(yf);
    verifyMinMaxSeries(valueF, valueFloat, xMap, yMap, false, 1.0, "value_float");
}

void TestSimd::testMinMaxNonFinite()
{
    const double nan = std::numeric_limits< double >::quiet_NaN();
    const double inf = std::numeric_limits< double >::infinity();
    const int n = 20000;

    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);

    int minIndex = 0, maxIndex = 0;
    for (int i = 1; i < n; i++) {
        if (points[ i ].y() < points[ minIndex ].y())
            minIndex = i;
        if (points[ i ].y() > points[ maxIndex ].y())
            maxIndex = i;
    }
    points[ minIndex ].setX(nan);  // natural minimum has non-finite x
    points[ maxIndex ].setX(inf);  // natural maximum has non-finite x
    points[ 0 ].setY(nan);
    points[ 1 ].setY(inf);
    points[ 2 ].setY(-inf);
    points[ 5000 ].setX(-inf);
    points[ 5001 ].setY(nan);
    for (int i = 7; i < n; i += 97)
        points[ i ].setY(nan);

    for (int i = 0; i < n; i++) {
        xd[ i ] = points[ i ].x();
        yd[ i ] = points[ i ].y();
        xf[ i ] = static_cast< float >(xd[ i ]);
        yf[ i ] = static_cast< float >(yd[ i ]);
    }

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 0.0, 600.0);

    QwtPointSeriesData aos(points);
    verifyMinMaxSeries(aos, points, xMap, yMap, false, 1.0, "aos_nan");

    QwtPointArrayData< double > arrDouble(xd, yd);
    verifyMinMaxSeries(arrDouble, points, xMap, yMap, false, 1.0, "soa_double_nan");

    QVector< QPointF > floatPoints;
    for (int i = 0; i < n; i++)
        floatPoints << QPointF(static_cast< double >(xf[ i ]), static_cast< double >(yf[ i ]));
    QwtPointArrayData< float > arrFloat(xf, yf);
    verifyMinMaxSeries(arrFloat, floatPoints, xMap, yMap, false, 1.0, "soa_float_nan");

    QVector< QPointF > valueDouble = valuePointsFromY(yd);
    QwtValuePointData< double > valueD(yd);
    verifyMinMaxSeries(valueD, valueDouble, xMap, yMap, false, 1.0, "value_nan");

    QVector< QPointF > valueFloat = valuePointsFromY(yf);
    QwtValuePointData< float > valueF(yf);
    verifyMinMaxSeries(valueF, valueFloat, xMap, yMap, false, 1.0, "value_float_nan");

    const QPolygonF aosResult = runMinMax(aos, xMap, yMap, false, 1.0);
    for (const QPointF& p : aosResult) {
        QVERIFY(std::isfinite(p.x()));
        QVERIFY(std::isfinite(p.y()));
    }

    // All samples invalid: the bucketed path emits no point.
    QVector< QPointF > allInvalid;
    QVector< double > allInvalidY;
    for (int i = 0; i < 5000; i++) {
        const double y = (i % 2 == 0) ? nan : inf;
        allInvalid << QPointF(i, y);
        allInvalidY << y;
    }
    QwtPointSeriesData invalidSeries(allInvalid);
    const QPolygonF invalidResult = runMinMax(invalidSeries, makeLinearMap(0, 4999, 0, 900),
                                              yMap, false, 1.0);
    QVERIFY(invalidResult.isEmpty());

    QwtValuePointData< double > invalidValue(allInvalidY);
    const QPolygonF invalidValueResult = runMinMax(invalidValue, makeLinearMap(0, 4999, 0, 900),
                                                   yMap, false, 1.0);
    QVERIFY(invalidValueResult.isEmpty());
}

void TestSimd::testMinMaxMappingCollision()
{
    const int n = 20000;
    const double yLow = 1.0e12;
    const double yHigh = std::nextafter(yLow, std::numeric_limits< double >::infinity());

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(0.0, 1.0e12, 0.0, 1.0);
    const double yCnv = yMap.cnv();
    const double yOff = yMap.p1() - yMap.ts1() * yCnv;
    QCOMPARE(yLow * yCnv + yOff, yHigh * yCnv + yOff);

    QVector< QPointF > points;
    QVector< double > xd, yd;
    for (int i = 0; i < n; i++) {
        const double y = yHigh;
        points << QPointF(i, y);
        xd << i;
        yd << y;
    }
    // In bucket 0 the first (larger raw y) sample appears before the smaller
    // raw y sample, but both map to the same py. The new contract selects the
    // first index for both extrema; comparing raw y would select index 1.
    points[ 0 ].setY(yHigh);
    points[ 1 ].setY(yLow);
    yd[ 0 ] = yHigh;
    yd[ 1 ] = yLow;

    QwtPointSeriesData aos(points);
    verifyMinMaxSeries(aos, points, xMap, yMap, false, 1.0, "collision_aos");

    QwtPointArrayData< double > arr(xd, yd);
    verifyMinMaxSeries(arr, points, xMap, yMap, false, 1.0, "collision_soa");

    const QPolygonF result = runMinMax(aos, xMap, yMap, false, 1.0);
    for (const QPointF& p : result) {
        QVERIFY(p.x() >= 0.0);
        QVERIFY(p.x() <= 900.0);
    }
}

void TestSimd::testMinMaxReversedAndOverflow()
{
    const int n = 20000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap reversedY = makeLinearMap(-30.0, 30.0, 600.0, 0.0);

    QwtPointSeriesData aos(points);
    verifyMinMaxSeries(aos, points, xMap, reversedY, false, 1.0, "reversed_aos");

    QwtPointArrayData< double > arrDouble(xd, yd);
    verifyMinMaxSeries(arrDouble, points, xMap, reversedY, false, 1.0, "reversed_soa");

    QwtPointArrayData< float > arrFloat(xf, yf);
    verifyMinMaxSeries(arrFloat, points, xMap, reversedY, false, 1.0, "reversed_float");

    QVector< QPointF > valuePoints = valuePointsFromY(yd);
    QwtValuePointData< double > valueD(yd);
    verifyMinMaxSeries(valueD, valuePoints, xMap, reversedY, false, 1.0, "reversed_value");

    // Finite raw y values whose mapped py overflows to +-Inf must still take
    // part in the comparison, exactly like the generic scalar path.
    const QwtScaleMap overflowMap = makeLinearMap(-1.0e-10, 1.0e-10, 0.0, 600.0);
    QVector< QPointF > overflowPoints;
    QVector< double > overflowValues;
    for (int i = 0; i < n; i++) {
        double y = 0.0;
        if (i == 10)
            y = 1.0e308;
        else if (i == 5000)
            y = -1.0e308;
        else if (i == 15000)
            y = 1.0e308;
        overflowPoints << QPointF(i, y);
        overflowValues << y;
    }
    QwtPointSeriesData overflowAos(overflowPoints);
    verifyMinMaxSeries(overflowAos, overflowPoints, xMap, overflowMap, false, 1.0, "overflow_aos");

    QVector< double > overflowX;
    for (int i = 0; i < n; i++)
        overflowX << i;
    QwtPointArrayData< double > overflowArr(overflowX, overflowValues);
    verifyMinMaxSeries(overflowArr, overflowPoints, xMap, overflowMap, false, 1.0, "overflow_soa");

    QVector< QPointF > overflowValuePoints = valuePointsFromY(overflowValues);
    QwtValuePointData< double > overflowValue(overflowValues);
    verifyMinMaxSeries(overflowValue, overflowValuePoints, xMap, overflowMap, false, 1.0, "overflow_value");
}

void TestSimd::testMinMaxRoundingAndDpr()
{
    const int n = 20000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 0.0, 600.0);

    QwtPointSeriesData aos(points);
    QwtPointArrayData< double > arrDouble(xd, yd);
    QwtPointArrayData< float > arrFloat(xf, yf);
    QwtValuePointData< double > valueD(yd);
    QVector< QPointF > valuePoints = valuePointsFromY(yd);

    for (double dpr : { 1.0, 2.0 }) {
        for (bool roundPoints : { false, true }) {
            verifyMinMaxSeries(aos, points, xMap, yMap, roundPoints, dpr, "round_aos");
            verifyMinMaxSeries(arrDouble, points, xMap, yMap, roundPoints, dpr, "round_soa");
            verifyMinMaxSeries(arrFloat, points, xMap, yMap, roundPoints, dpr, "round_float");
            verifyMinMaxSeries(valueD, valuePoints, xMap, yMap, roundPoints, dpr, "round_value");
        }
    }
}

void TestSimd::testMinMaxNonDyadicMapping()
{
    // Non-dyadic data and non-exact map coefficients catch accidental FMA
    // contraction in the mapped kernel: the reference is computed with plain
    // scalar mul/add in this test translation unit.
    const int n = 20000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    for (int i = 0; i < n; i++) {
        const double x = static_cast< double >(i);
        const double y = 0.37 * std::sin(i * 0.011) + 0.19 * std::cos(i * 0.047)
            + 0.003 * (i % 17);
        points << QPointF(x, y);
        xd << x;
        yd << y;
        xf << static_cast< float >(x);
        yf << static_cast< float >(y);
    }

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-0.9, 0.83, 600.0, 0.0);

    QwtPointSeriesData aos(points);
    verifyMinMaxSeries(aos, points, xMap, yMap, false, 1.0, "nondyadic_aos");
    verifyMinMaxSeries(aos, points, xMap, yMap, true, 2.0, "nondyadic_aos_round");

    QwtPointArrayData< double > arrDouble(xd, yd);
    verifyMinMaxSeries(arrDouble, points, xMap, yMap, false, 1.0, "nondyadic_soa");

    QVector< QPointF > floatPoints;
    for (int i = 0; i < n; i++)
        floatPoints << QPointF(static_cast< double >(xf[ i ]), static_cast< double >(yf[ i ]));
    QwtPointArrayData< float > arrFloat(xf, yf);
    verifyMinMaxSeries(arrFloat, floatPoints, xMap, yMap, false, 1.0, "nondyadic_float");

    QVector< QPointF > valuePoints = valuePointsFromY(yd);
    QwtValuePointData< double > valueD(yd);
    verifyMinMaxSeries(valueD, valuePoints, xMap, yMap, false, 1.0, "nondyadic_value");
}

void TestSimd::testMinMaxThresholdAndFallback()
{
    const double nan = std::numeric_limits< double >::quiet_NaN();
    const double inf = std::numeric_limits< double >::infinity();

    // Below the activation threshold: direct mapping keeps non-finite samples.
    QVector< QPointF > small;
    small << QPointF(0.0, 1.0) << QPointF(1.0, nan) << QPointF(2.0, 3.0)
          << QPointF(3.0, inf) << QPointF(4.0, -2.0) << QPointF(5.0, 4.0)
          << QPointF(6.0, nan) << QPointF(7.0, 0.0);
    QwtPointSeriesData smallSeries(small);
    const QwtScaleMap smallX = makeLinearMap(0.0, 7.0, 0.0, 1.0);
    const QwtScaleMap smallY = makeLinearMap(-5.0, 5.0, 0.0, 80.0);
    const QPolygonF smallExpected = referenceMinMax(small, smallX, smallY, false, 1.0);
    const QPolygonF smallActual = runMinMax(smallSeries, smallX, smallY, false, 1.0);
    QVERIFY(samePolygonBits(smallActual, smallExpected));
    QVERIFY(std::isnan(smallActual[ 1 ].y()));
    QVERIFY(std::isinf(smallActual[ 3 ].y()));

    // Short buckets: 10000 points spread over 1802 buckets (<16 samples each).
    const int n = 10000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);
    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 0.0, 600.0);

    QwtPointSeriesData aos(points);
    QwtPointArrayData< double > arr(xd, yd);
    verifyMinMaxSeries(aos, points, xMap, yMap, false, 1.0, "short_bucket_aos");
    verifyMinMaxSeries(arr, points, xMap, yMap, false, 1.0, "short_bucket_soa");

    // Custom series, inherited point data and synthetic data use the generic
    // virtual sample() path.
    PlainPointSeries plain(points);
    verifyMinMaxSeries(plain, points, xMap, yMap, false, 1.0, "plain_series");

    QVector< QPointF > transformed;
    for (const QPointF& p : points)
        transformed << p + QPointF(0.5, -0.25);
    DerivedPointSeriesData derived(points);
    verifyMinMaxSeries(derived, transformed, xMap, yMap, false, 1.0, "derived_series");

    TestSyntheticData synth(10000);
    QVector< QPointF > synthPoints;
    for (int i = 0; i < 10000; i++)
        synthPoints << synth.sample(static_cast< size_t >(i));
    verifyMinMaxSeries(synth, synthPoints, makeLinearMap(0.0, 10.0, 0.0, 900.0),
                       makeLinearMap(-4.0, 5.0, 0.0, 600.0), false, 1.0, "synthetic");

    // Non-linear y map stays on the generic transform path.
    QVector< QPointF > logPoints;
    for (int i = 0; i < n; i++) {
        const double x = i * 0.01;
        const double y = std::exp(std::sin(i * 0.013) * 2.0 + 1.0);
        logPoints << QPointF(x, y);
    }
    QwtPointSeriesData logSeries(logPoints);
    QwtScaleMap logY = makeLinearMap(1.0, 1000.0, 0.0, 600.0);
    logY.setTransformation(new QwtLogTransform());
    verifyMinMaxSeries(logSeries, logPoints, makeLinearMap(0.0, 99.99, 0.0, 900.0),
                       logY, false, 1.0, "nonlinear");
}

void TestSimd::testMinMaxTieBreaks()
{
    const int n = 20000;
    QVector< QPointF > plateau;
    QVector< QPointF > alternating;
    QVector< QPointF > repeated;
    for (int i = 0; i < n; i++) {
        plateau << QPointF(i, 5.0);
        alternating << QPointF(i, (i % 2 == 0) ? 5.0 : 1.0);
        repeated << QPointF(i, ((i / 3) % 4 == 0) ? -2.0 : ((i + 1) % 3));
    }

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-5.0, 8.0, 0.0, 600.0);

    QwtPointSeriesData plateauSeries(plateau);
    verifyMinMaxSeries(plateauSeries, plateau, xMap, yMap, false, 1.0, "plateau");

    QwtPointSeriesData alternatingSeries(alternating);
    verifyMinMaxSeries(alternatingSeries, alternating, xMap, yMap, false, 1.0, "alternating");

    QwtPointSeriesData repeatedSeries(repeated);
    verifyMinMaxSeries(repeatedSeries, repeated, xMap, yMap, false, 1.0, "repeated");

    QVector< double > yd;
    for (const QPointF& p : plateau)
        yd << p.y();
    QwtValuePointData< double > valueD(yd);
    verifyMinMaxSeries(valueD, plateau, xMap, yMap, false, 1.0, "plateau_value");
}

namespace
{

QPolygonF runLttb(QwtSeriesData< QPointF >& series,
                  const QwtScaleMap& xMap, const QwtScaleMap& yMap,
                  bool roundPoints, double dpr,
                  int from = 0, int to = -1)
{
    QwtPointMapper mapper;
    QwtPointMapper::TransformationFlags flags = QwtPointMapper::LTTBReduce;
    if (roundPoints)
        flags |= QwtPointMapper::RoundPoints;
    mapper.setFlags(flags);
    mapper.setDevicePixelRatio(dpr);
    mapper.setBoundingRect(QRectF(0.0, 0.0,
                                  qAbs(xMap.p2() - xMap.p1()),
                                  qAbs(yMap.p2() - yMap.p1())));

    if (to < 0)
        to = static_cast< int >(series.size()) - 1;
    return mapper.toPolygonF(xMap, yMap, &series, from, to);
}

int countNonFinite(const QPolygonF& polygon)
{
    int count = 0;
    for (const QPointF& p : polygon) {
        if (!std::isfinite(p.x()))
            count++;
        if (!std::isfinite(p.y()))
            count++;
    }
    return count;
}

void verifyLttbGenericMatch(QwtSeriesData< QPointF >& series,
                            QwtSeriesData< QPointF >& genericReference,
                            const QwtScaleMap& xMap, const QwtScaleMap& yMap,
                            bool roundPoints, double dpr,
                            int from, int to, const char* label)
{
    QPolygonF actual;
    QPolygonF expected;
    if (from < 0) {
        actual = runLttb(series, xMap, yMap, roundPoints, dpr);
        expected = runLttb(genericReference, xMap, yMap, roundPoints, dpr);
    } else {
        actual = runLttb(series, xMap, yMap, roundPoints, dpr, from, to);
        expected = runLttb(genericReference, xMap, yMap, roundPoints, dpr, from, to);
    }

    QVERIFY2(samePolygonBits(actual, expected),
             qPrintable(QString("%1: LTTB output differs from generic scalar path (%2 vs %3 points)")
                            .arg(QString::fromLatin1(label))
                            .arg(actual.size()).arg(expected.size())));
}

}  // namespace

void TestSimd::testLttbLayoutsFinite()
{
    const int n = 20000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 600.0, 0.0);

    QwtPointSeriesData aos(points);
    PlainPointSeries generic(points);
    QwtPointArrayData< double > arrDouble(xd, yd);
    QwtPointArrayData< float > arrFloat(xf, yf);
    QVector< QPointF > valuePoints = valuePointsFromY(yd);
    QwtValuePointData< double > valueD(yd);

    verifyLttbGenericMatch(aos, generic, xMap, yMap, false, 1.0, -1, -1, "lttb_aos");
    verifyLttbGenericMatch(arrDouble, generic, xMap, yMap, false, 1.0, -1, -1, "lttb_soa_double");
    verifyLttbGenericMatch(arrFloat, generic, xMap, yMap, false, 1.0, -1, -1, "lttb_soa_float");

    PlainPointSeries genericValue(valuePoints);
    verifyLttbGenericMatch(valueD, genericValue, xMap, yMap, false, 1.0, -1, -1, "lttb_value");

    const QPolygonF aosOutput = runLttb(aos, xMap, yMap, false, 1.0);
    const int xPixels = qAbs(qRound((xMap.p2() - xMap.p1()))) + 1;
    QVERIFY(!aosOutput.isEmpty());
    QVERIFY(aosOutput.size() <= 4 * xPixels + qMax(2, xPixels));
    QCOMPARE(countNonFinite(aosOutput), 0);

    // Visible subrange: both raw and generic paths must agree exactly.
    const QwtScaleMap subX = makeLinearMap(4000.0, 16000.0, 0.0, 900.0);
    verifyLttbGenericMatch(aos, generic, subX, yMap, false, 1.0, 4000, 16000, "lttb_subrange_aos");
    verifyLttbGenericMatch(arrDouble, generic, subX, yMap, false, 1.0, 4000, 16000,
                           "lttb_subrange_soa");

    // Non-dyadic signal with non-exact map coefficients: raw and generic
    // paths must still agree bit for bit (catches FMA contraction in pass 2).
    QVector< QPointF > smooth;
    QVector< double > smoothX, smoothY;
    for (int i = 0; i < n; i++) {
        const double x = static_cast< double >(i);
        const double y = 0.43 * std::sin(i * 0.017) + 0.21 * std::cos(i * 0.061)
            + 0.002 * (i % 13);
        smooth << QPointF(x, y);
        smoothX << x;
        smoothY << y;
    }
    QwtPointSeriesData smoothAos(smooth);
    PlainPointSeries smoothGeneric(smooth);
    QwtPointArrayData< double > smoothSoa(smoothX, smoothY);
    const QwtScaleMap smoothYMap = makeLinearMap(-0.77, 0.69, 600.0, 0.0);
    verifyLttbGenericMatch(smoothAos, smoothGeneric, xMap, smoothYMap, false, 1.0, -1, -1,
                           "lttb_nondyadic_aos");
    verifyLttbGenericMatch(smoothSoa, smoothGeneric, xMap, smoothYMap, false, 1.0, -1, -1,
                           "lttb_nondyadic_soa");
    verifyLttbGenericMatch(smoothAos, smoothGeneric, xMap, smoothYMap, true, 2.0, -1, -1,
                           "lttb_nondyadic_round");
}

void TestSimd::testLttbNonFiniteAndThresholds()
{
    const double nan = std::numeric_limits< double >::quiet_NaN();
    const double inf = std::numeric_limits< double >::infinity();
    const int n = 20000;

    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);

    points[ 0 ].setY(nan);
    points[ 1 ].setX(inf);
    points[ 2 ].setY(inf);
    points[ 3 ].setX(nan);
    points[ 4 ].setY(-inf);
    points[ 5000 ].setY(nan);
    points[ 5001 ].setX(-inf);
    points[ n - 2 ].setY(inf);
    points[ n - 1 ].setX(nan);
    for (int i = 7; i < n; i += 97)
        points[ i ].setY(nan);

    for (int i = 0; i < n; i++) {
        xd[ i ] = points[ i ].x();
        yd[ i ] = points[ i ].y();
        xf[ i ] = static_cast< float >(xd[ i ]);
        yf[ i ] = static_cast< float >(yd[ i ]);
    }

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 600.0, 0.0);

    QwtPointSeriesData aos(points);
    PlainPointSeries generic(points);
    QwtPointArrayData< double > arrDouble(xd, yd);
    QVector< QPointF > floatPoints;
    for (int i = 0; i < n; i++)
        floatPoints << QPointF(static_cast< double >(xf[ i ]), static_cast< double >(yf[ i ]));
    PlainPointSeries genericFloat(floatPoints);
    QwtPointArrayData< float > arrFloat(xf, yf);

    verifyLttbGenericMatch(aos, generic, xMap, yMap, false, 1.0, -1, -1, "lttb_nan_aos");
    verifyLttbGenericMatch(arrDouble, generic, xMap, yMap, false, 1.0, -1, -1, "lttb_nan_soa");
    verifyLttbGenericMatch(arrFloat, genericFloat, xMap, yMap, false, 1.0, -1, -1,
                           "lttb_nan_float");

    const QPolygonF result = runLttb(aos, xMap, yMap, false, 1.0);
    QVERIFY(!result.isEmpty());
    QCOMPARE(countNonFinite(result), 0);
    QCOMPARE(countNonFinite(runLttb(arrDouble, xMap, yMap, false, 1.0)), 0);

    // All non-finite samples above the threshold produce an empty polyline.
    QVector< QPointF > allBad;
    QVector< double > allBadY;
    for (int i = 0; i < 5000; i++) {
        const double y = (i % 2 == 0) ? nan : inf;
        allBad << QPointF((i % 3 == 0) ? nan : i, y);
        allBadY << y;
    }
    QwtPointSeriesData allBadSeries(allBad);
    QwtValuePointData< double > allBadValue(allBadY);
    QVERIFY(runLttb(allBadSeries, xMap, yMap, false, 1.0).isEmpty());
    QVERIFY(runLttb(allBadValue, xMap, yMap, false, 1.0).isEmpty());

    // Below the activation threshold LTTB uses the plain no-round mapping,
    // which deliberately keeps NaN/Inf so that polyline gaps are preserved.
    QVector< QPointF > small;
    small << QPointF(0.0, 1.0) << QPointF(1.0, nan) << QPointF(2.0, 3.0)
          << QPointF(3.0, inf) << QPointF(4.0, -2.0) << QPointF(5.0, 4.0)
          << QPointF(6.0, nan) << QPointF(7.0, 0.0);
    QwtPointSeriesData smallSeries(small);
    const QwtScaleMap smallX = makeLinearMap(0.0, 7.0, 0.0, 1.0);
    const QwtScaleMap smallY = makeLinearMap(-5.0, 5.0, 0.0, 80.0);
    const QPolygonF smallActual = runLttb(smallSeries, smallX, smallY, false, 1.0);
    QPolygonF smallExpected;
    for (const QPointF& p : small)
        smallExpected << QPointF(smallX.transform(p.x()), smallY.transform(p.y()));
    QVERIFY(samePolygonBits(smallActual, smallExpected));
    QVERIFY(std::isnan(smallActual[ 1 ].y()));
    QVERIFY(std::isinf(smallActual[ 3 ].y()));

    // Finite raw y values whose mapped coordinates overflow to +/-Inf must
    // leave the SIMD admission check and still agree with the generic path.
    const QwtScaleMap overflowY = makeLinearMap(-1.0e-10, 1.0e-10, 600.0, 0.0);
    QVector< QPointF > overflowPoints;
    QVector< double > overflowX, overflowValues;
    for (int i = 0; i < n; i++) {
        double y = 0.0;
        if (i == 10 || i == 15000)
            y = 1.0e308;
        else if (i == 5000)
            y = -1.0e308;
        overflowPoints << QPointF(i, y);
        overflowX << i;
        overflowValues << y;
    }
    QwtPointSeriesData overflowAos(overflowPoints);
    PlainPointSeries overflowGeneric(overflowPoints);
    QwtPointArrayData< double > overflowSoa(overflowX, overflowValues);
    verifyLttbGenericMatch(overflowAos, overflowGeneric, xMap, overflowY, false, 1.0,
                          -1, -1, "lttb_overflow_aos");
    verifyLttbGenericMatch(overflowSoa, overflowGeneric, xMap, overflowY, false, 1.0,
                          -1, -1, "lttb_overflow_soa");
}

void TestSimd::testLttbNextValidNegative()
{
    const int n = 20000;
    const double nan = std::numeric_limits< double >::quiet_NaN();
    const double inf = std::numeric_limits< double >::infinity();

    QVector< QPointF > points;
    QVector< double > xd, yd;
    for (int i = 0; i < n; i++) {
        const double x = i;
        const double y = (i < 12000) ? std::sin(i * 0.02) * 20.0 : ((i % 2 == 0) ? nan : inf);
        points << QPointF(x, y);
        xd << x;
        yd << y;
    }

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 600.0, 0.0);

    QwtPointSeriesData aos(points);
    PlainPointSeries generic(points);
    QwtPointArrayData< double > arr(xd, yd);

    verifyLttbGenericMatch(aos, generic, xMap, yMap, false, 1.0, -1, -1, "empty_tail_aos");
    verifyLttbGenericMatch(arr, generic, xMap, yMap, false, 1.0, -1, -1, "empty_tail_soa");

    const QPolygonF result = runLttb(aos, xMap, yMap, false, 1.0);
    QVERIFY(!result.isEmpty());
    QCOMPARE(countNonFinite(result), 0);
}

void TestSimd::testLttbRoundingAndDpr()
{
    const int n = 20000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildDyadicPoints(n, points, xd, yd, xf, yf);

    const QwtScaleMap xMap = makeLinearMap(0.0, n - 1, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 600.0, 0.0);

    QwtPointSeriesData aos(points);
    PlainPointSeries generic(points);
    QwtPointArrayData< double > arrDouble(xd, yd);
    QwtPointArrayData< float > arrFloat(xf, yf);
    QVector< QPointF > valuePoints = valuePointsFromY(yd);
    PlainPointSeries genericValue(valuePoints);
    QwtValuePointData< double > valueD(yd);

    for (double dpr : { 1.0, 2.0 }) {
        for (bool roundPoints : { false, true }) {
            verifyLttbGenericMatch(aos, generic, xMap, yMap, roundPoints, dpr, -1, -1, "round_lttb_aos");
            verifyLttbGenericMatch(arrDouble, generic, xMap, yMap, roundPoints, dpr, -1, -1,
                                   "round_lttb_soa");
            verifyLttbGenericMatch(arrFloat, generic, xMap, yMap, roundPoints, dpr, -1, -1,
                                   "round_lttb_float");
            verifyLttbGenericMatch(valueD, genericValue, xMap, yMap, roundPoints, dpr, -1, -1,
                                   "round_lttb_value");

            const QPolygonF out = runLttb(aos, xMap, yMap, roundPoints, dpr);
            const int xPixels = qAbs(qRound((xMap.p2() - xMap.p1()) * dpr)) + 1;
            QVERIFY(out.size() <= 4 * xPixels + qMax(2, xPixels));
            QCOMPARE(countNonFinite(out), 0);
        }
    }
}

void TestSimd::testLttbFallbackPaths()
{
    const int n = 10000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    for (int i = 0; i < n; i++) {
        const double x = i * 0.01;
        const double y = std::round((std::sin(i * 0.021) * 18.0
                                     + std::sin(i * 0.13) * 4.0) * 8.0) / 8.0;
        points << QPointF(x, y);
        xd << x;
        yd << y;
    }

    const QwtScaleMap xMap = makeLinearMap(0.0, 99.99, 0.0, 900.0);
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 600.0, 0.0);

    // Custom and inherited series use the generic virtual sample() path.
    PlainPointSeries plain(points);
    DerivedPointSeriesData derived(points);
    QVector< QPointF > transformed;
    for (const QPointF& p : points)
        transformed << p + QPointF(0.5, -0.25);
    PlainPointSeries transformedPlain(transformed);

    const QPolygonF generic = runLttb(plain, xMap, yMap, false, 1.0);
    const QPolygonF derivedResult = runLttb(derived, xMap, yMap, false, 1.0);
    const QPolygonF transformedGeneric = runLttb(transformedPlain, xMap, yMap, false, 1.0);
    QVERIFY(samePolygonBits(derivedResult, transformedGeneric));
    QVERIFY(!generic.isEmpty());

    TestSyntheticData synthetic(10000);
    QVector< QPointF > synthPoints;
    for (int i = 0; i < 10000; i++)
        synthPoints << synthetic.sample(static_cast< size_t >(i));
    PlainPointSeries synthPlain(synthPoints);
    const QPolygonF synthActual = runLttb(synthetic, makeLinearMap(0.0, 10.0, 0.0, 900.0),
                                          makeLinearMap(-4.0, 5.0, 600.0, 0.0), false, 1.0);
    const QPolygonF synthExpected = runLttb(synthPlain, makeLinearMap(0.0, 10.0, 0.0, 900.0),
                                            makeLinearMap(-4.0, 5.0, 600.0, 0.0), false, 1.0);
    QVERIFY(samePolygonBits(synthActual, synthExpected));

    // A non-linear y map forces the generic path even for raw point containers.
    QVector< QPointF > logPoints;
    for (int i = 0; i < n; i++) {
        const double x = i * 0.01;
        const double y = std::exp(std::sin(i * 0.013) * 2.0 + 1.0);
        logPoints << QPointF(x, y);
    }
    QwtPointSeriesData logSeries(logPoints);
    PlainPointSeries logPlain(logPoints);
    QwtScaleMap logY = makeLinearMap(1.0, 1000.0, 600.0, 0.0);
    logY.setTransformation(new QwtLogTransform());
    const QwtScaleMap logX = makeLinearMap(0.0, 99.99, 0.0, 900.0);
    const QPolygonF logActual = runLttb(logSeries, logX, logY, false, 1.0);
    const QPolygonF logExpected = runLttb(logPlain, logX, logY, false, 1.0);
    QVERIFY(samePolygonBits(logActual, logExpected));
    QVERIFY(!logActual.isEmpty());
}

void TestSimd::testSimdBucketThresholdBoundaries()
{
    const QwtScaleMap yMap = makeLinearMap(-30.0, 30.0, 0.0, 600.0);

    // xPixels = 901 for a 900px paint interval at DPR 1:
    // MinMax uses 1802 buckets, LTTB uses 3604 buckets. n = width * buckets
    // therefore gives exactly the bucket widths around the 16-sample cutoff.
    for (int width : { 15, 16, 17 }) {
        const int minMaxN = width * 2 * 901;
        QVector< QPointF > minMaxPoints;
        QVector< double > xd, yd;
        QVector< float > xf, yf;
        buildDyadicPoints(minMaxN, minMaxPoints, xd, yd, xf, yf);
        const QwtScaleMap minMaxX = makeLinearMap(0.0, minMaxN - 1, 0.0, 900.0);
        QwtPointSeriesData minMaxAos(minMaxPoints);
        QwtPointArrayData< double > minMaxSoa(xd, yd);
        verifyMinMaxSeries(minMaxAos, minMaxPoints, minMaxX, yMap, false, 1.0, "boundary_minmax_aos");
        verifyMinMaxSeries(minMaxSoa, minMaxPoints, minMaxX, yMap, false, 1.0, "boundary_minmax_soa");

        const int lttbN = width * 4 * 901;
        QVector< QPointF > lttbPoints;
        buildDyadicPoints(lttbN, lttbPoints, xd, yd, xf, yf);
        const QwtScaleMap lttbX = makeLinearMap(0.0, lttbN - 1, 0.0, 900.0);
        QwtPointSeriesData lttbAos(lttbPoints);
        PlainPointSeries lttbGeneric(lttbPoints);
        QwtPointArrayData< double > lttbSoa(xd, yd);
        verifyLttbGenericMatch(lttbAos, lttbGeneric, lttbX, yMap, false, 1.0, -1, -1,
                               "boundary_lttb_aos");
        verifyLttbGenericMatch(lttbSoa, lttbGeneric, lttbX, yMap, false, 1.0, -1, -1,
                               "boundary_lttb_soa");
    }
}

namespace
{

const quint64 kFnvOffset = 0xcbf29ce484222325ULL;
const quint64 kFnvPrime = 0x00000100000001b3ULL;

void fnvByte(quint64& hash, quint8 byte)
{
    hash ^= byte;
    hash *= kFnvPrime;
}

void fnvU64(quint64& hash, quint64 value)
{
    for (int i = 0; i < 8; i++)
        fnvByte(hash, static_cast< quint8 >((value >> (8 * i)) & 0xffU));
}

quint64 hashPolyline(const QPolygonF& polyline)
{
    quint64 hash = kFnvOffset;
    fnvU64(hash, static_cast< quint64 >(polyline.size()));
    for (const QPointF& point : polyline) {
        quint64 xBits = 0, yBits = 0;
        const double x = point.x();
        const double y = point.y();
        std::memcpy(&xBits, &x, sizeof(xBits));
        std::memcpy(&yBits, &y, sizeof(yBits));
        fnvU64(hash, xBits);
        fnvU64(hash, yBits);
    }
    return hash;
}

void buildHarnessFinite(int n, QVector< QPointF >& points,
                        QVector< double >& xs, QVector< double >& ys,
                        QVector< float >& xf, QVector< float >& yf)
{
    const double pi = 3.14159265358979323846;
    points.resize(n);
    xs.resize(n);
    ys.resize(n);
    xf.resize(n);
    yf.resize(n);

    quint64 noiseState = 0x123456789abcdefULL;
    for (int i = 0; i < n; i++) {
        noiseState ^= noiseState >> 12;
        noiseState ^= noiseState << 25;
        noiseState ^= noiseState >> 27;
        const quint64 r = noiseState * 2685821657736338717ULL;
        const double noise = (static_cast< double >(r >> 11) / 9007199254740992.0) * 2.0 - 1.0;

        const double t = static_cast< double >(i) / (n - 1);
        const double x = static_cast< double >(i);
        double y = 0.02 * std::sin(2.0 * pi * 50.0 * t);
        y += 0.35 * std::exp(-0.5 * std::pow((t - 0.18) / 0.012, 2.0));
        y += 0.25 * std::exp(-0.5 * std::pow((t - 0.45) / 0.020, 2.0));
        y += 0.30 * std::exp(-0.5 * std::pow((t - 0.73) / 0.009, 2.0));
        y += 0.03 * noise;

        xs[ i ] = x;
        ys[ i ] = y;
        points[ i ] = QPointF(x, y);
        xf[ i ] = static_cast< float >(x);
        yf[ i ] = static_cast< float >(y);
    }
}

void buildHarnessTies(int n, QVector< QPointF >& points,
                      QVector< double >& xs, QVector< double >& ys)
{
    points.resize(n);
    xs.resize(n);
    ys.resize(n);
    for (int i = 0; i < n; i++) {
        double y = 0.0;
        switch (i % 8) {
        case 0:
        case 1:
        case 2:
            y = -0.30;
            break;
        case 3:
        case 4:
        case 5:
            y = 0.30;
            break;
        case 6:
            y = 0.0;
            break;
        default:
            y = -0.10;
            break;
        }
        if (i % 991 == 0)
            y = -0.50;
        if (i % 997 == 0)
            y = 0.50;

        xs[ i ] = static_cast< double >(i);
        ys[ i ] = y;
        points[ i ] = QPointF(xs[ i ], y);
    }
}

QwtScaleMap harnessFullX()
{
    return makeLinearMap(0.0, 999999.0, 0.0, 900.0);
}

QwtScaleMap harnessSubX()
{
    return makeLinearMap(200000.0, 799999.0, 0.0, 900.0);
}

QwtScaleMap harnessY()
{
    return makeLinearMap(-0.6, 0.7, 600.0, 0.0);
}

struct GoldenResult
{
    quint64 hash;
    int points;
};

GoldenResult runGolden(QwtSeriesData< QPointF >& series, bool lttb,
                       bool roundPoints, double dpr,
                       const QwtScaleMap& xMap, const QwtScaleMap& yMap,
                       int from = 0, int to = -1)
{
    QwtPointMapper mapper;
    QwtPointMapper::TransformationFlags flags = lttb
        ? QwtPointMapper::LTTBReduce : QwtPointMapper::MinMaxReduce;
    if (roundPoints)
        flags |= QwtPointMapper::RoundPoints;
    mapper.setFlags(flags);
    mapper.setDevicePixelRatio(dpr);
    mapper.setBoundingRect(QRectF(0.0, 0.0, 900.0, 600.0));
    if (to < 0)
        to = static_cast< int >(series.size()) - 1;
    const QPolygonF output = mapper.toPolygonF(xMap, yMap, &series, from, to);

    GoldenResult result;
    result.hash = hashPolyline(output);
    result.points = output.size();
    return result;
}

void verifyGolden(const GoldenResult& result, const char* expectedHash,
                  int expectedPoints, const char* label)
{
    const QString actualHash = QString::number(result.hash, 16).rightJustified(16, QLatin1Char('0'));
    QVERIFY2(actualHash == QLatin1String(expectedHash),
             qPrintable(QString("%1: hash %2, expected %3")
                            .arg(QString::fromLatin1(label))
                            .arg(actualHash)
                            .arg(QString::fromLatin1(expectedHash))));
    QVERIFY2(result.points == expectedPoints,
             qPrintable(QString("%1: output points %2, expected %3")
                            .arg(QString::fromLatin1(label)).arg(result.points).arg(expectedPoints)));
}

}  // namespace

void TestSimd::testGoldenBaselineHashes()
{
#if !defined(NDEBUG) || !defined(_MSC_VER) || !defined(_M_X64)
    QSKIP("Golden baseline hashes were recorded with the MSVC x64 Release CRT math; "
          "other CRT/libm builds can generate the transcendental input signal with different low bits.");
#endif

    const int n = 1000000;
    QVector< QPointF > points;
    QVector< double > xd, yd;
    QVector< float > xf, yf;
    buildHarnessFinite(n, points, xd, yd, xf, yf);

    QwtPointSeriesData aos(points);
    QwtPointArrayData< double > arrDouble(xd, yd);
    QwtPointArrayData< float > arrFloat(xf, yf);
    QwtValuePointData< double > valueD(yd);

    const QwtScaleMap xMap = harnessFullX();
    const QwtScaleMap subX = harnessSubX();
    const QwtScaleMap yMap = harnessY();

    // MinMax finite, subpixel, DPR=1, full range.
    verifyGolden(runGolden(aos, false, false, 1.0, xMap, yMap),
                 "be82f22ce9f96d4a", 3604, "minmax finite AoS");
    verifyGolden(runGolden(arrDouble, false, false, 1.0, xMap, yMap),
                 "be82f22ce9f96d4a", 3604, "minmax finite SoA double");
    verifyGolden(runGolden(valueD, false, false, 1.0, xMap, yMap),
                 "be82f22ce9f96d4a", 3604, "minmax finite y-only");
    verifyGolden(runGolden(arrFloat, false, false, 1.0, xMap, yMap),
                 "69ee417e5f443646", 3604, "minmax finite SoA float");

    // LTTB finite, subpixel, DPR=1, full range.
    verifyGolden(runGolden(aos, true, false, 1.0, xMap, yMap),
                 "575b5d724718b479", 4505, "lttb finite AoS");
    verifyGolden(runGolden(arrDouble, true, false, 1.0, xMap, yMap),
                 "575b5d724718b479", 4505, "lttb finite SoA double");
    verifyGolden(runGolden(valueD, true, false, 1.0, xMap, yMap),
                 "575b5d724718b479", 4505, "lttb finite y-only");
    verifyGolden(runGolden(arrFloat, true, false, 1.0, xMap, yMap),
                 "d2c22264c09ded5f", 4505, "lttb finite SoA float");

    // LTTB subrange, DPR=2 and RoundPoints.
    verifyGolden(runGolden(aos, true, false, 1.0, subX, yMap, 200000, 799999),
                 "e976b7fcc2084863", 4505, "lttb subrange AoS");
    verifyGolden(runGolden(arrDouble, true, false, 2.0, xMap, yMap),
                 "acbcd39816456495", 9005, "lttb DPR2 SoA");
    verifyGolden(runGolden(aos, true, true, 2.0, xMap, yMap),
                 "5ffd1646f9bb94a1", 8696, "lttb round DPR2 AoS");
    verifyGolden(runGolden(arrDouble, true, true, 1.0, subX, yMap, 200000, 799999),
                 "de0ba63dd8f4d641", 4244, "lttb round subrange SoA");

    // MinMax 1% NaN above the threshold must match the pre-change canonical hash.
    QVector< QPointF > nanPoints = points;
    QVector< double > nanY = yd;
    for (int i = 0; i < n; i += 100) {
        const double nan = std::numeric_limits< double >::quiet_NaN();
        nanPoints[ i ].setY(nan);
        nanY[ i ] = nan;
    }
    QwtPointSeriesData nanAos(nanPoints);
    QwtPointArrayData< double > nanSoa(xd, nanY);
    verifyGolden(runGolden(nanAos, false, false, 1.0, xMap, yMap),
                 "9b87a11f80010a8f", 3604, "minmax 1% NaN AoS");
    verifyGolden(runGolden(nanSoa, false, false, 1.0, xMap, yMap),
                 "9b87a11f80010a8f", 3604, "minmax 1% NaN SoA");

    // MinMax ties: the old SoA raw path disagreed with the canonical AoS
    // scalar path in all four rounding/DPR combinations. After the mapped-py
    // comparison and first-index tie rule both layouts must agree.
    QVector< QPointF > tiePoints;
    QVector< double > tieX, tieY;
    buildHarnessTies(n, tiePoints, tieX, tieY);
    QwtPointSeriesData tieAos(tiePoints);
    QwtPointArrayData< double > tieSoa(tieX, tieY);

    struct TieCase
    {
        bool round;
        double dpr;
        const char* hash;
        int points;
    };
    const TieCase tieCases[] = {
        { false, 1.0, "6aec0077221df1f5", 3604 },
        { false, 2.0, "9eb2968a8e737005", 7204 },
        { true, 1.0, "7d4ee46f9a61a848", 3604 },
        { true, 2.0, "f7d5918854e3bdec", 7204 }
    };
    for (const TieCase& tc : tieCases) {
        const GoldenResult aosResult = runGolden(tieAos, false, tc.round, tc.dpr, xMap, yMap);
        const GoldenResult soaResult = runGolden(tieSoa, false, tc.round, tc.dpr, xMap, yMap);
        verifyGolden(aosResult, tc.hash, tc.points, "minmax ties AoS");
        verifyGolden(soaResult, tc.hash, tc.points, "minmax ties SoA");
    }
}

QTEST_GUILESS_MAIN(TestSimd)
#include "test_simd.moc"
