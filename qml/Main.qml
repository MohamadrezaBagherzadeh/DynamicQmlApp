import QtQuick
import QtQuick.Controls

ApplicationWindow {
    id: win
    width: 800
    height: 600
    visible: true
    title: "Dynamic QML Components"

    Rectangle {
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        width: parent.width/2
        height: parent.height
        color: "#4DFF0000"
    }

    Component.onCompleted: {
        for (var i=0; i<backend.generators.length; i++)
        {
            var gen = backend.generators[i]

            var frontConfig = backend.getFrontConfigById(gen.id)

            var component = Qt.createComponent("CustomBox.qml")
            if (component.status === Component.Ready)
            {
                var box = component.createObject(win, {
                                                     "x": frontConfig["x"],
                                                     "y": frontConfig["y"],
                                                     "color": frontConfig["color-hex"]
                                                 });

                (function(genRef, boxRef) {
                    genRef.valueChanged.connect(function(newVal) {
                        boxRef.textValue = genRef.id + ":" + newVal
                    })

                    boxRef.requestPause.connect(function() {
                        genRef.stop()
                    })

                    boxRef.requestResume.connect(function() {
                        genRef.start()
                    })

                    genRef.start()
                })(gen, box)

            }

        }
    }


}
