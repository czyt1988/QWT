/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2026   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#include "test_scale_draw.h"

#include <qwt_scale_div.h>
#include <qwt_scale_draw.h>
#include <qwt_scale_map.h>
#include <qwt_scale_widget.h>
#include <qwt_date.h>
#include <qwt_date_scale_draw.h>
#include <qwt_text_scale_draw.h>
#include <qwt_text.h>

#include <QDateTime>
#include <QImage>
#include <QLocale>
#include <QPainter>
#include <QPalette>
#include <QVector>

namespace
{

/**
 * @brief Scale draw recording every tick that reaches the painter
 */
class CountingScaleDraw : public QwtScaleDraw
{
public:
    struct Tick
    {
        double value;
        double length;
    };

    mutable QVector< Tick > drawn;

protected:
    void drawTick(QPainter* painter, double value, double len) const override
    {
        drawn.append({ value, len });
        QwtScaleDraw::drawTick(painter, value, len);
    }
};

QVector< CountingScaleDraw::Tick > paintedTicks(const QwtScaleDiv& scaleDiv)
{
    CountingScaleDraw scaleDraw;
    scaleDraw.enableComponent(QwtAbstractScaleDraw::Labels, false);
    scaleDraw.enableComponent(QwtAbstractScaleDraw::Backbone, false);
    scaleDraw.setAlignment(QwtScaleDraw::LeftScale);  // vertical, ticks to the left
    scaleDraw.setTickLength(QwtScaleDiv::MajorTick, 8.0);
    scaleDraw.setTickLength(QwtScaleDiv::MediumTick, 5.0);
    scaleDraw.setTickLength(QwtScaleDiv::MinorTick, 3.0);

    // move()/setLength() derive the paint interval from the origin/length
    scaleDraw.scaleMap().setScaleInterval(scaleDiv.lowerBound(), scaleDiv.upperBound());
    scaleDraw.move(16, 20);
    scaleDraw.setLength(400.0);
    scaleDraw.setScaleDiv(scaleDiv);

    QImage image(24, 440, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);

    QPalette palette;
    palette.setColor(QPalette::WindowText, Qt::black);
    palette.setColor(QPalette::Text, Qt::black);

    QPainter painter(&image);
    scaleDraw.draw(&painter, palette);
    painter.end();

    return scaleDraw.drawn;
}

bool containsTick(const QVector< CountingScaleDraw::Tick >& ticks, double value, double length)
{
    for (const auto& tick : ticks) {
        if (qFuzzyCompare(tick.value, value) && qFuzzyCompare(tick.length, length))
            return true;
    }

    return false;
}

class QwtScaleDrawAccess : public QwtScaleDraw
{
public:
    const QwtText& cachedLabel(const QFont& font, double value) const
    {
        return tickLabel(font, value);
    }
};

int countTicks(const QVector< CountingScaleDraw::Tick >& ticks, double value)
{
    int count = 0;
    for (const auto& tick : ticks) {
        if (qFuzzyCompare(tick.value, value))
            ++count;
    }

    return count;
}

} // namespace

void TestScaleDraw::ticksAreSortedAndDeduplicated()
{
    QwtScaleDiv scaleDiv(0.0, 100.0);
    scaleDiv.setTicks(QwtScaleDiv::MinorTick, { 12.0, 5.0, 12.0, 24.5, 5.0 });

    QCOMPARE(scaleDiv.ticks(QwtScaleDiv::MinorTick), (QList< double >{ 5.0, 12.0, 24.5 }));
}

void TestScaleDraw::duplicateValuesArePaintedOnce()
{
    QwtScaleDiv scaleDiv(0.0, 100.0);
    scaleDiv.setTicks(QwtScaleDiv::MajorTick, { 0.0, 100.0 });
    scaleDiv.setTicks(QwtScaleDiv::MinorTick, { 25.0, 25.0, 25.0, 50.0, 50.0 });

    const QVector< CountingScaleDraw::Tick > ticks = paintedTicks(scaleDiv);

    QCOMPARE(countTicks(ticks, 25.0), 1);
    QCOMPARE(countTicks(ticks, 50.0), 1);
    QCOMPARE(countTicks(ticks, 0.0), 1);   // major
    QCOMPARE(countTicks(ticks, 100.0), 1);
    QCOMPARE(ticks.size(), 4);
}

