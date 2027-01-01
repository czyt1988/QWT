# QWT Tests CMake Configuration

cmake_minimum_required(VERSION 3.10)
project(QwtTests LANGUAGES CXX)

# Require Qt Test module
find_package(QT NAMES Qt6 Qt5 COMPONENTS Core REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} 5.8 COMPONENTS Core Gui Widgets Test REQUIRED)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Add test subdirectories
add_subdirectory(axis_corner_test)
add_subdirectory(polyline_splitting_test)
add_subdirectory(box_statistics_test)
add_subdirectory(series_data_test)
add_subdirectory(downsampling_test)
add_subdirectory(simd_test)
add_subdirectory(grid_raster_data_test)
add_subdirectory(picker_click_test)
add_subdirectory(picker_group_click_test)
add_subdirectory(picker_text_columns_test)
add_subdirectory(plot_panner_test)
add_subdirectory(polar_plot_layout_test)
add_subdirectory(clipper_test)
add_subdirectory(scale_draw_test)
add_subdirectory(color_cycle_test)
add_subdirectory(interval_curve_tube_test)
add_subdirectory(flat_style_test)
add_subdirectory(gl_canvas_dpr_test)
add_subdirectory(opengl_canvas_samples_test)
add_subdirectory(wheel_scrollarea_test)
add_subdirectory(nan_curve_test)
add_subdirectory(curve_query_test)
add_subdirectory(deep_zoom_round_test)
add_subdirectory(figure_grid_test)
add_subdirectory(figure_grid_layout_test)
add_subdirectory(figure_grid_splitter_test)
add_subdirectory(figure_axis_align_test)
add_subdirectory(plot_title_visibility_test)
add_subdirectory(hidden_plot_layout_test)

if(TARGET qwt_examples)
    add_test(NAME qwt_examples_validate_pages
        COMMAND $<TARGET_FILE:qwt_examples> --validate-pages
                --source-root "${CMAKE_SOURCE_DIR}"
    )
endif()

# The 3D tests require the OpenGLWidgets CMake component, that
# exists as a separate package since Qt 6 only
if(QT_VERSION_MAJOR EQUAL 6)
    add_subdirectory(waterfall_test)
    add_subdirectory(plot3d_io_test)
    add_subdirectory(plot3d_vector_export_test)
    add_subdirectory(plot3d_lighting_test)
    add_subdirectory(plot3d_rotation_test)
endif()
