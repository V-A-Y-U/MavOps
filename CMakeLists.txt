cmake_minimum_required(VERSION 3.16)
project(mavops VERSION 1.0)

if(EXISTS "$ENV{HOME}/.local/lib/cmake/Qt6Positioning")
    set(Qt6Positioning_DIR "$ENV{HOME}/.local/lib/cmake/Qt6Positioning")
    set(Qt6Sensors_DIR "$ENV{HOME}/.local/lib/cmake/Qt6Sensors")
    set(Qt6WebSockets_DIR "$ENV{HOME}/.local/lib/cmake/Qt6WebSockets")
    list(PREPEND CMAKE_PREFIX_PATH "$ENV{HOME}/.local")
endif()

find_package(Qt6 6.8 REQUIRED COMPONENTS Gui Qml Quick Multimedia Positioning Sensors WebSockets)
qt_standard_project_setup(REQUIRES 6.8)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT ARCGIS_SDK_DIR)
    if(EXISTS "$ENV{HOME}/Downloads/ArcGIS/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0")
        set(ARCGIS_SDK_DIR "$ENV{HOME}/Downloads/ArcGIS/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0" CACHE PATH "Path to ArcGIS SDK")
    elseif(WIN32 AND EXISTS "D:/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0")
        set(ARCGIS_SDK_DIR "D:/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0" CACHE PATH "Path to ArcGIS SDK")
    else()
        message(FATAL_ERROR "ARCGIS_SDK_DIR is not set. Add it to cacheVariables in your CMakeUserPresets.json, pointing at the SDK's qt300.1.0 folder.")
    endif()
endif()

set(ArcGISRuntime_INSTALL_DIR "${ARCGIS_SDK_DIR}")
list(APPEND CMAKE_MODULE_PATH "${ARCGIS_SDK_DIR}/sdk/ideintegration/ArcGISRuntimeQmlCppTemplate300_1_0/cmake")
find_package(ArcGISRuntime 300.1 REQUIRED COMPONENTS Cpp)

if(WIN32)
    set(ESRI_WIN "${ARCGIS_SDK_DIR}/sdk/windows/x64")
    set_target_properties(ArcGISRuntime::Cpp PROPERTIES
        IMPORTED_LOCATION_DEBUG "${ESRI_WIN}/lib/EsriRuntimeQtd.lib"
        IMPORTED_IMPLIB_DEBUG   "${ESRI_WIN}/lib/EsriRuntimeQtd.lib")
    set_target_properties(ArcGISRuntime::Core PROPERTIES
        IMPORTED_LOCATION_DEBUG "${ESRI_WIN}/bin/EsriCommonQtd.dll"
        IMPORTED_IMPLIB_DEBUG   "${ESRI_WIN}/lib/EsriCommonQtd.lib")
endif()

qt_add_executable(mavops
    src/main.cpp
    src/panels/map/offline_map.cpp
)

target_include_directories(mavops PRIVATE src)
target_compile_definitions(mavops PRIVATE MAPS_DIR="${CMAKE_SOURCE_DIR}/maps")

set_target_properties(mavops PROPERTIES
    BUILD_RPATH "${ARCGIS_SDK_DIR}/sdk/linux/x64/lib;$ENV{HOME}/.local/lib"
    INSTALL_RPATH "${ARCGIS_SDK_DIR}/sdk/linux/x64/lib;$ENV{HOME}/.local/lib"
)

qt_add_qml_module(mavops
    URI frontend
    VERSION 1.0
        QML_FILES
        src/Dashboard.qml
        src/panels/map/MapPanel.qml
        src/panels/cli/CliPanel.qml
        src/panels/cli/CliBtn.qml
        src/panels/hud/HUDPanel.qml
        src/panels/hud/HorizonDisplay.qml
        src/panels/hud/RollPitchOverlay.qml
        src/panels/hud/HeadingTape.qml
        src/panels/hud/SpeedAltitudeTapes.qml
        src/panels/hud/StatusOverlay.qml
        src/panels/camera/CameraPanel.qml
        src/panels/parameters/ParameterPanel.qml
        src/panels/log/LogPanel.qml
        src/panels/common/Group.qml
        src/panels/common/Panel.qml
        src/panels/common/Softkey.qml
    RESOURCES
        assets/fonts/OpenSans-SemiBold.ttf
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Multimedia
    Qt6::Positioning
    Qt6::Sensors
    Qt6::WebSockets
    ArcGISRuntime::Cpp
)

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:ArcGISRuntime::Core>
            "${ESRI_WIN}/bin/runtimecore.dll"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${ESRI_WIN}/shaders"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders)
endif()
