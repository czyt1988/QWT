/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *
 * Recording paint device used by the TubeAsLines tests and benchmarks.
 * It records drawing calls instead of rasterizing them, which makes it
 * possible to assert that the line based renderer is (or is not) used and to
 * verify the documented upper bound on the number of emitted lines.
 *****************************************************************************/

#ifndef QWT_RECORDING_PAINTDEVICE_H
#define QWT_RECORDING_PAINTDEVICE_H

#include <QBrush>
#include <QLineF>
#include <QPaintDevice>
#include <QPaintEngine>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPolygonF>
#include <QVector>

struct RecordedLine
{
    QLineF line;
    QPen pen;
    QColor brushColor;
    bool antialiasing = false;
};

struct RecordedPolygon
{
    QPolygonF points;
    QPaintEngine::PolygonDrawMode mode = QPaintEngine::OddEvenMode;
    QPen pen;
    QBrush brush;
    bool antialiasing = false;
};

struct RecordedPath
{
    QPainterPath path;
    QPen pen;
    QBrush brush;
};

class RecordingEngine : public QPaintEngine
{
public:
    explicit RecordingEngine(QPaintEngine::Type type)
        : QPaintEngine(QPaintEngine::AllFeatures)
        , m_type(type)
    {
    }

    bool begin(QPaintDevice*) override
    {
        return true;
    }

    bool end() override
    {
        return true;
    }

    void updateState(const QPaintEngineState& state) override
    {
        m_pen = state.pen();
        m_brush = state.brush();
        m_antialiasing = state.renderHints().testFlag(QPainter::Antialiasing);
    }

    Type type() const override
    {
        return m_type;
    }

    void drawPixmap(const QRectF&, const QPixmap&, const QRectF&) override
    {
    }

    void drawPolygon(const QPointF* points, int count, PolygonDrawMode mode) override
    {
        polygonCalls++;
        polygonPoints += count;
        if (storeGeometry && storePolygons) {
            RecordedPolygon record;
            record.points.resize(count);
            for (int i = 0; i < count; i++)
                record.points[ i ] = points[ i ];
            record.mode = mode;
            record.pen = m_pen;
            record.brush = m_brush;
            record.antialiasing = m_antialiasing;
            polygons.append(record);
        }
    }

    void drawLines(const QLineF* lines, int count) override
    {
        lineCalls++;
        lineCount += count;
        if (storeGeometry) {
            for (int i = 0; i < count; i++)
                storeLine(lines[ i ]);
        }
    }

    void drawLines(const QLine* lines, int count) override
    {
        lineCalls++;
        lineCount += count;
        if (storeGeometry) {
            for (int i = 0; i < count; i++)
                storeLine(QLineF(lines[ i ]));
        }
    }

    void drawPath(const QPainterPath& path) override
    {
        pathCalls++;
        if (storeGeometry) {
            RecordedPath record;
            record.path = path;
            record.pen = m_pen;
            record.brush = m_brush;
            paths.append(record);
        }
    }

    void reset()
    {
        lineCalls = 0;
        lineCount = 0;
        polygonCalls = 0;
        polygonPoints = 0;
        pathCalls = 0;
        lines.clear();
        polygons.clear();
        paths.clear();
    }

    QPaintEngine::Type m_type;
    QPen m_pen;
    QBrush m_brush;
    bool m_antialiasing = false;

    int lineCalls = 0;
    int lineCount = 0;
    int polygonCalls = 0;
    int polygonPoints = 0;
    int pathCalls = 0;

    bool storeGeometry = false;
    bool storePolygons = true;
    QVector< RecordedLine > lines;
    QVector< RecordedPolygon > polygons;
    QVector< RecordedPath > paths;

private:
    void storeLine(const QLineF& line)
    {
        RecordedLine record;
        record.line = line;
        record.pen = m_pen;
        record.brushColor = m_brush.color();
        record.antialiasing = m_antialiasing;
        lines.append(record);
    }
};

class RecordingDevice : public QPaintDevice
{
public:
    RecordingDevice(int width,
                    int height,
                    qreal devicePixelRatio = 1.0,
                    QPaintEngine::Type type = QPaintEngine::Raster)
        : m_width(width)
        , m_height(height)
        , m_devicePixelRatio(devicePixelRatio)
        , m_engine(type)
    {
    }

    QPaintEngine* paintEngine() const override
    {
        return const_cast< RecordingEngine* >(&m_engine);
    }

    int metric(PaintDeviceMetric metric) const override
    {
        switch (metric) {
        case PdmWidth:
            return m_width;
        case PdmHeight:
            return m_height;
        case PdmDepth:
            return 32;
        case PdmDevicePixelRatio:
            return qRound(m_devicePixelRatio);
        case PdmDevicePixelRatioScaled:
            return static_cast< int >(m_devicePixelRatio * devicePixelRatioFScale());
        case PdmDpiX:
        case PdmDpiY:
        case PdmPhysicalDpiX:
        case PdmPhysicalDpiY:
            return 96;
        default:
            return QPaintDevice::metric(metric);
        }
    }

    RecordingEngine* engine()
    {
        return &m_engine;
    }

    const RecordingEngine* engine() const
    {
        return &m_engine;
    }

private:
    int m_width;
    int m_height;
    qreal m_devicePixelRatio;
    mutable RecordingEngine m_engine;
};

#endif
