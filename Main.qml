import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import Video 1.0

ApplicationWindow {
    id: mainWindow
    width: 1920
    height: 1080
    visible: true
    title: "Video Pro"
    property string color_: "#2f4f4f"
    FileDialog {
        id: fileDialog
        title: "Select a video file"
        nameFilters: ["Video files (*.mp4 *.avi *.mkv *.mov)", "All files (*)"]
        onAccepted: {
            console.log("Selected file:", fileDialog.currentFile)
            VideoHandler.openVideo(fileDialog.currentFile)
        }
    }
    Rectangle{
        id: leftBar
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: _progress.top
        width: parent.width/20
        color: Qt.darker(mainWindow.color_, 1.5)
        LeftTools{
            anchors.fill: parent
        }
    }


    Rectangle{
        id: rightBar
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: _progress.top
        width: parent.width/20
        color: Qt.darker(mainWindow.color_, 1.5)
        RightTools{
            anchors.fill: parent
        }
    }
    function getRightToolsInput(value){
        rightPopup.open()
        rightBarBg.color = value
    }
    Popup{
        id: rightPopup
        x: parent.width-(rightBar.width+width)
        width: rightBar.width*4
        height: rightBar.height
        background: Rectangle{
            id: rightBarBg
            anchors.fill: parent
        }
    }
    Rectangle{
        id: _progress
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: parent.height/8
        color: mainWindow.color_
        Column {
            spacing: parent.height/8
            anchors.centerIn: parent
            Row {
                spacing: 10
                anchors.horizontalCenter: parent.horizontalCenter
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
                    width: _progress.width*4/5
                    onMoved: VideoHandler.seek(value)
                }
                Text {
                    text: VideoHandler.totalTime
                    color: "black"
                    font.pixelSize: 14
                }
            }
            Row {
                spacing: 10
                anchors.horizontalCenter: parent.horizontalCenter
                Button {
                    text: "Load Video"
                    onClicked: fileDialog.open()
                }

                Button {
                    text: "Stop"
                    onClicked: VideoHandler.pause()
                }
                Button {
                    text: "Start"
                    onClicked: VideoHandler.start()
                }
                Button {
                    text: "Record"
                    onClicked: VideoHandler.startRecord()
                }
                Button {
                    text: "End Record"
                    onClicked: VideoHandler.stopRecord()
                }
            }
        }

    }

    Rectangle{
        id: videoBg
        anchors.top: parent.top
        anchors.right: rightBar.left
        anchors.left: leftBar.right
        anchors.bottom: _progress.top
        color: "black"
        Image {
            id: videoFrame
            anchors.fill: parent
            fillMode: Image.PreserveAspectFit
            source: "image://video/frame"
            Connections {
                target: VideoHandler
                onFrameUpdated: videoFrame.source = "image://video/frame?" + Math.random()
                // add ?random to force refresh
            }
        }
    }



}
