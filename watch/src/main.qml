import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
    width: 180
    height: 240
    visible: true
    title: "Discord"

    ColumnLayout {
        anchors.fill: parent
        spacing: 5

        Text {
            text: "Watchcord"
            font.bold: true
            Layout.alignment: Qt.AlignHCenter
        }

        ListView {
            id: messageList
            Layout.fillHeight: true
            Layout.fillWidth: true
            model: 0 // Will be updated by bridge logic
            delegate: Text {
                text: modelData
                wrapMode: Text.WordWrap
                width: parent.width - 10
            }
        }
    }
}