void TestScaleDraw::coincidentTicksKeepTheLongestLength()
{
    // The date engine can collapse a minor tick onto a major tick - the
    // position must keep the major length (8.0), not be painted twice
    QwtScaleDiv scaleDiv(0.0, 100.0);
    scaleDiv.setTicks(QwtScaleDiv::MajorTick, { 50.0 });
    scaleDiv.setTicks(QwtScaleDiv::MediumTick, { 50.0, 75.0 });
    scaleDiv.setTicks(QwtScaleDiv::MinorTick, { 50.0, 75.0, 25.0 });

    const QVector< CountingScaleDraw::Tick > ticks = paintedTicks(scaleDiv);

    QCOMPARE(countTicks(ticks, 50.0), 1);
    QVERIFY(containsTick(ticks, 50.0, 8.0));  // major length

    QCOMPARE(countTicks(ticks, 75.0), 1);
    QVERIFY(containsTick(ticks, 75.0, 5.0));  // medium length

    QCOMPARE(countTicks(ticks, 25.0), 1);
    QVERIFY(containsTick(ticks, 25.0, 3.0));  // minor length
    QCOMPARE(ticks.size(), 3);
}

void TestScaleDraw::ticksOutsideTheIntervalAreSkipped()
{
    QwtScaleDiv scaleDiv(0.0, 100.0);
    scaleDiv.setTicks(QwtScaleDiv::MinorTick, { -10.0, 25.0, 120.0 });

    const QVector< CountingScaleDraw::Tick > ticks = paintedTicks(scaleDiv);

    QCOMPARE(ticks.size(), 1);
    QVERIFY(containsTick(ticks, 25.0, 3.0));
}

void TestScaleDraw::prefixAndSuffixOnLowerBoundOnly()
{
    QwtScaleDiv scaleDiv(0.0, 100.0);
    scaleDiv.setTicks(QwtScaleDiv::MajorTick, { 0.0, 50.0, 100.0 });

    QwtScaleDraw scaleDraw;
    scaleDraw.setScaleDiv(scaleDiv);
    scaleDraw.setPrefix("~");
    scaleDraw.setSuffix(" nm");

    QCOMPARE(scaleDraw.prefix(), QString("~"));
    QCOMPARE(scaleDraw.suffix(), QString(" nm"));
    QCOMPARE(scaleDraw.label(0.0).text(), "~" + QLocale().toString(0.0) + " nm");
    QCOMPARE(scaleDraw.label(50.0).text(), QLocale().toString(50.0));
    QCOMPARE(scaleDraw.label(100.0).text(), QLocale().toString(100.0));
}

void TestScaleDraw::prefixSuffixInvalidateCache()
{
    QwtScaleDiv scaleDiv(0.0, 100.0);
    scaleDiv.setTicks(QwtScaleDiv::MajorTick, { 0.0, 50.0, 100.0 });

    QwtScaleDrawAccess scaleDraw;
    scaleDraw.setScaleDiv(scaleDiv);

    const QFont font;
    QCOMPARE(scaleDraw.cachedLabel(font, 0.0).text(), QLocale().toString(0.0));

    scaleDraw.setSuffix(" nm");
    QCOMPARE(scaleDraw.cachedLabel(font, 0.0).text(), QLocale().toString(0.0) + " nm");

    scaleDraw.setPrefix("~");
    QCOMPARE(scaleDraw.cachedLabel(font, 0.0).text(), "~" + QLocale().toString(0.0) + " nm");
}

void TestScaleDraw::scaleWidgetForwardsPrefixSuffix()
{
    QwtScaleWidget widget;
    widget.setScaleDiv(QwtScaleDiv(0.0, 100.0));
    widget.setPrefix("~");
    widget.setSuffix(" nm");

    QCOMPARE(widget.prefix(), QString("~"));
    QCOMPARE(widget.suffix(), QString(" nm"));
    QCOMPARE(widget.scaleDraw()->label(0.0).text(), "~" + QLocale().toString(0.0) + " nm");
    QCOMPARE(widget.scaleDraw()->label(50.0).text(), QLocale().toString(50.0));
}

