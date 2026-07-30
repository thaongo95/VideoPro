import QtQuick
import QtQuick.Controls
Item{
    id: _root
    property int selectedIndex: -1
    property string color_: "#2f4f4f"
    ListView{
        id: listView
        anchors.fill: parent
        orientation: ListView.Vertical
        spacing: 10
        clip: true
        model: [{label: "Trim", sourcefile: "left_tools/CutVideo.qml"},
        {label: "Merge  \n  Video", sourcefile: "left_tools/MergeVideo.qml"},
        {label: "Gamma", sourcefile: ""},
        {label: "Smoothing", sourcefile: ""},
        {label: "Erode&Dilate", sourcefile: ""},
        {label: "Morphology", sourcefile: ""},
        {label: "ExtractLines", sourcefile: ""},
        {label: "Threshold", sourcefile: ""},
        {label: "InRange", sourcefile: ""},
        {label: "ColorDetect", sourcefile: ""},
        {label: "Contrast", sourcefile: ""},
        {label: "Temp-Matching", sourcefile: ""}]
        delegate: Rectangle{
            id: bt
            width: listView.width-10
            height: width
            radius: width/8
            anchors.horizontalCenter: parent.horizontalCenter
            color: index === _root.selectedIndex ? Qt.lighter(_root.color_, 1.5) : Qt.darker(_root.color_, 1.4)
            // Image{
            //     id: _icon
            //     anchors.left: parent.left
            //     anchors.right: parent.right
            //     anchors.horizontalCenter: parent.horizontalCenter
            //     height: parent.height*2/3
            //     width: height
            //     source: modelData.source
            // }
            Text{
                anchors.centerIn: parent
                text: modelData.label
                font.pixelSize: 14
                color: index === _root.selectedIndex ? Qt.darker(_root.color_, 1.4) : Qt.lighter(_root.color_, 1.5)
            }
            MouseArea{
                anchors.fill: parent
                onClicked: {
                    if (!btPopup.opened){
                        btPopup.open()
                        popupBg.color = "#80" + _root.color_.slice(1)
                        _root.selectedIndex = index
                    }
                    else {
                        btPopup.close()
                    }

                }
            }

            Popup{
                id: btPopup
                x: listView.width
                width: listView.width*5
                height: listView.width*1.5
                modal: false
                focus: true
                closePolicy: Popup.NoAutoClose
                background: Rectangle{
                    id: popupBg
                    anchors.fill: parent
                }
                Loader{
                    anchors.fill: parent
                    source: modelData.sourcefile
                }
                visible: index === _root.selectedIndex
            }
        }
    }
}
