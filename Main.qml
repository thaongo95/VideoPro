import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import Video 1.0

ApplicationWindow {
    width: 800
    height: 600
    visible: true
    title: "Video Pro"

    FileDialog {
        id: fileDialog
        title: "Select a video file"
        nameFilters: ["Video files (*.mp4 *.avi *.mkv *.mov)", "All files (*)"]
        onAccepted: {
            console.log("Selected file:", fileDialog.currentFile)
            VideoHandler.openVideo(fileDialog.currentFile)
            VideoHandler.start()
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 10

        Image {
            id: videoFrame
            width: 640
            height: 480
            fillMode: Image.PreserveAspectFit
            source: "image://video/frame"

            Connections {
                target: VideoHandler
                onFrameUpdated: videoFrame.source = "image://video/frame?" + Math.random()
                // add ?random to force refresh
            }
        }

        Button {
            text: "Load Video"
            onClicked: fileDialog.open()
        }

        Button {
            text: "Stop"
            onClicked: VideoHandler.stop()
        }
        Button {
            text: "Start"
            onClicked: VideoHandler.contourBox()
        }
        Column {
            width: 640
            spacing: 5
            Row {
                spacing: 10
                width: parent.width
                Text {
                    text: VideoHandler.currentTime
                    color: "black"
                    font.pixelSize: 14
                }
                Slider {
                    id: timeSlider
                    from: 0
                    to: 1
                    value: VideoHandler.progress
                    Layout.fillWidth: true
                    onMoved: VideoHandler.seek(value)
                }
                Text {
                    text: VideoHandler.totalTime
                    color: "black"
                    font.pixelSize: 14
                }
            }
        }
    }
}
