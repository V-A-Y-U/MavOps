import QtQuick

pragma ComponentBehavior: Bound

Panel {
    id: root
    objectName: "channelSelectorPanel"

    radius: 0
    color: "#000000"
    clip: true
    label: ""
    border.width: 0

    property int selectedDroneIndex: 1
    signal droneSelected(int droneIndex, string droneName)

    property bool isArmed: false
    property bool isRtl: false
    signal armClicked(bool armed)
    signal rtlClicked(bool rtl)

    property int connectedMask: 0
    property color batBorderColor: "#D32F2F"
    property color batBgColor: "#3A1E1E"
    property color batTextColor: "#FF5252"

    property color gpsBorderColor: "#228B22"
    property color gpsBgColor: "#1E3A24"
    property color gpsTextColor: "#47FF3D"

    property color comBorderColor: "#D32F2F"
    property color comBgColor: "#3A1E1E"
    property color comTextColor: "#FF5252"

    property string weatherWind: "080° / 12 KT"
    property string weatherTemp: "24°C"
    property string weatherBaro: "1013 hPa"
    property string weatherVis: "10 KM"
    property string weatherCondition: "CLEAR"

    property string weatherApiUrl: "https://aviationweather.gov/api/data/metar?ids=VECC&hours=0"
    property int weatherUpdateInterval: 3600000 // Hourly (in ms)

    function selectDrone(droneIndex, droneName) {
        root.selectedDroneIndex = droneIndex
        root.droneSelected(droneIndex, droneName)
    }

    function fetchWeather() {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", root.weatherApiUrl);
        xhr.timeout = 15000;
        xhr.onreadystatechange = function() {
            if (xhr.readyState === XMLHttpRequest.DONE) {
                if (xhr.status === 200) {
                    var parsed = root.parseMetar(xhr.responseText);
                    if (parsed) {
                        if (parsed.wind) root.weatherWind = parsed.wind;
                        if (parsed.temp) root.weatherTemp = parsed.temp;
                        if (parsed.baro) root.weatherBaro = parsed.baro;
                        if (parsed.vis) root.weatherVis = parsed.vis;
                        if (parsed.condition) root.weatherCondition = parsed.condition;
                        weatherRetryTimer.stop();
                    }
                } else {
                    weatherRetryTimer.restart();
                }
            }
        };
        xhr.ontimeout = function() {
            weatherRetryTimer.restart();
        };
        xhr.onerror = function() {
            weatherRetryTimer.restart();
        };
        xhr.send();
    }

    function parseMetar(raw) {
        if (!raw || typeof raw !== 'string') return null;
        var text = raw.trim();
        if (!text) return null;

        if (text.startsWith('[') || text.startsWith('{')) {
            try {
                var data = JSON.parse(text);
                var entry = Array.isArray(data) ? data[0] : data;
                if (entry) {
                    if (entry.rawOb) {
                        return root.parseMetarText(entry.rawOb);
                    }
                    var wind = "";
                    if (entry.wdir !== undefined && entry.wspd !== undefined) {
                        if (entry.wdir === 0 && entry.wspd === 0) {
                            wind = "CALM";
                        } else {
                            var dir = String(entry.wdir);
                            while (dir.length < 3) dir = "0" + dir;
                            wind = dir + "° / " + entry.wspd + " KT";
                        }
                    }
                    var temp = (entry.temp !== undefined) ? entry.temp + "°C" : "";
                    var baro = (entry.altim !== undefined) ? Math.round(entry.altim) + " hPa" : "";
                    var vis = "";
                    if (entry.visib !== undefined) {
                        vis = entry.visib + " SM";
                    }
                    var condition = entry.wxString || (entry.cover ? entry.cover : "CLEAR");
                    return { wind: wind, temp: temp, baro: baro, vis: vis, condition: condition };
                }
            } catch (e) {
                console.error("JSON parse error:", e);
            }
        }

        return root.parseMetarText(text);
    }

    function parseMetarText(metarStr) {
        var tokens = metarStr.trim().split(/\s+/);
        if (tokens.length === 0) return null;

        var wind = "";
        var temp = "";
        var baro = "";
        var vis = "";
        var condition = "";

        var wxDict = {
            "TS": "THUNDER",
            "TSRA": "T-STORM",
            "+TSRA": "HVY STORM",
            "-TSRA": "LT STORM",
            "RA": "RAIN",
            "+RA": "HVY RAIN",
            "-RA": "LT RAIN",
            "DZ": "DRIZZLE",
            "-DZ": "LT DRIZZLE",
            "+DZ": "HVY DRIZZLE",
            "SN": "SNOW",
            "-SN": "LT SNOW",
            "+SN": "HVY SNOW",
            "SG": "SNOW GRAINS",
            "IC": "ICE",
            "PL": "ICE PELLETS",
            "GR": "HAIL",
            "GS": "SMALL HAIL",
            "HZ": "HAZE",
            "BR": "MIST",
            "FG": "FOG",
            "FU": "SMOKE",
            "VA": "ASH",
            "DU": "DUST",
            "SA": "SAND",
            "SQ": "SQUALL",
            "FC": "TORNADO",
            "SS": "SANDSTORM",
            "DS": "DUSTSTORM",
            "SHRA": "SHOWERS",
            "-SHRA": "LT SHOWERS",
            "+SHRA": "HVY SHOWERS",
            "VCTS": "VC STORM",
            "VCFG": "VC FOG",
            "FZRA": "FRZ RAIN",
            "FZFG": "FRZ FOG",
            "BLSN": "BLW SNOW",
            "DRSN": "DFT SNOW",
            "NSW": "CLEAR"
        };

        var foundWx = "";
        var cloudCover = "";

        for (var i = 0; i < tokens.length; ++i) {
            var token = tokens[i];

            if (token === "RMK" || token === "TEMPO" || token === "BECMG") {
                break;
            }

            if (token === "CAVOK") {
                if (!vis) vis = "10 KM";
                if (!condition) condition = "CLEAR";
                continue;
            }

            // Wind (e.g. 01005KT, VRB03KT, 24015G25KT, 00000KT)
            var windMatch = token.match(/^(\d{3}|VRB)(\d{2,3})(?:G(\d{2,3}))?(KT|MPS|KMH)$/);
            if (windMatch && !wind) {
                var wDir = windMatch[1];
                var wSpeed = parseInt(windMatch[2], 10);
                var wGust = windMatch[3];
                var wUnit = windMatch[4];

                if (wDir === "000" && wSpeed === 0) {
                    wind = "CALM";
                } else {
                    var speedStr = wSpeed + (wGust ? "G" + wGust : "") + " " + wUnit;
                    if (wDir === "VRB") {
                        wind = "VRB / " + speedStr;
                    } else {
                        wind = wDir + "° / " + speedStr;
                    }
                }
                continue;
            }

            // Visibility in meters (ICAO 4-digit, e.g. 3200, 9999, 0800)
            if (/^\d{4}$/.test(token) && !vis) {
                var meters = parseInt(token, 10);
                if (meters >= 9999) {
                    vis = "10 KM";
                } else if (meters >= 1000) {
                    var km = (meters / 1000).toFixed(1);
                    vis = (km.endsWith(".0") ? km.slice(0, -2) : km) + " KM";
                } else {
                    vis = meters + " M";
                }
                continue;
            }

            // Visibility in statute miles (FAA, e.g. 10SM, 6SM, 1/2SM)
            var smMatch = token.match(/^([PM]?\d+(?:\/\d+)?|\d+\s+\d+\/\d+)SM$/);
            if (smMatch && !vis) {
                vis = smMatch[1] + " SM";
                continue;
            }

            // Temperature / Dew point (e.g. 23/22, M02/M05)
            var tempMatch = token.match(/^(M?\d{2})\/(M?\d{2})?$/);
            if (tempMatch && !temp) {
                var tStr = tempMatch[1];
                var tVal = parseInt(tStr.replace("M", "-"), 10);
                temp = tVal + "°C";
                continue;
            }

            // Altimeter / QNH (e.g. Q1014 or A2996)
            var qnhMatch = token.match(/^Q(\d{4})$/);
            if (qnhMatch && !baro) {
                baro = parseInt(qnhMatch[1], 10) + " hPa";
                continue;
            }
            var altMatch = token.match(/^A(\d{4})$/);
            if (altMatch && !baro) {
                var inHg = parseInt(altMatch[1], 10) / 100;
                var hpa = Math.round(inHg * 33.863886666667);
                baro = hpa + " hPa";
                continue;
            }

            // Weather phenomena
            if (wxDict[token]) {
                foundWx = wxDict[token];
                continue;
            } else if (/^(\+|-)?(DZ|RA|SN|SG|IC|PL|GR|GS|UP|BR|FG|FU|VA|DU|SA|HZ|PY|PO|SQ|FC|SS|DS|TS|SH|FZ)+$/.test(token)) {
                foundWx = token;
                continue;
            }

            // Clouds (e.g. FEW020, SCT100, BKN030, OVC010)
            if (/^(FEW|SCT|BKN|OVC)\d{3}/.test(token)) {
                if (!cloudCover) {
                    var cover = token.slice(0, 3);
                    if (cover === "OVC") cloudCover = "OVERCAST";
                    else if (cover === "BKN") cloudCover = "BROKEN";
                    else if (cover === "SCT") cloudCover = "SCATTERED";
                    else if (cover === "FEW") cloudCover = "FEW CLOUDS";
                }
            } else if (token === "SKC" || token === "CLR" || token === "NSC" || token === "NCD") {
                if (!cloudCover) cloudCover = "CLEAR";
            }
        }

        if (foundWx) {
            condition = foundWx;
        } else if (cloudCover) {
            condition = cloudCover;
        } else if (!condition) {
            condition = "CLEAR";
        }

        return {
            wind: wind || "N/A",
            temp: temp || "N/A",
            baro: baro || "N/A",
            vis: vis || "N/A",
            condition: condition || "CLEAR"
        };
    }

    Timer {
        id: weatherTimer
        interval: root.weatherUpdateInterval
        repeat: true
        running: true
        onTriggered: root.fetchWeather()
    }

    Timer {
        id: weatherRetryTimer
        interval: 60000
        repeat: false
        running: false
        onTriggered: root.fetchWeather()
    }

    Component.onCompleted: {
        root.fetchWeather();
    }

    property var drones: [
        { id: 1, name: "Drishti" },
        { id: 2, name: "Rakshak" },
        { id: 3, name: "Sagar" },
        { id: 4, name: "Jatayu" },
        { id: 5, name: "Garud" }
    ]

    Column {
        id: gridLayout
        anchors.fill: parent
        spacing: 6

        readonly property real cellWidth: (width - 4 * spacing) / 5
        readonly property real cellHeight: (height - 2 * spacing) / 3

        Rectangle {
            id: weatherRow
            width: gridLayout.width
            height: gridLayout.cellHeight
            radius: 0
            color: "#000000"
            border.width: 1
            border.color: "#FFFFFF"
            clip: true

            Row {
                anchors.fill: parent
                spacing: gridLayout.spacing

                Repeater {
                    model: [
                        { label: "WIND", value: root.weatherWind },
                        { label: "TEMP", value: root.weatherTemp },
                        { label: "QNH",  value: root.weatherBaro },
                        { label: "VIS",  value: root.weatherVis },
                        { label: "WX",   value: root.weatherCondition }
                    ]

                    Item {
                        required property var modelData
                        required property int index

                        width: gridLayout.cellWidth
                        height: weatherRow.height

                        Column {
                            anchors.centerIn: parent
                            spacing: 2

                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: modelData.label
                                font.pixelSize: 11
                                font.bold: true
                                color: "#8A9099"
                            }

                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: modelData.value
                                font.pixelSize: 11
                                font.bold: true
                                color: "#FFFFFF"
                                width: Math.max(0, gridLayout.cellWidth - 4)
                                horizontalAlignment: Text.AlignHCenter
                                elide: Text.ElideRight
                            }
                        }
                    }
                }
            }
        }

        Row {
            width: gridLayout.width
            height: gridLayout.cellHeight
            spacing: gridLayout.spacing

            Rectangle {
                id: batBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: batMouse.containsMouse ? Qt.lighter(root.batBgColor, 1.2) : root.batBgColor
                border.width: 1
                border.color: batMouse.containsMouse ? Qt.lighter(root.batBorderColor, 1.2) : root.batBorderColor

                Text {
                    anchors.centerIn: parent
                    text: "BAT"
                    font.pixelSize: 11
                    font.bold: true
                    color: batMouse.containsMouse ? Qt.lighter(root.batTextColor, 1.2) : root.batTextColor
                }

                MouseArea {
                    id: batMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                }
            }

            Rectangle {
                id: gpsBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: gpsMouse.containsMouse ? Qt.lighter(root.gpsBgColor, 1.2) : root.gpsBgColor
                border.width: 1
                border.color: gpsMouse.containsMouse ? Qt.lighter(root.gpsBorderColor, 1.2) : root.gpsBorderColor

                Text {
                    anchors.centerIn: parent
                    text: "GPS"
                    font.pixelSize: 11
                    font.bold: true
                    color: gpsMouse.containsMouse ? Qt.lighter(root.gpsTextColor, 1.2) : root.gpsTextColor
                }

                MouseArea {
                    id: gpsMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                }
            }

            Rectangle {
                id: comBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: comMouse.containsMouse ? Qt.lighter(root.comBgColor, 1.2) : root.comBgColor
                border.width: 1
                border.color: comMouse.containsMouse ? Qt.lighter(root.comBorderColor, 1.2) : root.comBorderColor

                Text {
                    anchors.centerIn: parent
                    text: "COM"
                    font.pixelSize: 11
                    font.bold: true
                    color: comMouse.containsMouse ? Qt.lighter(root.comTextColor, 1.2) : root.comTextColor
                }

                MouseArea {
                    id: comMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                }
            }

            Rectangle {
                id: armBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: root.isArmed ? "#2D3135" : (armMouse.containsMouse ? "#484D53" : "#383C41")
                border.width: 1
                border.color: armMouse.containsMouse ? "#5A6066" : "#26292D"

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.verticalCenterOffset: -3
                    text: "ARM"
                    font.pixelSize: 11
                    font.bold: true
                    color: root.isArmed ? "#FFFFFF" : (armMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 5
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 28
                    height: 4
                    radius: 0
                    color: root.isArmed ? "#00FF66" : "#1C201E"
                    border.width: 0
                }

                MouseArea {
                    id: armMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.isArmed = !root.isArmed
                        root.armClicked(root.isArmed)
                    }
                }
            }

            Rectangle {
                id: rtlBtn
                width: gridLayout.cellWidth
                height: gridLayout.cellHeight
                radius: 0
                color: root.isRtl ? "#2D3135" : (rtlMouse.containsMouse ? "#484D53" : "#383C41")
                border.width: 1
                border.color: rtlMouse.containsMouse ? "#5A6066" : "#26292D"

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.verticalCenterOffset: -3
                    text: "RTL"
                    font.pixelSize: 11
                    font.bold: true
                    color: root.isRtl ? "#FFFFFF" : (rtlMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 5
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 28
                    height: 4
                    radius: 0
                    color: root.isRtl ? "#00FF66" : "#1C201E"
                    border.width: 0
                }

                MouseArea {
                    id: rtlMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        root.isRtl = !root.isRtl
                        root.rtlClicked(root.isRtl)
                    }
                }
            }
        }

        Row {
            width: gridLayout.width
            height: gridLayout.cellHeight
            spacing: gridLayout.spacing

            Repeater {
                model: root.drones

                Rectangle {
                    id: btnItem
                    required property var modelData
                    required property int index

                    readonly property bool isSelected: root.selectedDroneIndex === btnItem.modelData.id
                    readonly property bool isConnected: (root.connectedMask & (1 << (btnItem.modelData.id - 1))) !== 0

                    width: gridLayout.cellWidth
                    height: gridLayout.cellHeight
                    radius: 0

                    color: isSelected ? "#2D3135" : (btnMouse.containsMouse ? "#484D53" : "#383C41")
                    border.width: 1
                    border.color: btnMouse.containsMouse ? "#5A6066" : "#26292D"

                    Rectangle {
                        anchors.top: parent.top
                        anchors.topMargin: 4
                        anchors.right: parent.right
                        anchors.rightMargin: 4
                        width: 5
                        height: 5
                        radius: 2.5
                        color: btnItem.isConnected ? "#00FF66" : "#444950"
                        border.width: 0
                    }

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.verticalCenterOffset: -3
                        text: btnItem.modelData.name
                        font.pixelSize: 11
                        font.bold: true
                        color: btnItem.isSelected ? "#FFFFFF" : (btnMouse.containsMouse ? "#FFFFFF" : "#B5B8BC")
                    }

                    Rectangle {
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 5
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: 28
                        height: 4
                        radius: 0
                        color: btnItem.isSelected ? "#00FF66" : "#1C201E"
                        border.width: 0
                    }

                    MouseArea {
                        id: btnMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            root.selectDrone(btnItem.modelData.id, btnItem.modelData.name)
                        }
                    }
                }
            }
        }
    }
}
