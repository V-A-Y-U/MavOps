cmake_minimum_required(VERSION 3.16)
project(mavops VERSION 1.0)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern")
    set(_EXTERN_ARCHIVE "")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern.tar.gz")
        set(_EXTERN_ARCHIVE "${CMAKE_CURRENT_SOURCE_DIR}/extern.tar.gz")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern.tgz")
        set(_EXTERN_ARCHIVE "${CMAKE_CURRENT_SOURCE_DIR}/extern.tgz")
    endif()

    if(_EXTERN_ARCHIVE)
        message(STATUS "Found ${_EXTERN_ARCHIVE}, automatically extracting...")
        execute_process(
            COMMAND ${CMAKE_COMMAND} -E tar -xzf "${_EXTERN_ARCHIVE}"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE _EXTERN_TAR_RESULT
        )
        if(NOT _EXTERN_TAR_RESULT EQUAL 0)
            message(FATAL_ERROR "Failed to extract ${_EXTERN_ARCHIVE}")
        endif()
    endif()
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/maps")
    set(_MAPS_ARCHIVE "")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/maps.tar.gz")
        set(_MAPS_ARCHIVE "${CMAKE_CURRENT_SOURCE_DIR}/maps.tar.gz")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/maps.tgz")
        set(_MAPS_ARCHIVE "${CMAKE_CURRENT_SOURCE_DIR}/maps.tgz")
    endif()

    if(_MAPS_ARCHIVE)
        message(STATUS "Found ${_MAPS_ARCHIVE}, automatically extracting...")
        execute_process(
            COMMAND ${CMAKE_COMMAND} -E tar -xzf "${_MAPS_ARCHIVE}"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE _MAPS_TAR_RESULT
        )
        if(NOT _MAPS_TAR_RESULT EQUAL 0)
            message(FATAL_ERROR "Failed to extract ${_MAPS_ARCHIVE}")
        endif()
    endif()
endif()

