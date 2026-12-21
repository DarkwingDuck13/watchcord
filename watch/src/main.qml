import QtQuick 2.0
import QtQuick.Controls 2.0
import org.asteroid.controls 2.0

Application {
    id: app
    visible: true
    width: 400
    height: 400

    Rectangle {
        anchors.fill: parent
        color: "#1a1a1a"
        radius: 200

        ListModel {
            id: messageModel
            ListElement { text: "Hello! Welcome to Watchcord." }
            ListElement { text: "Press hold-to-talk to start." }
            ListElement { text: "Listening..." }
            ListElement { text: "Processing audio..." }
            ListElement { text: "Message sent!" }
        }

        ListView {
            anchors.fill: parent
            anchors.margins: 20
            model: messageModel
            delegate: Text {
                text: modelData
                font.pixelSize: 16
                color: "white"
                padding: 5
            }
            clip: true
            highlightRangeStart: 0
            highlightRangeEnd: 4
            // Auto-scroll logic for the newest message
            onCountChanged: {
                currentIndex = count - 1
            }
        }
    }
}