import QtQuick



// Board

Rectangle {

    property int width_ : 400
    property int height_ : 400
    property string pieces: backend.boardState
    property bool firstClicked : false
    property int fromRow : -1
    property int fromCol : -1
    property int promotion: 0
    property string prevPiece: ""

    id: board

    width: width_
    height : height_
    color: Theme.surface

    border.color : Theme.border

    function setPiece(index: int, code: string): void {
        board.pieces = board.pieces.slice(0, 2 * index)
                    + code
                    + board.pieces.slice(2 * index + 2)
    }

    function movePiece(fromRow: int, fromCol: int, toRow: int, toCol: int): void{
        const ind1 = 8 * fromRow + fromCol
        const ind2 = 8 * toRow + toCol

        if (ind1 === ind2)
            return

        const piece = board.pieces.slice(2 * ind1, 2 * ind1 + 2)

        if (piece === "00" || piece === "01" || piece === "14")
            return

        setPiece(ind1, "00")
        setPiece(ind2, piece)
    }

    Grid {
        anchors.centerIn: parent
        columns: 8
        rows: 8
        spacing: 0

        Repeater {
            model : 64

            Box {
                required property int index
                index_: index
                squareSize: board.width/8
                piece : {
                    switch(board.pieces.slice(2 * index, 2 * index + 2)) {
                        case "00": return ""
                        case "01": return ""
                        case "02": return "wp"
                        case "03": return "bp"
                        case "04": return "wr"
                        case "05": return "br"
                        case "06": return "wn"
                        case "07": return "bn"
                        case "08": return "wb"
                        case "09": return "bb"
                        case "10": return "wq"
                        case "11": return "bq"
                        case "12": return "wk"
                        case "13": return "bk"
                        case "14": return ""
                        default : return ""
                    }
                }

                function isSameType(piece1 : string) : bool{
                    if (piece1.slice(0, 1) === piece.slice(0, 1)) {
                        return true
                    }
                    return false
                }

                enabled: !backend.isThinking

                onClicked: {
                    const row = Math.floor(index/8)
                    const col = index%8
                    console.log("row: " + row + " col: " + col + "\n")
                    if (!board.firstClicked && piece !== "") {
                        board.fromRow = row
                        board.fromCol = col
                        board.firstClicked = true
                        board.prevPiece = piece
                    } else {
                        let from = board.fromRow * 8 + board.fromCol
                        let to = row * 8 + col

                        if((from !== to) && !isSameType(board.prevPiece)){
                            prevPiece = ""
                            backend.moveStuff(from, to, board.promotion, true)

                            board.firstClicked = false
                        }
                        else{
                            prevPiece = piece
                            board.fromCol = col
                            board.fromRow = row
                        }
                    }
                }
            }
        }
    }
}