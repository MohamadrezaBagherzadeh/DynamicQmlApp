import QtQuick

Rectangle {
    id: root
    property alias textValue: label.text
    property int velocity: 2
    width: 100
    height: 50
    color: "#4ab471"

    signal requestPause()
    signal requestResume()

    Text {
        id: label
        anchors.centerIn: parent
        text: "0"
        font.pointSize: 10
    }

    Timer {
        id: moveTimer
        interval: 16 // 60 FPS
        running: true
        repeat: true
        onTriggered: {
            root.x += velocity

            var window = root.Window
            if (!window) return

            var lefttSide = root.x
            var rightSide = root.x + root.width
            var centerItem = root.x + root.width/2

            if(rightSide >= window.width || lefttSide <= 0)
            {
                velocity = -velocity
            }

            if (centerItem >= window.width/2)
            {
                root.requestPause()
            }
            else
            {
                root.requestResume()
            }

        }
    }
}
