/*@remap "QWTAmalgamPlot3DHeaders.h" "QwtPlot3D.h" */
/*@remap "QWTAmalgamCoreHeaders.h" "QwtCore.h" */
#include "QWTAmalgamPlot3DHeaderGlue.h"

#ifdef _MSC_VER
#pragma push_macro ("_CRT_SECURE_NO_WARNINGS")
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#pragma warning (push)
#pragma warning (disable: 4996) // deprecated POSIX names
#endif

#include "../../src/plot3d/3rdparty/gl2ps/gl2ps.h"
#include "../../src/plot3d/3rdparty/gl2ps/gl2ps.c"
#include "../../src/plot3d/qwt3d_axis.cpp"
#include "../../src/plot3d/qwt3d_color.cpp"
#include "../../src/plot3d/qwt3d_coordsys.cpp"
#include "../../src/plot3d/qwt3d_drawable.cpp"
#include "../../src/plot3d/qwt3d_mousekeyboard.cpp"
#include "../../src/plot3d/qwt3d_movements.cpp"
#include "../../src/plot3d/qwt3d_lighting.cpp"
#include "../../src/plot3d/qwt3d_colorlegend.cpp"
#include "../../src/plot3d/qwt3d_plot.cpp"
#include "../../src/plot3d/qwt3d_textbatch.cpp"
#include "../../src/plot3d/qwt3d_label.cpp"
#include "../../src/plot3d/qwt3d_types.cpp"
#include "../../src/plot3d/qwt3d_enrichment_std.cpp"
#include "../../src/plot3d/qwt3d_autoscaler.cpp"
#include "../../src/plot3d/qwt3d_io_reader.cpp"
#include "../../src/plot3d/qwt3d_io.cpp"
#include "../../src/plot3d/qwt3d_scale.cpp"
#include "../../src/plot3d/qwt3d_gridmapping.cpp"
#include "../../src/plot3d/qwt3d_parametricsurface.cpp"
#include "../../src/plot3d/qwt3d_function.cpp"
#include "../../src/plot3d/qwt3d_plotitem.cpp"
#include "../../src/plot3d/qwt3d_render_context.cpp"
#include "../../src/plot3d/qwt3d_surface.cpp"
#include "../../src/plot3d/qwt3d_bar.cpp"
#include "../../src/plot3d/qwt3d_line3d.cpp"
#include "../../src/plot3d/qwt3d_waterfall.cpp"
#include "../../src/plot3d/qwt3d_serialize.cpp"
#include "../../src/plot3d/qwt3d_io_gl2ps.cpp"
#include "../../src/plot3d/qwt3d_colormap_color.cpp"
#include "../../src/plot3d/qwt3d_theme.cpp"

#ifdef _MSC_VER
#pragma warning (pop)
#pragma pop_macro ("_CRT_SECURE_NO_WARNINGS")
#endif
