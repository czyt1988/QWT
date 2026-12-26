/*@remap "QWTAmalgamCoreHeaders.h" "QwtCore.h" */
#include "QWTAmalgamCoreHeaderGlue.h"

#ifdef _MSC_VER
#pragma push_macro ("_CRT_SECURE_NO_WARNINGS")
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#pragma warning (push)
#pragma warning (disable: 4996) // deprecated POSIX names
#endif

#include "../../src/core/qwt_math.cpp"
#include "../../src/core/qwt_simd_argminmax.cpp"
#include "../../src/core/qwt_simd_argminmax_sse42.cpp"
#include "../../src/core/qwt_simd_argminmax_avx2.cpp"
#include "../../src/core/qwt_simd_bounds.cpp"
#include "../../src/core/qwt_simd_bounds_sse42.cpp"
#include "../../src/core/qwt_simd_bounds_avx2.cpp"
#include "../../src/core/qwt_box_statistics.cpp"
#include "../../src/core/qwt_interval.cpp"
#include "../../src/core/qwt_colormap.cpp"
#include "../../src/core/qwt_color_cycle.cpp"
#include "../../src/core/qwt_colormap_preset.cpp"
#include "../../src/core/qwt_transform.cpp"
#include "../../src/core/qwt_scale_map.cpp"
#include "../../src/core/qwt_point_3d.cpp"
#include "../../src/core/qwt_raster_data.cpp"
#include "../../src/core/qwt_grid_raster_data.cpp"
#include "../../src/core/qwt_matrix_raster_data.cpp"
#include "../../src/core/qwt_date.cpp"
#include "../../src/core/qwt_bezier.cpp"
#include "../../src/core/qwt_point_polar.cpp"
#include "../../src/core/qwt_clipper.cpp"
#include "../../src/core/qwt_scale_div.cpp"
#include "../../src/core/qwt_scale_engine.cpp"
#include "../../src/core/qwt_system_clock.cpp"
#include "../../src/core/qwt_point_data.cpp"
#include "../../src/core/qwt_series_data.cpp"

#ifdef _MSC_VER
#pragma warning (pop)
#pragma pop_macro ("_CRT_SECURE_NO_WARNINGS")
#endif
