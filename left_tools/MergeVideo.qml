import QtQuick
import QtQuick.Controls 2.15
import Video 1.0
import QtQuick.Dialogs


Rectangle {
    id: _root
    anchors.fill: parent
    color: "transparent"
    property var videoPaths: []
    property string _name: "output.mp4"
    Button {
        id: openBt
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: 5
        width: parent.width/3
        height: parent.height/5
        text: "Select Videos"
        onClicked: fileDialog.open()
    }
    Button {
        id: resultBt
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 5
        width: parent.width/3
        height: parent.height/5
        background: Rectangle{
            anchors.fill: parent
            color: "white"
            Rectangle{
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                width: parent.width*VideoHandler.mergeVideoProgress
                color: "green"
            }

        }

        text: getText(VideoHandler.mergeVideoProgress)
        onClicked:{
            //if (resultBt.text === "Done")
            VideoHandler.startMergeVideos(_root.videoPaths, _root._name)
        }
    }
    Rectangle{
        anchors.top: openBt.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: resultBt.top
        anchors.margins: 5
        color: "#80000000"
        Label {
            id: fileLabel
            anchors.fill: parent
            wrapMode: Text.Wrap
            text: "No files selected"
            color: "white"
        }
    }
    function getText(value){
        if (value ===0) return "Result"
        else if (value ===1) return "Done"
        else return "Processing"
    }
    Rectangle{
        id: nameInput
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.margins: 5
        width: parent.width/2
        height: parent.height/5
        color: "transparent"
        Row{
            anchors.fill: parent
            spacing: 10
            Label{
                width: parent.width/3-5
                anchors.verticalCenter: parent.verticalCenter
                text: "Name:"
                color: "white"
            }
            TextField{
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width*2/3
                text: _root._name

                onTextChanged:{
                    _root._name = text
                }
            }
        }
    }



    FileDialog {
        id: fileDialog
        title: "Select Multiple Video Files"
        nameFilters: ["Video files (*.mp4 *.avi *.mov *.mkv)"]
        //multiple: true
        fileMode: FileDialog.OpenFiles
        onAccepted: {
            let names = selectedFiles.map(f => {
                    return f.toString().split('/').pop() // take the filename only
                })
            fileLabel.text = names.join(" -> ")
            let paths = selectedFiles.map(f => {
                    return f.toString().substring(7) // take the filename only
                })
            console.log(paths)
            for (var i=0; i< paths.length;++i){
                _root.videoPaths.push(paths[i])
            }
            VideoHandler.setVideoProgress(0.0)

        }
    }
}
