cmake_minimum_required(VERSION 3.10)

# The example browser is the single entry point for all migrated examples.
# Every directory that contains a qwt_example_page.cpp is discovered here.
# The page definition itself is the source of the id, category, title, source
# path and feature requirements; this file only reads the feature expression
# to decide whether a page directory can be compiled in this configuration.

find_package(QT NAMES Qt6 Qt5 COMPONENTS Core REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} ${QWT_MIN_QT_VERSION} COMPONENTS
    Core Gui Widgets PrintSupport REQUIRED)

set(QWT_GALLERY_PAGE_LINK_LIBRARIES
    qwt::plot
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::PrintSupport
)
if(QWT_CONFIG_QWTPLOT_3D)
    list(APPEND QWT_GALLERY_PAGE_LINK_LIBRARIES qwt::plot3d)
endif()

function(qwt_gallery_configure_target target)
    set_target_properties(${target} PROPERTIES
        AUTOMOC ON
        AUTOUIC ON
        AUTORCC ON
        CXX_EXTENSIONS OFF
    )

    target_link_libraries(${target} PRIVATE ${QWT_GALLERY_PAGE_LINK_LIBRARIES})

    if(QWT_CONFIG_QWTPLOT)
        target_compile_definitions(${target} PRIVATE QWT_EXAMPLE_FEATURE_PLOT=1)
    endif()
    if(QWT_CONFIG_QWTPOLAR)
        target_compile_definitions(${target} PRIVATE QWT_EXAMPLE_FEATURE_POLAR=1)
    endif()
    if(QWT_CONFIG_QWTWIDGETS)
        target_compile_definitions(${target} PRIVATE QWT_EXAMPLE_FEATURE_WIDGETS=1)
    endif()
    if(QWT_CONFIG_QWTOPENGL)
        target_compile_definitions(${target} PRIVATE QWT_EXAMPLE_FEATURE_OPENGL=1)
    else()
        target_compile_definitions(${target} PRIVATE QWT_NO_OPENGL=1)
    endif()
    if(QWT_CONFIG_QWTPLOT_3D)
        target_compile_definitions(${target} PRIVATE QWT_EXAMPLE_FEATURE_PLOT3D=1)
    endif()
    if(QWT_CONFIG_QWTSVG)
        target_compile_definitions(${target} PRIVATE QWT_EXAMPLE_FEATURE_SVG=1)
    endif()
endfunction()

file(GLOB QWT_GALLERY_PAGE_MARKERS
    "${CMAKE_CURRENT_LIST_DIR}/2D/*/qwt_example_page.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/3D/*/qwt_example_page.cpp"
)
list(SORT QWT_GALLERY_PAGE_MARKERS)

set(QWT_GALLERY_OBJECTS "")

foreach(marker IN LISTS QWT_GALLERY_PAGE_MARKERS)
    get_filename_component(page_dir "${marker}" DIRECTORY)
    get_filename_component(page_name "${page_dir}" NAME)
    get_filename_component(page_parent "${page_dir}" DIRECTORY)
    get_filename_component(level_dir "${page_parent}" NAME)
    file(RELATIVE_PATH marker_rel "${CMAKE_CURRENT_LIST_DIR}" "${marker}")

    file(READ "${marker}" marker_content)
    string(REGEX REPLACE "[\r\n]+" " " marker_content "${marker_content}")
    string(REGEX MATCH "QWT_EXAMPLE_PAGE[ \t]*\\(([^)]*)\\)" page_macro "${marker_content}")
    if(NOT page_macro)
        message(FATAL_ERROR
            "Qwt gallery: ${marker_rel} has no parseable QWT_EXAMPLE_PAGE registration")
    endif()

    string(REPLACE "," ";" page_macro_parts "${CMAKE_MATCH_1}")
    list(LENGTH page_macro_parts macro_argument_count)
    if(macro_argument_count LESS 9)
        message(FATAL_ERROR
            "Qwt gallery: ${marker_rel} has an incomplete QWT_EXAMPLE_PAGE registration")
    endif()
    list(GET page_macro_parts 4 feature_expression)

    set(page_features_ok TRUE)
    set(missing_features "")
    set(unknown_features "")
    string(REGEX MATCHALL "QwtExampleFeature::[A-Za-z0-9_]+" feature_tokens "${feature_expression}")
    foreach(feature IN LISTS feature_tokens)
        set(feature_ok TRUE)
        if(feature STREQUAL "QwtExampleFeature::Plot")
            if(NOT QWT_CONFIG_QWTPLOT)
                set(feature_ok FALSE)
            endif()
        elseif(feature STREQUAL "QwtExampleFeature::Polar")
            if(NOT QWT_CONFIG_QWTPOLAR)
                set(feature_ok FALSE)
            endif()
        elseif(feature STREQUAL "QwtExampleFeature::Widgets")
            if(NOT QWT_CONFIG_QWTWIDGETS)
                set(feature_ok FALSE)
            endif()
        elseif(feature STREQUAL "QwtExampleFeature::OpenGL")
            if(NOT QWT_CONFIG_QWTOPENGL)
                set(feature_ok FALSE)
            endif()
        elseif(feature STREQUAL "QwtExampleFeature::Plot3D")
            if(NOT QWT_CONFIG_QWTPLOT_3D)
                set(feature_ok FALSE)
            endif()
        elseif(feature STREQUAL "QwtExampleFeature::Svg")
            if(NOT QWT_CONFIG_QWTSVG)
                set(feature_ok FALSE)
            endif()
        else()
            set(unknown_features "${unknown_features} ${feature}")
        endif()

        if(NOT feature_ok)
            string(REGEX REPLACE "^QwtExampleFeature::" "" feature_name "${feature}")
            set(missing_features "${missing_features} ${feature_name}")
            set(page_features_ok FALSE)
        endif()
    endforeach()

    if(unknown_features)
        message(FATAL_ERROR
            "Qwt gallery: ${marker_rel} uses unknown feature(s):${unknown_features}")
    endif()

    if(NOT page_features_ok)
        message(STATUS
            "Qwt gallery: skipping ${level_dir}/${page_name} (disabled:${missing_features})")
        continue()
    endif()

    file(GLOB page_sources
        "${page_dir}/*.cpp"
        "${page_dir}/*.h"
        "${page_dir}/*.ui"
    )
    file(GLOB_RECURSE page_resources "${page_dir}/*.qrc")

    string(TOLOWER "${level_dir}_${page_name}" page_target_suffix)
    set(page_target "qwt_example_${page_target_suffix}")

    add_library(${page_target} OBJECT ${page_sources} ${page_resources})
    qwt_gallery_configure_target(${page_target})
    list(APPEND QWT_GALLERY_OBJECTS $<TARGET_OBJECTS:${page_target}>)
endforeach()

add_executable(qwt_examples
    main.cpp
    GalleryWindow.cpp
    GalleryWindow.h
    common/qwt_example_page.cpp
    common/qwt_example_page.h
    common/qwt_example_window.cpp
    common/qwt_example_window.h
    common/icons/icons.qrc
    ${QWT_GALLERY_OBJECTS}
)

qwt_gallery_configure_target(qwt_examples)

set_target_properties(qwt_examples PROPERTIES
    WIN32_EXECUTABLE TRUE
    DEBUG_POSTFIX ${CMAKE_DEBUG_POSTFIX}
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

install(TARGETS qwt_examples
    RUNTIME DESTINATION bin
)

# Standalone diagnostic harnesses use their own entry points and command line
# contracts. They live with the other 2D example sources but are not pages of
# the gallery application.
add_subdirectory(2D/refreshtest)
add_subdirectory(2D/nanperf)
