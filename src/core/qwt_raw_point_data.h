#ifndef QWT_RAW_POINT_DATA_H
#define QWT_RAW_POINT_DATA_H

#include "qwt_point_data.h"

#include <climits>
#include <cstddef>
#include <typeinfo>

/*
  Internal, non-owning view onto the contiguous storage of the concrete
  QwtSeriesData<QPointF> point containers.

  The view is valid only while the source series is alive and is not
  modified. It is deliberately not part of the installed public interface.
 */
struct QwtRawPointView
{
    enum Format
    {
        None,
        Aos,
        SoaDouble,
        SoaFloat,
        YOnlyDouble,
        YOnlyFloat
    };

    QwtRawPointView()
        : format(None)
        , points(nullptr)
        , xDouble(nullptr)
        , yDouble(nullptr)
        , xFloat(nullptr)
        , yFloat(nullptr)
        , size(0)
    {
    }

    bool isValid() const
    {
        return format != None;
    }

    bool hasX() const
    {
        return format == Aos || format == SoaDouble || format == SoaFloat;
    }

    bool isFloat() const
    {
        return format == SoaFloat || format == YOnlyFloat;
    }

    Format format;
    const QPointF* points;
    const double* xDouble;
    const double* yDouble;
    const float* xFloat;
    const float* yFloat;
    int size;

    // QwtArraySeriesData::samples() returns an implicitly shared copy. Keeping
    // it here retains the reference while the view is in use without copying
    // the point buffer.
    QVector< QPointF > retainedPoints;
};

inline bool qwtRawPointViewSizeIsValid(size_t size)
{
    return size <= static_cast< size_t >(INT_MAX);
}

// Convenience accessors for cold paths and scalar tails. Hot loops should
// switch on format once and stay inside a typed loop.
inline double qwtRawPointXAt(const QwtRawPointView& view, int index)
{
    switch (view.format) {
    case QwtRawPointView::Aos:
        return view.points[ index ].x();
    case QwtRawPointView::SoaDouble:
        return view.xDouble[ index ];
    case QwtRawPointView::SoaFloat:
        return static_cast< double >(view.xFloat[ index ]);
    default:
        return static_cast< double >(index);
    }
}

inline double qwtRawPointYAt(const QwtRawPointView& view, int index)
{
    switch (view.format) {
    case QwtRawPointView::Aos:
        return view.points[ index ].y();
    case QwtRawPointView::SoaDouble:
    case QwtRawPointView::YOnlyDouble:
        return view.yDouble[ index ];
    case QwtRawPointView::SoaFloat:
    case QwtRawPointView::YOnlyFloat:
        return static_cast< double >(view.yFloat[ index ]);
    default:
        return 0.0;
    }
}

/*!
  @brief Build a raw view for the concrete point data containers.
  @details Only exact dynamic types are accepted. A QwtPointSeriesData
  subclass that overrides sample()/size() must not be treated as an AoS
  array; the same applies to custom subclasses of the SoA containers.
 */
inline QwtRawPointView qwtRawPointView(const QwtSeriesData< QPointF >* series)
{
    QwtRawPointView view;
    if (series == nullptr)
        return view;

    const size_t sampleCount = series->size();
    if (!qwtRawPointViewSizeIsValid(sampleCount))
        return view;

    const std::type_info& type = typeid(*series);
    const int count = static_cast< int >(sampleCount);

    if (type == typeid(QwtPointArrayData< double >)) {
        const QwtPointArrayData< double >* data =
            static_cast< const QwtPointArrayData< double >* >(series);
        view.format  = QwtRawPointView::SoaDouble;
        view.xDouble = data->xData().constData();
        view.yDouble = data->yData().constData();
        view.size    = count;
    } else if (type == typeid(QwtPointArrayData< float >)) {
        const QwtPointArrayData< float >* data =
            static_cast< const QwtPointArrayData< float >* >(series);
        view.format = QwtRawPointView::SoaFloat;
        view.xFloat = data->xData().constData();
        view.yFloat = data->yData().constData();
        view.size   = count;
    } else if (type == typeid(QwtCPointerData< double >)) {
        const QwtCPointerData< double >* data =
            static_cast< const QwtCPointerData< double >* >(series);
        view.format  = QwtRawPointView::SoaDouble;
        view.xDouble = data->xData();
        view.yDouble = data->yData();
        view.size    = count;
    } else if (type == typeid(QwtCPointerData< float >)) {
        const QwtCPointerData< float >* data =
            static_cast< const QwtCPointerData< float >* >(series);
        view.format = QwtRawPointView::SoaFloat;
        view.xFloat = data->xData();
        view.yFloat = data->yData();
        view.size   = count;
    } else if (type == typeid(QwtValuePointData< double >)) {
        const QwtValuePointData< double >* data =
            static_cast< const QwtValuePointData< double >* >(series);
        view.format  = QwtRawPointView::YOnlyDouble;
        view.yDouble = data->yData().constData();
        view.size    = count;
    } else if (type == typeid(QwtValuePointData< float >)) {
        const QwtValuePointData< float >* data =
            static_cast< const QwtValuePointData< float >* >(series);
        view.format = QwtRawPointView::YOnlyFloat;
        view.yFloat = data->yData().constData();
        view.size   = count;
    } else if (type == typeid(QwtCPointerValueData< double >)) {
        const QwtCPointerValueData< double >* data =
            static_cast< const QwtCPointerValueData< double >* >(series);
        view.format  = QwtRawPointView::YOnlyDouble;
        view.yDouble = data->yData();
        view.size    = count;
    } else if (type == typeid(QwtCPointerValueData< float >)) {
        const QwtCPointerValueData< float >* data =
            static_cast< const QwtCPointerValueData< float >* >(series);
        view.format = QwtRawPointView::YOnlyFloat;
        view.yFloat = data->yData();
        view.size   = count;
    } else if (type == typeid(QwtPointSeriesData)) {
        const QwtArraySeriesData< QPointF >* data =
            static_cast< const QwtArraySeriesData< QPointF >* >(series);
        view.retainedPoints = data->samples();
        view.format         = QwtRawPointView::Aos;
        view.points         = view.retainedPoints.constData();
        view.size           = count;
    }

    return view;
}

#endif  // QWT_RAW_POINT_DATA_H
