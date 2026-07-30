import QtQuick
import QtQuick.Controls 2.15
import Video 1.0
Rectangle {
    id: _root
    anchors.fill: parent
    color: "transparent"

    property int currentState: 0
    property int currentLib: 0

    property var _frame: ["10", "100"]
    property var _time: ["00:01", "00:20"]
    property var _ratio: [0.1, 0.9]
    property string _name: "output.mp4"

    ComboBox {
        id: shapeSelector
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 10
        width: parent.width/2-10
        model: [
            { text: "Ratio" },
            { text: "Time"},
            { text: "Frame" }
        ]
        textRole: "text"
        onActivated: (index)=>{
                         _root.currentState=index
                     }
    }
    ComboBox {
        id: libSelected
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.margins: 10
        width: parent.width/2-10
        model: [
            { text: "Ffmpeg", value: 1 },
            { text: "Opencv", value: 2 },
            { text: "Gstreamer", value: 3 }
        ]
        textRole: "text"
        onActivated: (index)=>{
                         _root.currentLib=index
                     }
    }
    Rectangle{
        id: frameInput
        visible: _root.currentState === 2
        anchors.top:  shapeSelector.bottom
        anchors.left: parent.left
        anchors.margins: 2
        width: parent.width-20
        height: parent.height/4
        color: "transparent"
        ListView{
            id: listView
            orientation: ListView.Horizontal
            anchors.fill: parent
            spacing: 10
            model: [{name: "Start:"},
                    {name: "End:"},]
            delegate: Rectangle{
                width: (listView.width-10)/2
                height: listView.height
                color: "transparent"
                Row{
                    anchors.fill: parent
                    spacing: 10
                    Label{
                        width: parent.width/3-5
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.name
                        color: "white"
                    }
                    TextField{
                        anchors.verticalCenter: parent.verticalCenter
                        width: parent.width*2/3
                        text: _root._frame[index]

                        onTextChanged:{
                            _root._frame[index] = text

                        }
                    }
                }
            }
        }
    }


    Rectangle{
        id: timeInput
        visible: _root.currentState === 1
        anchors.top:  shapeSelector.bottom
        anchors.left: parent.left
        anchors.margins: 2
        width: parent.width-20
        height: parent.height/4
        color: "transparent"
        ListView{
            id: listView2
            orientation: ListView.Horizontal
            anchors.fill: parent
            spacing: 10
            model: [{name: "Start:"},
                    {name: "End:"},]
            delegate: Rectangle{
                width: (listView.width-10)/2
                height: listView2.height
                color: "transparent"
                Row{
                    anchors.fill: parent
                    spacing: 10
                    Label{
                        width: parent.width/3-5
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.name
                        color: "white"
                    }
                    TextField{
                        anchors.verticalCenter: parent.verticalCenter
                        width: parent.width*2/3
                        text: _root._time[index]

                        //inputMethodHints: Qt.ImhDigitsOnly
                        onTextChanged: {
                            _root._time[index] = text
                        }
                    }
                }
            }
        }
    }
    Rectangle{
        id: ratioInput
        visible: _root.currentState === 0
        anchors.top:  shapeSelector.bottom
        anchors.left: parent.left
        anchors.margins: 2
        width: parent.width-20
        height: parent.height/4
        color: "transparent"

        RangeSlider {
            id: ratioRange
            from: 0
            to: 1
            stepSize: 0.01
            first.value: 0.2
            second.value: 0.8
            anchors.fill: parent
            width: parent.width
            first.onValueChanged: {
                VideoHandler.getFrameAt(first.value)
                //_root._ratio[0] = first.value
                //console.log("First:", first.value)
            }


            second.onValueChanged: {
                VideoHandler.getFrameAt(second.value)
                //_root._ratio[1] = second.value
                console.log("Second:", second.value)
            }
        }
    }
    Rectangle{
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.margins: 10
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
    Button{
        visible: _root.currentState ===0
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 10
        width: parent.width/3
        text: "Result"
        onClicked: {
            if (_root.currentLib===1){
                VideoHandler.cutFrame(parseInt(_root._frame[0]), parseInt(_root._frame[1]), _root._name)
            }
            else if (_root.currentLib===0){
                VideoHandler.cutFrameFfmpeg(parseInt(_root._frame[0]), parseInt(_root._frame[1]), _root._name)
            }
        }
    }
    Button{
        visible: _root.currentState ===1
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 10
        width: parent.width/3
        text: "Result"
        onClicked:{
            if (_root.currentLib===1){
                VideoHandler.cutTime(_root._time[0], _root._time[1], _root._name)
            }
            else if (_root.currentLib===0){
                VideoHandler.cutTimeFfmpeg(_root._time[0], _root._time[1], _root._name)
            }
        }
    }
    Button{
        visible: _root.currentState ===2
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 10
        width: parent.width/3
        text: "Result"
        onClicked:{
            if (_root.currentLib===1){
                VideoHandler.cutRatio(_ratio[0], _ratio[1], _root._name)
            }
            else if (_root.currentLib===0){
                VideoHandler.cutRatioFfmpeg(_ratio[0], _ratio[1], _root._name)
            }
        }
    }
}
