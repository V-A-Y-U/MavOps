# Builds the frontend app and packs the QML files and font into it.
cmake_minimum_required(VERSION 3.16)
project(mavops VERSION 1.0)

find_package(Qt6 6.5 COMPONENTS Quick REQUIRED)
qt_standard_project_setup(REQUIRES 6.8)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

qt_add_executable(mavops src/main.cpp)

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

find_package(Qt6 REQUIRED COMPONENTS Gui Qml Quick)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
)
