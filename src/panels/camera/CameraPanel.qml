import QtQuick
import QtMultimedia

Panel {
    id: root
    clip: true
    label: player.hasVideo ? "" : "Camera"

    property url streamUrl: "rtsp://127.0.0.1:8554/siyi"

    MediaPlayer {
        id: player
        videoOutput: videoOutput
        audioOutput: AudioOutput {
            muted: true
        }
        source: root.streamUrl

        onErrorOccurred: function(error, errorString) {
            retryTimer.start();
        }

        Component.onCompleted: player.play()
    }

    VideoOutput {
        id: videoOutput
        anchors.fill: parent
        anchors.margins: 1
        fillMode: VideoOutput.PreserveAspectFit
    }

    Timer {
        id: retryTimer
        interval: 3000
        repeat: false
        onTriggered: {
            if (!player.hasVideo && root.streamUrl.toString().length > 0) {
                player.play();
            }
        }
    }
}
