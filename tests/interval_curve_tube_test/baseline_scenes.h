/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *
 * Reference scenes used to record the default (TubeAsLines disabled) rendering
 * before and after the line renderer was introduced. The scenes are rendered
 * into PNG files and hashed on demand through the --dump-default mode of the
 * test executable; the hashes are recorded in BENCHMARK.md.
 *****************************************************************************/

#ifndef QWT_INTERVAL_CURVE_BASELINE_SCENES_H
#define QWT_INTERVAL_CURVE_BASELINE_SCENES_H

#include <QApplication>
#include <QCryptographicHash>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QLinearGradient>
#include <QPainter>
#include <QPixmap>
#include <QwtPlot>
#include <qwt_painter.h>
#include <qwt_plot_intervalcurve.h>
#include <qwt_plot_renderer.h>
#include <qwt_samples.h>
#include <qwt_scale_map.h>

#include <algorithm>

namespace baseline_scenes
{
const int IMG_W = 320;
const int IMG_H = 240;
const QRectF CANVAS(8.0, 8.0, 304.0, 224.0);

inline QwtScaleMap makeXMap(bool reversed = false)
{
    QwtScaleMap m;
    m.setScaleInterval(0.0, 10.0);
    if (reversed)
        m.setPaintInterval(CANVAS.right(), CANVAS.left());
    else
        m.setPaintInterval(CANVAS.left(), CANVAS.right());
    return m;
}

inline QwtScaleMap makeYMap(bool reversed = false)
{
    QwtScaleMap m;
    m.setScaleInterval(0.0, 10.0);
    if (reversed)
        m.setPaintInterval(CANVAS.top(), CANVAS.bottom());
    else
        m.setPaintInterval(CANVAS.bottom(), CANVAS.top());
    return m;
}

inline QVector< QwtIntervalSample > makeSamples(int count, double x0, double x1, bool descending = false)
{
    QVector< QwtIntervalSample > samples;
    samples.reserve(count);
    for (int i = 0; i < count; i++) {
        const double t = (count > 1) ? double(i) / double(count - 1) : 0.0;
        const double x = x0 + (x1 - x0) * t;
        const double y = 5.0 + 2.0 * std::sin(x * 1.7) + 0.4 * std::sin(x * 9.0);
        const double half = 0.5 + 0.35 * std::sin(x * 3.1);
        samples.append(QwtIntervalSample(x, y - half, y + half));
    }
    if (descending)
        std::reverse(samples.begin(), samples.end());
    return samples;
}

struct SceneSpec
{
    QString name;
    QVector< QwtIntervalSample > samples;
    Qt::Orientation orientation = Qt::Vertical;
    bool valueReversed = false;
    bool intervalReversed = false;
    bool clipPolygons = true;
    bool antialiased = false;
    bool noPen = false;
    int brushMode = 0;    // 0 solid, 1 gradient, 2 texture, 3 none
    int penWidthMode = 0; // 0 normal, 1 thick
    bool painterClip = true;
    int from = 0;
    int to = -1;
};

inline SceneSpec baseScene(const QString& name)
{
    SceneSpec s;
    s.name = name;
    s.samples = makeSamples(160, 0.2, 9.8);
    return s;
}

inline void populateCurve(QwtPlotIntervalCurve& curve, const SceneSpec& s)
{
    curve.setOrientation(s.orientation);
    curve.setSamples(s.samples);
    curve.setPaintAttribute(QwtPlotIntervalCurve::ClipPolygons, s.clipPolygons);
    curve.setPen(QPen(QColor(20, 60, 180), s.penWidthMode == 1 ? 8.0 : 1.5, Qt::SolidLine, Qt::FlatCap, Qt::BevelJoin));
    if (s.noPen)
        curve.setPen(QPen(Qt::NoPen));
    switch (s.brushMode) {
    case 0:
        curve.setBrush(QBrush(QColor(80, 140, 220, 128)));
        break;
    case 1: {
        QLinearGradient g(0, 0, 1, 1);
        g.setCoordinateMode(QGradient::ObjectMode);
        g.setColorAt(0.0, QColor(255, 0, 0, 160));
        g.setColorAt(1.0, QColor(0, 0, 255, 160));
        curve.setBrush(QBrush(g));
        break;
    }
    case 2: {
        QPixmap pm(8, 8);
        pm.fill(QColor(255, 220, 0));
        QPainter p(&pm);
        p.setPen(Qt::black);
        p.drawLine(0, 0, 7, 7);
        p.end();
        curve.setBrush(QBrush(pm));
        break;
    }
    case 3:
        curve.setBrush(Qt::NoBrush);
        break;
    }
}

inline QImage renderScene(const SceneSpec& spec)
{
    QImage image(IMG_W, IMG_H, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    QPainter painter(&image);
    if (spec.antialiased)
        painter.setRenderHint(QPainter::Antialiasing, true);
    if (spec.painterClip)
        painter.setClipRect(CANVAS);

    QwtPlotIntervalCurve curve;
    populateCurve(curve, spec);
    const QwtScaleMap xMap =
        makeXMap(spec.orientation == Qt::Vertical ? spec.valueReversed : spec.intervalReversed);
    const QwtScaleMap yMap =
        makeYMap(spec.orientation == Qt::Vertical ? spec.intervalReversed : spec.valueReversed);

    curve.drawSeries(&painter, xMap, yMap, CANVAS, spec.from, spec.to);
    painter.end();
    return image;
}

inline QByteArray pixelHash(const QImage& image)
{
    QImage conv = image.convertToFormat(QImage::Format_ARGB32);
    QCryptographicHash hash(QCryptographicHash::Sha256);
    for (int y = 0; y < conv.height(); y++) {
        const QByteArray row(reinterpret_cast< const char* >(conv.constScanLine(y)), conv.bytesPerLine());
        hash.addData(row);
    }
    return hash.result().toHex();
}

inline QImage renderFullPlotExploration(bool reversedValue, bool horizontal)
{
    QwtPlot plot;
    plot.resize(480, 360);
    plot.setAxisScale(QwtAxis::XBottom, 0.0, 10.0);
    plot.setAxisScale(QwtAxis::YLeft, 0.0, 10.0);
    if (reversedValue) {
        if (horizontal)
            plot.setAxisScale(QwtAxis::XBottom, 10.0, 0.0);
        else
            plot.setAxisScale(QwtAxis::YLeft, 10.0, 0.0);
    }
    auto* curve = new QwtPlotIntervalCurve("Tube");
    curve->setOrientation(horizontal ? Qt::Horizontal : Qt::Vertical);
    curve->setSamples(makeSamples(120, 0.2, 9.8));
    curve->attach(&plot);
    plot.replot();

    QImage image(520, 400, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    QwtPlotRenderer renderer;
    renderer.setDiscardFlag(QwtPlotRenderer::DiscardBackground, false);
    renderer.renderTo(&plot, image);
    return image;
}

inline QImage renderFullPlotIcon()
{
    QwtPlot plot;
    plot.resize(480, 360);
    plot.setAxisScale(QwtAxis::XBottom, 0.0, 10.0);
    plot.setAxisScale(QwtAxis::YLeft, 0.0, 10.0);
    auto* curve = new QwtPlotIntervalCurve("Tube");
    curve->setSamples(makeSamples(320, 0.2, 9.8));
    curve->attach(&plot);
    plot.replot();
    QImage image(520, 400, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    QwtPlotRenderer renderer;
    renderer.setDiscardFlag(QwtPlotRenderer::DiscardBackground, false);
    renderer.renderTo(&plot, image);
    return image;
}

inline QList< SceneSpec > buildScenes()
{
    QList< SceneSpec > scenes;

    {
        SceneSpec s = baseScene("vertical_ascending");
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("vertical_descending");
        s.samples = makeSamples(160, 0.2, 9.8, true);
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("horizontal_ascending");
        s.orientation = Qt::Horizontal;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("horizontal_descending");
        s.orientation = Qt::Horizontal;
        s.samples = makeSamples(160, 0.2, 9.8, true);
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("vertical_value_axis_reversed");
        s.valueReversed = true;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("vertical_interval_axis_reversed");
        s.intervalReversed = true;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("horizontal_axes_reversed");
        s.orientation = Qt::Horizontal;
        s.valueReversed = true;
        s.intervalReversed = true;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("dense_same_pixel");
        s.samples.clear();
        for (int i = 0; i < 2000; i++) {
            const double x = 5.0 + 0.25 * double(i) / 1999.0;
            const double y = 5.0 + 1.5 * std::sin(i * 0.13);
            const double half = 0.6 + 0.4 * std::sin(i * 0.31);
            s.samples.append(QwtIntervalSample(x, y - half, y + half));
        }
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("nan_bridging");
        s.samples[ 20 ].value = qQNaN();
        s.samples[ 21 ].interval = QwtInterval(qQNaN(), 3.0);
        s.samples[ 60 ].interval = QwtInterval(2.0, qInf());
        s.samples[ 61 ].value = qInf();
        s.samples[ 100 ].value = qQNaN();
        s.samples[ 101 ].interval = QwtInterval(qQNaN(), qQNaN());
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("empty");
        s.samples.clear();
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("single_sample");
        s.samples = QVector< QwtIntervalSample >() << QwtIntervalSample(5.0, 3.0, 7.0);
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("gradient_brush");
        s.brushMode = 1;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("texture_brush");
        s.brushMode = 2;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("thick_pen_translucent");
        s.penWidthMode = 1;
        s.brushMode = 0;
        s.samples = makeSamples(160, 0.2, 9.8);
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("clip_polygons_off_offscreen");
        s.clipPolygons = false;
        s.samples = makeSamples(80, -6.0, 18.0);
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("offscreen_partial");
        s.samples = makeSamples(60, -4.0, 16.0);
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("antialiased");
        s.antialiased = true;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("no_pen");
        s.noPen = true;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("no_brush");
        s.brushMode = 3;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("no_pen_no_brush");
        s.noPen = true;
        s.brushMode = 3;
        scenes.append(s);
    }
    {
        SceneSpec s = baseScene("subset_from_to");
        s.samples = makeSamples(200, 0.2, 9.8);
        s.from = 40;
        s.to = 140;
        scenes.append(s);
    }

    return scenes;
}

inline void writePngAndReport(const QString& dir, const QString& name, const QImage& image)
{
    const QString pngPath = QDir(dir).filePath(name + ".png");
    const QByteArray raw = pixelHash(image);
    image.save(pngPath, "PNG");
    QFile f(pngPath);
    QByteArray pngHash;
    if (f.open(QIODevice::ReadOnly))
        pngHash = QCryptographicHash::hash(f.readAll(), QCryptographicHash::Sha256).toHex();

    qInfo().noquote() << QString("%1  pixels=%2  png=%3")
                             .arg(name, QString::fromLatin1(raw), QString::fromLatin1(pngHash));
}

inline int dumpDefaultRenders(const QString& dir)
{
    QDir().mkpath(dir);
    const QList< SceneSpec > scenes = buildScenes();
    for (const SceneSpec& spec : scenes)
        writePngAndReport(dir, spec.name, renderScene(spec));

    writePngAndReport(dir, "full_plot_color_cycle", renderFullPlotIcon());
    return 0;
}
} // namespace baseline_scenes

#endif
