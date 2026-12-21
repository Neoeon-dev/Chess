import QtQuick

// Square box with properties

Rectangle{
    required property int index_

    property int squareSize : 50
    property bool firstClicked : false
    property bool secondClicked : false
    id: box

    readonly property int row: Math.floor(index_ / 8)
    readonly property int col: index_ % 8

    property string piece : ""

    width: squareSize
    height: squareSize

    signal clicked()

    color: ((row + col)%2 == 0) ? Theme.white : Theme.black

    property bool isWhite: true

    Image {
        anchors.fill: parent

        source: piece === "" ? "" :
            "qrc:/qt/qml/ChessUI/chess_pieces/pieces/cburnett/" + piece + ".svg"

        sourceSize.width: width
        sourceSize.height: height

        fillMode: Image.PreserveAspectFit
        smooth: true
    }

    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor

        onClicked: box.clicked()
    }

}