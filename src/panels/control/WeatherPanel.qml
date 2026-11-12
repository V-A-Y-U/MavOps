import QtQuick

pragma ComponentBehavior: Bound

Rectangle {
    id: weatherRow
    objectName: "weatherPanel"
    radius: 0
    color: "#000000"
    border.width: 1
    border.color: "#FFFFFF"
    clip: true

    property string icaoCode: "VECC"
    property string airportName: "Netaji Subhas Chandra Bose International Airport"
    property real airportDistanceKm: 0.0

    property string weatherWind: "080° / 12 KT"
    property string weatherTemp: "24°C"
    property string weatherBaro: "1013 hPa"
    property string weatherVis: "10 KM"
    property string weatherCondition: "CLEAR"
    property string weatherApiUrl: "https://aviationweather.gov/api/data/metar?ids=" + icaoCode + "&hours=0"
    property int weatherUpdateInterval: 3600000
    property real spacing: 6

    readonly property real cellWidth: (width - 4 * spacing) / 5

    function setIcaoCode(code) {
        if (!code) return;
        weatherRow.icaoCode = code;
        weatherRow.fetchWeather();
    }

    function calculateHaversineDistanceKm(lat1, lon1, lat2, lon2) {
        var toRad = Math.PI / 180.0;
        var dLat = (lat2 - lat1) * toRad;
        var dLon = (lon2 - lon1) * toRad;
        var rLat1 = lat1 * toRad;
        var rLat2 = lat2 * toRad;
        var a = Math.sin(dLat / 2) * Math.sin(dLat / 2) +
                Math.cos(rLat1) * Math.cos(rLat2) *
                Math.sin(dLon / 2) * Math.sin(dLon / 2);
        if (a > 1.0) a = 1.0;
        if (a < 0.0) a = 0.0;
        var c = 2.0 * Math.atan2(Math.sqrt(a), Math.sqrt(1.0 - a));
        return 6371.0 * c;
    }

    property var airportsList: []

    function loadAirports(callback) {
        if (weatherRow.airportsList && weatherRow.airportsList.length > 0) {
            if (callback) callback(weatherRow.airportsList);
            return;
        }
        var xhr = new XMLHttpRequest();
        // Candidate URLs: Qt resource path or relative filesystem path
        var url = Qt.resolvedUrl("../../../assets/airports.json");
        xhr.open("GET", url);
        xhr.onreadystatechange = function() {
            if (xhr.readyState === XMLHttpRequest.DONE) {
                if (xhr.status === 200 || xhr.status === 0) {
                    try {
                        weatherRow.airportsList = JSON.parse(xhr.responseText);
                        if (callback) callback(weatherRow.airportsList);
                    } catch (e) {
                        console.error("[WeatherPanel] JSON parse error in airports.json:", e);
                    }
                } else {
                    // Fallback to QRC resource if relative path fails
                    var qrcXhr = new XMLHttpRequest();
                    qrcXhr.open("GET", "qrc:/qt/qml/frontend/assets/airports.json");
                    qrcXhr.onreadystatechange = function() {
                        if (qrcXhr.readyState === XMLHttpRequest.DONE && (qrcXhr.status === 200 || qrcXhr.status === 0)) {
                            try {
                                weatherRow.airportsList = JSON.parse(qrcXhr.responseText);
                                if (callback) callback(weatherRow.airportsList);
                            } catch (err) {
                                console.error("[WeatherPanel] QRC parse error:", err);
                            }
                        }
                    };
                    qrcXhr.send();
                }
            }
        };
        xhr.send();
    }

    function updateClosestAirportFromWaypoint(lat, lon) {
        loadAirports(function(airports) {
            if (!airports || airports.length === 0) return;
            var bestAirport = airports[0];
            var minD = weatherRow.calculateHaversineDistanceKm(lat, lon, airports[0].lat, airports[0].lon);
            for (var i = 1; i < airports.length; ++i) {
                var d = weatherRow.calculateHaversineDistanceKm(lat, lon, airports[i].lat, airports[i].lon);
                if (d < minD) {
                    minD = d;
                    bestAirport = airports[i];
                }
            }
            weatherRow.icaoCode = bestAirport.icao;
            weatherRow.airportName = bestAirport.name;
            weatherRow.airportDistanceKm = minD;
            weatherRow.fetchWeather();
        });
    }

    function fetchWeather() {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", weatherRow.weatherApiUrl);
        xhr.timeout = 15000;
        xhr.onreadystatechange = function() {
            if (xhr.readyState === XMLHttpRequest.DONE) {
                if (xhr.status === 200) {
                    var parsed = weatherRow.parseMetar(xhr.responseText);
                    if (parsed) {
                        if (parsed.wind) weatherRow.weatherWind = parsed.wind;
                        if (parsed.temp) weatherRow.weatherTemp = parsed.temp;
                        if (parsed.baro) weatherRow.weatherBaro = parsed.baro;
                        if (parsed.vis) weatherRow.weatherVis = parsed.vis;
                        if (parsed.condition) weatherRow.weatherCondition = parsed.condition;
                        weatherRetryTimer.stop();
                    }
                } else { weatherRetryTimer.restart(); }
            }
        };
        xhr.ontimeout = function() { weatherRetryTimer.restart(); };
        xhr.onerror = function() { weatherRetryTimer.restart(); };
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
                    if (entry.rawOb) return weatherRow.parseMetarText(entry.rawOb);
                    var wind = (entry.wdir === 0 && entry.wspd === 0) ? "CALM" :
                        (entry.wdir !== undefined && entry.wspd !== undefined) ?
                        String(entry.wdir).padStart(3, "0") + "° / " + entry.wspd + " KT" : "";
                    var temp = (entry.temp !== undefined) ? entry.temp + "°C" : "";
                    var baro = (entry.altim !== undefined) ? Math.round(entry.altim) + " hPa" : "";
                    var vis = (entry.visib !== undefined) ? entry.visib + " SM" : "";
                    var condition = entry.wxString || entry.cover || "CLEAR";
                    return { wind: wind, temp: temp, baro: baro, vis: vis, condition: condition };
                }
            } catch (e) { console.error("JSON parse error:", e); }
        }
        return weatherRow.parseMetarText(text);
    }

    function parseMetarText(metarStr) {
        var tokens = metarStr.trim().split(/\s+/);
        if (tokens.length === 0) return null;
        var wind = "", temp = "", baro = "", vis = "", condition = "", foundWx = "", cloudCover = "";
        var wxDict = { "TS":"THUNDER","TSRA":"T-STORM","+TSRA":"HVY STORM","-TSRA":"LT STORM",
            "RA":"RAIN","+RA":"HVY RAIN","-RA":"LT RAIN","DZ":"DRIZZLE","-DZ":"LT DRIZZLE",
            "+DZ":"HVY DRIZZLE","SN":"SNOW","-SN":"LT SNOW","+SN":"HVY SNOW","SG":"SNOW GRAINS",
            "IC":"ICE","PL":"ICE PELLETS","GR":"HAIL","GS":"SMALL HAIL","HZ":"HAZE","BR":"MIST",
            "FG":"FOG","FU":"SMOKE","VA":"ASH","DU":"DUST","SA":"SAND","SQ":"SQUALL","FC":"TORNADO",
            "SS":"SANDSTORM","DS":"DUSTSTORM","SHRA":"SHOWERS","-SHRA":"LT SHOWERS","+SHRA":"HVY SHOWERS",
            "VCTS":"VC STORM","VCFG":"VC FOG","FZRA":"FRZ RAIN","FZFG":"FRZ FOG","BLSN":"BLW SNOW",
            "DRSN":"DFT SNOW","NSW":"CLEAR" };

        for (var i = 0; i < tokens.length; ++i) {
            var tok = tokens[i];
            if (tok === "RMK" || tok === "TEMPO" || tok === "BECMG") break;
            if (tok === "CAVOK") { if (!vis) vis = "10 KM"; if (!condition) condition = "CLEAR"; continue; }
            var wm = tok.match(/^(\d{3}|VRB)(\d{2,3})(?:G(\d{2,3}))?(KT|MPS|KMH)$/);
            if (wm && !wind) {
                var spd = wm[2] + (wm[3] ? "G" + wm[3] : "") + " " + wm[4];
                wind = (wm[1] === "000" && parseInt(wm[2], 10) === 0) ? "CALM" : (wm[1] === "VRB" ? "VRB / " + spd : wm[1] + "° / " + spd);
                continue;
            }
            if (/^\d{4}$/.test(tok) && !vis) {
                var m = parseInt(tok, 10);
                vis = (m >= 9999) ? "10 KM" : (m >= 1000 ? (m / 1000).toFixed(1).replace(/\.0$/, "") + " KM" : m + " M");
                continue;
            }
            var sm = tok.match(/^([PM]?\d+(?:\/\d+)?|\d+\s+\d+\/\d+)SM$/);
            if (sm && !vis) { vis = sm[1] + " SM"; continue; }
            var tm = tok.match(/^(M?\d{2})\/(M?\d{2})?$/);
            if (tm && !temp) { temp = parseInt(tm[1].replace("M", "-"), 10) + "°C"; continue; }
            var qm = tok.match(/^Q(\d{4})$/);
            if (qm && !baro) { baro = parseInt(qm[1], 10) + " hPa"; continue; }
            var am = tok.match(/^A(\d{4})$/);
            if (am && !baro) { baro = Math.round(parseInt(am[1], 10) / 100 * 33.8639) + " hPa"; continue; }
            if (wxDict[tok]) { foundWx = wxDict[tok]; continue; }
            if (/^(FEW|SCT|BKN|OVC)\d{3}/.test(tok) && !cloudCover) {
                var c = tok.slice(0, 3);
                cloudCover = (c === "OVC") ? "OVERCAST" : (c === "BKN") ? "BROKEN" : (c === "SCT") ? "SCATTERED" : "FEW CLOUDS";
            } else if ((tok === "SKC" || tok === "CLR" || tok === "NSC") && !cloudCover) { cloudCover = "CLEAR"; }
        }
        return { wind: wind || "N/A", temp: temp || "N/A", baro: baro || "N/A", vis: vis || "N/A", condition: foundWx || cloudCover || condition || "CLEAR" };
    }

    Timer { id: weatherTimer; interval: weatherRow.weatherUpdateInterval; repeat: true; running: true; onTriggered: weatherRow.fetchWeather() }
    Timer { id: weatherRetryTimer; interval: 60000; repeat: false; running: false; onTriggered: weatherRow.fetchWeather() }
    Component.onCompleted: weatherRow.fetchWeather()

    Row {
        anchors.fill: parent
        spacing: weatherRow.spacing

        Repeater {
            visible: false
            model: [
                { label: "WIND", value: weatherRow.weatherWind },
                { label: "TEMP", value: weatherRow.weatherTemp },
                { label: "QNH",  value: weatherRow.weatherBaro },
                { label: "VIS",  value: weatherRow.weatherVis },
                { label: "WX",   value: weatherRow.weatherCondition }
            ]

            Item {
                required property var modelData
                required property int index
                width: weatherRow.cellWidth
                height: weatherRow.height

                Column {
                    anchors.centerIn: parent
                    spacing: 2
                    Text { anchors.horizontalCenter: parent.horizontalCenter; text: modelData.label; font.pixelSize: 11; font.bold: true; color: "#8A9099" }
                    Text { anchors.horizontalCenter: parent.horizontalCenter; text: modelData.value; font.pixelSize: 11; font.bold: true; color: "#FFFFFF"; width: Math.max(0, weatherRow.cellWidth - 4); horizontalAlignment: Text.AlignHCenter; elide: Text.ElideRight }
                }
            }
        }
    }
}
