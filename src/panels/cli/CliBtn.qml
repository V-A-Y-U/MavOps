// CLI buttons: three green softkeys in the buttons panel.
import QtQuick

Panel {
    Flow {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        Repeater {
            model: 3

            Softkey {
                text: "CLI btn"
                textColor: "#03200E"
                fillColor: "#2BFF8A"
                hoverColor: "#7DFFB5"
                pressedColor: "#00D468"
            }
        }
    }
}
