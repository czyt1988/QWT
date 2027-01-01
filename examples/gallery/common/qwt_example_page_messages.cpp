/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include <QCoreApplication>

// Translation anchors for the page metadata registered by QWT_EXAMPLE_PAGE.
// GalleryWindow translates titles and categories at display time with the
// context "QwtExamplePages"; these entries make lupdate extract the literals
// from one place without changing the parser friendly QWT_EXAMPLE_PAGE macro.
// Add new page titles and categories to this list.
const char* const kQwtGalleryPageMessages[] = {
    QT_TRANSLATE_NOOP( "QwtExamplePages", "3D Plotting" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Axes & Scales" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Charts" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Data & Analysis" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Editing & Interaction" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Instruments & Controls" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Plot Containers" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Polar" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Realtime & Animation" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Shapes & Symbols" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "3D Bar Chart" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "3D Line Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "3D Surface Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Animated Curves" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Bar Chart" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Bode Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Box Chart" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Color Maps" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Controls" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "CPU Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Curve Smoothing" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Curve Styles" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Curve Tracker" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Dials" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Distribution Watch" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Downsampling Demo" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Figure Grid" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Figure Layout" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Friedberg 2007" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Item Editor" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Legends" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Live 3D Waterfall" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Oscilloscope" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Outside Axis Titles" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Parasite Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Plot Matrix" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Plot Rescaler" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Polar Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Polar Spectrogram" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "PyPlot API" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Radio" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Raster View" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Realtime Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Scale Engine" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Scatter Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Shapes" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Simple Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Sinus Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Spectrogram" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Spline Editor" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Stock Chart" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Surface in Figure" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Symbols" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "System Info" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Ticks Inside" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Time Scale" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "TV Plot" ),
    QT_TRANSLATE_NOOP( "QwtExamplePages", "Vector Field" ),
};

// Messages that are looked up at runtime through QObject::tr( variable ).
// The translation context of QObject::tr is "QObject".
const char* const kQwtGallerySharedMessages[] = {
    QT_TRANSLATE_NOOP( "QObject", "None ( raw samples )" ),
    QT_TRANSLATE_NOOP( "QObject", "FilterPoints" ),
    QT_TRANSLATE_NOOP( "QObject", "FilterPointsAggressive" ),
    QT_TRANSLATE_NOOP( "QObject", "FilterPointsPixel" ),
    QT_TRANSLATE_NOOP( "QObject", "FilterPointsLTTB" ),
    QT_TRANSLATE_NOOP( "QObject", "FilterPointsMinMaxLTTB" ),
    QT_TRANSLATE_NOOP( "QObject", "no reduction" ),
    QT_TRANSLATE_NOOP( "QObject", "FilterPointsLTTB (default)" ),
    QT_TRANSLATE_NOOP( "QObject", "FilterPointsAdaptive" ),
    QT_TRANSLATE_NOOP( "QObject", "vertical 1px per column (reporter's idea)" ),
    QT_TRANSLATE_NOOP( "QObject", "window 858..872" ),
    QT_TRANSLATE_NOOP( "QObject", "window 850..900" ),
    QT_TRANSLATE_NOOP( "QObject", "full range 201..1000" ),
    QT_TRANSLATE_NOOP( "QObject", "Ripple" ),
    QT_TRANSLATE_NOOP( "QObject", "Gaussian" ),
    QT_TRANSLATE_NOOP( "QObject", "Saddle" ),
    QT_TRANSLATE_NOOP( "QObject", "Sombrero" ),
    QT_TRANSLATE_NOOP( "QObject", "Torus" ),
    QT_TRANSLATE_NOOP( "QObject", "Hump 30000" ),
    QT_TRANSLATE_NOOP( "QObject", "Peak 15000" ),
    QT_TRANSLATE_NOOP( "QObject", "Dip 45000" ),
    QT_TRANSLATE_NOOP( "QObject", "Peak 85000" ),
};
