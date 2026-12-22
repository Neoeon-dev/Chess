import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts

Controls.ApplicationWindow {
    width: 800
    height: 600
    visible: true
    title: "Chess Engine"
    color: "#181818"

    // MVP

    Rectangle {
        width: parent.width
        height: parent.height
        color: Theme.background
        property int promotion : 6
        id: total

        

        ColumnLayout {
            anchors.fill: parent
            spacing: 20
            id: outer
            
            Rectangle {
                Layout.preferredWidth: parent.width/2
                Layout.preferredHeight: parent.height/5
                color: Theme.background


                Text {
                    text: "Chess"

                    color: Theme.text

                    anchors.verticalCenter : parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 20


                    font.family: "Montserrat"
                    font.pixelSize: parent.height/4
                    font.weight: Font.Medium
                }
            }

            RowLayout {
                Layout.fillWidth : true
                Layout.fillHeight: true
                spacing: 20
                Board {
                    Layout.preferredWidth: outer.height*3/4
                    Layout.preferredHeight: outer.height*3/4
                    width_: outer.height*3/4
                    height_: outer.height*3/4
                    id: board
                    promotion : total.promotion

                }

                ColumnLayout {
                    Layout.fillWidth : true
                    Layout.fillHeight: true
                    Text {
                        text: "AI Thinking: " + (backend.isThinking ? "Yes" : "No")
                        color: Theme.text
                        font.family: "Montserrat"
                        font.pixelSize: 20
                        font.weight: Font.Medium
                        Layout.preferredWidth : 200
                        Layout.preferredHeight : 60
                        
                    }  
                        RowLayout{
                            Layout.preferredWidth : 200
                            Layout.preferredHeight : 60
                            Button {
                                width: 40
                                height: 60
                                
                                text : "queen"
                                onClicked: {
                                    total.promotion = 4
                                }
                            }
                            Button {
                                width: 40
                                height: 60
                                
                                text : "knight"
                                onClicked: {
                                    total.promotion = 2
                                }
                            }
                            Button {
                                width: 40
                                height: 60
                                text : "bishop"
                                onClicked: {
                                    total.promotion = 3
                                }
                            }
                            Button {
                                width: 40
                                height: 60
                                text : "rook"
                                onClicked: {
                                    total.promotion = 1
                                }
                            }
                            Button {
                                width: 40
                                height: 60
                                text : "nill"
                                onClicked: {
                                    total.promotion = 6
                                }
                            }
                    }
                    Rectangle {
                        Layout.fillWidth : true
                        Layout.fillHeight: true

                        color: Theme.background

                        Button {
                            width: 200
                            height: 60
                            anchors.centerIn : parent
                            text: "New Game"

                            onClicked: {
                                board.pieces = "05070911130907050303030303030303000000000000000000000000000000000000000000000000000000000000000002020202020202020406081012080604"
                                console.log(backend.add(5, 10))
                            }
                        }
                    }
                }

            }
            
        }
    }
}