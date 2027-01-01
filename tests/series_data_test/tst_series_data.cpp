/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2027   ChenZongYan <czy.t@163.com>
 *
 * Tests for the QwtSeriesData::firstSample() / lastSample() convenience
 * accessors.
 *****************************************************************************/

#include <QTest>
#include <QVector>

#include <qwt_series_data.h>
#include <qwt_point_data.h>
#include <qwt_samples.h>

namespace
{
/*
    A minimal series recording how often sample() is called. The helper
    accessors must forward to sample(0) and sample(size() - 1).
 */
class CountingSeries : public QwtSeriesData< QPointF >
{
public:
    explicit CountingSeries(int count)
        : m_count(count)
    {
    }

    size_t size() const override
    {
        return static_cast< size_t >(m_count);
    }

    QPointF sample(size_t index) const override
    {
        ++m_sampleCalls;
        m_lastIndex = index;
        return QPointF(static_cast< double >(index), static_cast< double >(index) * 2.0);
    }

    QRectF boundingRect() const override
    {
        if (m_count <= 0)
            return QRectF();

        return QRectF(0.0, 0.0, static_cast< double >(m_count - 1), static_cast< double >(m_count - 1) * 2.0);
    }

    int m_count;
    mutable int m_sampleCalls = 0;
    mutable size_t m_lastIndex = 0;
};
}

class TestSeriesData : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void pointSeriesData();
    void intervalSeriesData();
    void customSeriesForwardsToSample();
    void singleSampleIsFirstAndLast();
};

void TestSeriesData::pointSeriesData()
{
    const QVector< QPointF > points { QPointF(1.0, 2.0), QPointF(3.0, 4.0), QPointF(5.0, 6.0) };
    QwtPointSeriesData data(points);

    QCOMPARE(data.firstSample(), QPointF(1.0, 2.0));
    QCOMPARE(data.lastSample(), QPointF(5.0, 6.0));
}

void TestSeriesData::intervalSeriesData()
{
    const QVector< QwtIntervalSample > intervals {
        QwtIntervalSample(1.0, 0.0, 2.0),
        QwtIntervalSample(2.0, 1.5, 2.5),
        QwtIntervalSample(3.0, 2.0, 4.0)
    };
    QwtIntervalSeriesData data(intervals);

    QCOMPARE(data.firstSample().value, 1.0);
    QCOMPARE(data.firstSample().interval.minValue(), 0.0);
    QCOMPARE(data.lastSample().value, 3.0);
    QCOMPARE(data.lastSample().interval.maxValue(), 4.0);
}

void TestSeriesData::customSeriesForwardsToSample()
{
    CountingSeries series(5);

    const QPointF first = series.firstSample();
    QCOMPARE(first, QPointF(0.0, 0.0));
    QCOMPARE(series.m_sampleCalls, 1);
    QCOMPARE(series.m_lastIndex, size_t(0));

    const QPointF last = series.lastSample();
    QCOMPARE(last, QPointF(4.0, 8.0));
    QCOMPARE(series.m_sampleCalls, 2);
    QCOMPARE(series.m_lastIndex, size_t(4));
}

void TestSeriesData::singleSampleIsFirstAndLast()
{
    const QVector< QPointF > points { QPointF(-1.5, 7.25) };
    QwtPointSeriesData data(points);

    QCOMPARE(data.firstSample(), QPointF(-1.5, 7.25));
    QCOMPARE(data.lastSample(), QPointF(-1.5, 7.25));
    QVERIFY(data.firstSample() == data.lastSample());
}

QTEST_APPLESS_MAIN(TestSeriesData)
#include "tst_series_data.moc"
