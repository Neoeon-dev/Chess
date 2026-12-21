import QtQuick

Rectangle {
    implicitHeight: 40
    implicitWidth: 80

    property string text : "Click Me"

    signal clicked()

    radius: 6

    color: mouse.pressed ? Qt.darker(Theme.accent, 1.3)
         : mouse.containsMouse ? Qt.lighter(Theme.accent, 1.1)
         : Theme.accent

    Text {
        text: parent.text
        color: Theme.text

        anchors.centerIn : parent


        font.family: "Montserrat"
        font.pixelSize: parent.height/3
        font.weight: Font.Medium
    }

    MouseArea {
        id: mouse

        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor

        onClicked: {
            parent.clicked()
            console.log("Starting new game")
        }

    }

    Behavior on color {
        ColorAnimation {
            duration: 120
        }
    }

    
}