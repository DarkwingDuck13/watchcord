import QtQuick 2.0
import QtQuick.Controls 2.0
import org.asteroid.controls 1.0

Application {
    id: app
    visible: true
    width: 400
    height: 400

    // Using the Application background instead of a fixed Rectangle
    ListView {
        anchors.fill: parent
        anchors.margins: 20
        model: messageModel
        delegate: Text {
            text: model.msg
            font.pixelSize: 16
            color: "white"
            padding: 5
            width: ListView.view.width
            wrapMode: Text.WordWrap
        }
        clip: true
        highlightRangeStart: 0
        highlightRangeEnd: 4
        // Auto-scroll logic for the newest message
        onCountChanged: {
            positionViewAtEnd()
        }
    }

    ListModel {
        id: messageModel
        ListElement { msg: "Hello! Welcome to Watchcord." }
        ListElement { msg: "Press hold-to-talk to start." }
        ListElement { msg: "Listening..." }
        ListElement { msg: "Processing audio..." }
        ListElement { msg: "Message sent!" }
    }
}