void TestScaleDraw::prefixSuffixOnDateScaleLabels()
{
    const QDateTime start(QDate(2026, 1, 1), QTime(0, 0), Qt::UTC);
    const QDateTime middle = start.addDays(1);
    const QDateTime end    = start.addDays(2);

    QwtScaleDiv scaleDiv(QwtDate::toDouble(start), QwtDate::toDouble(end));
    scaleDiv.setTicks(QwtScaleDiv::MajorTick,
                      { QwtDate::toDouble(start), QwtDate::toDouble(middle), QwtDate::toDouble(end) });

    QwtDateScaleDraw scaleDraw(Qt::UTC);
    for (int type = QwtDate::Millisecond; type <= QwtDate::Year; ++type) {
        scaleDraw.setDateFormat(static_cast< QwtDate::IntervalType >(type), QStringLiteral("yyyy-MM-dd"));
    }
    scaleDraw.setScaleDiv(scaleDiv);
    scaleDraw.setPrefix(QStringLiteral("date:"));
    scaleDraw.setSuffix(QStringLiteral(" (UTC)"));

    // The lower bound gets the decoration, the other ticks stay unchanged
    QCOMPARE(scaleDraw.label(QwtDate::toDouble(start)).text(), QStringLiteral("date:2026-01-01 (UTC)"));
    QCOMPARE(scaleDraw.label(QwtDate::toDouble(middle)).text(), QStringLiteral("2026-01-02"));
    QCOMPARE(scaleDraw.label(QwtDate::toDouble(end)).text(), QStringLiteral("2026-01-03"));
}

void TestScaleDraw::prefixSuffixOnTextScaleLabels()
{
    QwtScaleDiv scaleDiv(0.0, 1.0);
    scaleDiv.setTicks(QwtScaleDiv::MajorTick, { 0.0, 1.0 });

    QwtTextScaleDraw scaleDraw;
    QMap< double, QString > labelMap;
    labelMap.insert(0.0, QStringLiteral("off"));
    labelMap.insert(1.0, QStringLiteral("on"));
    scaleDraw.setLabelMap(labelMap);
    scaleDraw.setScaleDiv(scaleDiv);
    scaleDraw.setPrefix(QStringLiteral("["));
    scaleDraw.setSuffix(QStringLiteral("]"));

    // The lower bound gets the decoration, the other tick stays unchanged
    QCOMPARE(scaleDraw.label(0.0).text(), QStringLiteral("[off]"));
    QCOMPARE(scaleDraw.label(1.0).text(), QStringLiteral("on"));
    // A value without a mapped label stays empty and is not decorated
    QVERIFY(scaleDraw.label(0.5).text().isEmpty());
}

void TestScaleDraw::scaleWidgetKeepsPrefixSuffixOnSetScaleDraw()
{
    QwtScaleWidget widget;
    widget.setScaleDiv(QwtScaleDiv(0.0, 100.0));
    widget.setPrefix(QStringLiteral("~"));
    widget.setSuffix(QStringLiteral(" nm"));

    // Replacing the scale draw (for example to switch an axis to a date or
    // category scale) must not drop the prefix and suffix set on the widget
    auto* dateDraw = new QwtDateScaleDraw(Qt::UTC);
    widget.setScaleDraw(dateDraw);
    QCOMPARE(widget.scaleDraw(), dateDraw);
    QCOMPARE(widget.prefix(), QStringLiteral("~"));
    QCOMPARE(widget.suffix(), QStringLiteral(" nm"));
    QCOMPARE(dateDraw->prefix(), QStringLiteral("~"));
    QCOMPARE(dateDraw->suffix(), QStringLiteral(" nm"));
}

QTEST_MAIN(TestScaleDraw)
#include "test_scale_draw.moc"