if(NOT QT_SDK_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/Qt/6.8.2/gcc_64")
        set(QT_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/Qt/6.8.2/gcc_64")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/Qt")
        file(GLOB QT_VERSION_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/extern/Qt/*.*.*/gcc_64")
        if(QT_VERSION_DIRS)
            list(GET QT_VERSION_DIRS 0 QT_SDK_DIR)
        else()
            set(QT_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/Qt")
        endif()
    elseif(EXISTS "$ENV{HOME}/Qt/6.8.2/gcc_64")
        set(QT_SDK_DIR "$ENV{HOME}/Qt/6.8.2/gcc_64")
    endif()
endif()

if(QT_SDK_DIR)
    set(QT_SDK_DIR "${QT_SDK_DIR}" CACHE PATH "Path to Qt SDK" FORCE)
    list(PREPEND CMAKE_PREFIX_PATH "${QT_SDK_DIR}")
    if(EXISTS "${QT_SDK_DIR}/lib/cmake/Qt6Qml/QmlPlugins/Qt6QmlAssetDownloaderpluginConfig.cmake"
       AND NOT EXISTS "${QT_SDK_DIR}/lib/libQt6ExamplesAssetDownloader.a")
        # The bundled extern/Qt archive omits unused static archives such as
        # libQt6ExamplesAssetDownloader.a, which breaks Qt6's auto QML plugin scan.
        set(QT_SKIP_AUTO_QML_PLUGIN_INCLUSION ON)
        set(_MAVOPS_NO_QML_IMPORT_SCAN TRUE)
    endif()
endif()

if(EXISTS "$ENV{HOME}/.local/lib/cmake/Qt6Positioning")
    set(Qt6Positioning_DIR "$ENV{HOME}/.local/lib/cmake/Qt6Positioning")
    set(Qt6Sensors_DIR "$ENV{HOME}/.local/lib/cmake/Qt6Sensors")
    set(Qt6WebSockets_DIR "$ENV{HOME}/.local/lib/cmake/Qt6WebSockets")
    list(PREPEND CMAKE_PREFIX_PATH "$ENV{HOME}/.local")
endif()

find_package(Qt6 6.8 REQUIRED COMPONENTS Gui Qml Quick Multimedia Positioning Sensors WebSockets)
qt_standard_project_setup(REQUIRES 6.8)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT ARCGIS_SDK_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/ArcGIS/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0")
        set(ARCGIS_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/ArcGIS/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0")
    else()
        message(FATAL_ERROR "ARCGIS_SDK_DIR is not set. Place ArcGIS under extern/ArcGIS/")
    endif()
endif()

set(ARCGIS_SDK_DIR "${ARCGIS_SDK_DIR}" CACHE PATH "Path to ArcGIS SDK" FORCE)
set(ArcGISRuntime_INSTALL_DIR "${ARCGIS_SDK_DIR}" CACHE PATH "Install directory of ArcGISRuntime" FORCE)
list(APPEND CMAKE_MODULE_PATH "${ARCGIS_SDK_DIR}/sdk/ideintegration/ArcGISRuntimeQmlCppTemplate300_1_0/cmake")

if(NOT MAVSDK_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/mavsdk/lib/cmake/MAVSDK")
        set(MAVSDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/mavsdk/lib/cmake/MAVSDK")
        set(MAVSDK_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/mavsdk")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/MAVSDK/lib/cmake/MAVSDK")
        set(MAVSDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/MAVSDK/lib/cmake/MAVSDK")
        set(MAVSDK_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/MAVSDK")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/mavsdk")
        set(MAVSDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/mavsdk")
        set(MAVSDK_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/mavsdk")
    endif()
endif()

if(MAVSDK_DIR)
    set(MAVSDK_DIR "${MAVSDK_DIR}" CACHE PATH "Path to MAVSDK CMake package" FORCE)
endif()

if(MAVSDK_SDK_DIR)
    list(PREPEND CMAKE_PREFIX_PATH "${MAVSDK_SDK_DIR}")
endif()

if(NOT pugixml_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/pugixml/lib/cmake/pugixml")
        set(pugixml_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/pugixml/lib/cmake/pugixml")
        set(PUGIXML_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/pugixml")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extern/pugixml")
        set(pugixml_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/pugixml")
        set(PUGIXML_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/extern/pugixml")
    endif()
endif()

if(pugixml_DIR)
    set(pugixml_DIR "${pugixml_DIR}" CACHE PATH "Path to pugixml CMake package" FORCE)
endif()

if(PUGIXML_SDK_DIR)
    list(PREPEND CMAKE_PREFIX_PATH "${PUGIXML_SDK_DIR}")
endif()

find_package(ArcGISRuntime 300.1 REQUIRED COMPONENTS Cpp)
find_package(MAVSDK REQUIRED)
find_package(Threads REQUIRED)
find_package(pugixml REQUIRED)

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

    src/panels/hud/telem/telem.cpp
    src/panels/hud/telem/attitude.cpp
    src/panels/hud/telem/motion.cpp
    src/panels/hud/telem/status.cpp
    src/panels/hud/telem/updater.cpp
    src/panels/hud/telem/history.cpp

    src/panels/fleet/fleet.cpp
    src/panels/fleet/context.cpp
    src/panels/fleet/sync.cpp
    src/panels/fleet/annunciator.cpp
    src/panels/fleet/actions.cpp
    src/panels/fleet/listener.cpp

    src/panels/sub_display/params/params.cpp
    src/panels/sub_display/params/sync.cpp
    src/panels/sub_display/params/updater.cpp
    src/panels/sub_display/params/sample.cpp
    src/panels/sub_display/flog/flog.cpp
    src/panels/sub_display/flog/logger.cpp
    src/panels/sub_display/waypt/waypt.cpp
    src/panels/sub_display/waypt/map_sync.cpp
<<<<<<< HEAD
=======
    src/panels/sub_display/waypt/mission.cpp
>>>>>>> 854cc38f476a96326df9b183df63a78e19c29181

    src/panels/control/weather.cpp

    src/panels/map/map_view.cpp
    src/panels/map/fence/parser.cpp
    src/panels/map/fence/fence.cpp
    src/panels/map/util/utility.cpp
    src/panels/map/util/symbols.cpp
    src/panels/map/geotag/layers.cpp
    src/panels/map/geotag/waypoint.cpp
    src/panels/map/geotag/survivor.cpp
    src/panels/map/geotag/drone.cpp
    src/panels/map/geotag/trail.cpp

    include/MavOps/control/weather.hpp
    include/MavOps/hud/telem.hpp
    include/MavOps/hud/internal.hpp
    include/MavOps/fleet/fleet.hpp
    include/MavOps/fleet/internal.hpp
    include/MavOps/params/params.hpp
    include/MavOps/params/internal.hpp
    include/MavOps/flog/flog.hpp
    include/MavOps/flog/internal.hpp
    include/MavOps/waypt/waypt.hpp
    include/MavOps/waypt/internal.hpp
    include/MavOps/map/fence/parser.hpp
    include/MavOps/map/fence/fence.hpp
    include/MavOps/map/util/utility.hpp
    include/MavOps/map/util/symbols.hpp
    include/MavOps/map/geotag/geotag.hpp
    include/MavOps/map/geotag/internal.hpp
)

target_include_directories(mavops PRIVATE src
    ${CMAKE_SOURCE_DIR}/include
)
target_compile_definitions(mavops PRIVATE
    MAPS_DIR="${CMAKE_SOURCE_DIR}/maps"
    KML_PATH="${CMAKE_SOURCE_DIR}/assets/kml/mission.kml"
)

set(MAVOPS_RPATH
    "${ARCGIS_SDK_DIR}/sdk/linux/x64/lib"
    "${QT_SDK_DIR}/lib"
    "${MAVSDK_SDK_DIR}/lib"
    "/usr/local/lib"
    "$ORIGIN/../extern/ArcGIS/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0/sdk/linux/x64/lib"
    "$ORIGIN/../extern/Qt/6.8.2/gcc_64/lib"
    "$ORIGIN/../extern/mavsdk/lib"
    "$ORIGIN/../extern/MAVSDK/lib"
    "$ENV{HOME}/.local/lib"
)

set_target_properties(mavops PROPERTIES
    BUILD_RPATH "${MAVOPS_RPATH}"
    INSTALL_RPATH "${MAVOPS_RPATH}"
)

if(UNIX AND NOT APPLE)
    target_link_options(mavops PRIVATE "-Wl,--disable-new-dtags")
endif()

if(QT_SDK_DIR)
    file(GENERATE
        OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/qt.conf"
        CONTENT "[Paths]\nPrefix = ${QT_SDK_DIR}\nPlugins = plugins\nQml2Imports = qml\n"
    )
endif()

qt_add_qml_module(mavops
    URI frontend
    VERSION 1.0
        QML_FILES
        src/Dashboard.qml
        src/panels/map/MapPanel.qml

        src/panels/hud/HUDPanel.qml
        src/panels/hud/HorizonDisplay.qml
        src/panels/hud/RollPitchOverlay.qml
        src/panels/hud/HeadingTape.qml
        src/panels/hud/SpeedAltitudeTapes.qml
        src/panels/hud/StatusOverlay.qml

        src/panels/camera/CameraPanel.qml
        src/panels/control/ControlPanel.qml
        src/panels/control/WeatherPanel.qml
        src/panels/control/AnnunciatorPanel.qml
        src/panels/control/VehicleSelector.qml

        src/panels/sub_display/SubDisplayPanel.qml
        src/panels/sub_display/ParamListView.qml
        src/panels/sub_display/TelemGraphView.qml
        src/panels/sub_display/FlightLogView.qml
        src/panels/sub_display/WayptListView.qml
        src/panels/sub_display/WayptHeaderBlock.qml
        src/panels/sub_display/WayptGridLines.qml
        src/panels/sub_display/WayptHalfTable.qml

        src/panels/common/Group.qml
        src/panels/common/Panel.qml
        src/panels/common/Softkey.qml
    RESOURCES
        assets/fonts/OpenSans-SemiBold.ttf
        assets/params/curated.csv
        assets/fence/jadavpur.kml
        assets/airports.json
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Multimedia
    Qt6::Positioning
    Qt6::Sensors
    Qt6::WebSockets

    MAVSDK::mavsdk
    Threads::Threads
    ArcGISRuntime::Cpp
    pugixml::pugixml
)

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:ArcGISRuntime::Core>
            "${ESRI_WIN}/bin/runtimecore.dll"
            $<TARGET_FILE:MAVSDK::mavsdk>
            $<TARGET_FILE:pugixml::shared>
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${ESRI_WIN}/shaders"
            $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders)
endif()

target_compile_options(mavops PRIVATE
    $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/W4>
    $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<NOT:$<CXX_COMPILER_ID:MSVC>>>:-Wall -Wextra -Wpedantic -Wno-unused-result>
)

if(_MAVOPS_NO_QML_IMPORT_SCAN)
    set_target_properties(mavops PROPERTIES QT_QML_MODULE_NO_IMPORT_SCAN TRUE)
endif()

qt_finalize_executable(mavops)
