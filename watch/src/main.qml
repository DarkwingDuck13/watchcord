import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Application {
    id: root
    visible: true
    width: 400
    height: 400

    ListView {
        id: messageList
        anchors.fill: parent
        anchors.margins: 20
        model: ListModel {
            ListElement { text: "Message 1" }
            ListElement { text: "Message 2" }
            ListElement { text: "Message 3" }
            ListElement { text: "Message 4" }
            ListElement { text: "Message 5" }
        }
        delegate: Text {
            text: model.text
            padding: 10
            horizontalAlignment: Text.AlignHCenter
        }
        clip: true
        currentIndex: messageList.count - 1
    }
}
""",repo:
