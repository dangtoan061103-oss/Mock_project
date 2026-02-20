import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Rectangle {
    Layout.preferredWidth: 100
    Layout.fillHeight: true
    color: "#1e1e1e"

    property int currentTab: 0
    
    // Signal chuyển Tab
    signal tabSelected(int index)
    
    // [MỚI] Signal yêu cầu thoát app
    signal quitClicked()

    Rectangle { 
        anchors.right: parent.right
        width: 1
        height: parent.height
        color: "#333" 
    }

    ColumnLayout {
        anchors.top: parent.top
        anchors.bottom: parent.bottom // Neo cả dưới để Spacer hoạt động
        anchors.topMargin: 40
        anchors.bottomMargin: 20      // Cách lề dưới một chút
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 30

        // Component nút Menu thường
        component NavButton: Button {
            property string iconTxt
            property string labelTxt
            property int idx
            width: 80
            height: 80
            background: Rectangle {
                color: currentTab === idx ? "#ff4757" : "transparent"
                radius: 15
                Behavior on color { ColorAnimation { duration: 200 } }
            }
            contentItem: ColumnLayout {
                anchors.centerIn: parent
                spacing: 5
                Text { 
                    text: parent.parent.iconTxt
                    color: currentTab === idx ? "white" : "#888"
                    font.pixelSize: 32
                    Layout.alignment: Qt.AlignHCenter 
                }
                Text { 
                    text: parent.parent.labelTxt
                    color: currentTab === idx ? "white" : "#888"
                    font.pixelSize: 10
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter 
                }
            }
            onClicked: tabSelected(idx)
        }

        // --- CÁC TAB CHÍNH ---
        NavButton { 
            iconTxt: "💿"
            labelTxt: "PLAYER"
            idx: 0 
        }
        NavButton { 
            iconTxt: "📂"
            labelTxt: "PLAYLIST"
            idx: 1 
        }
        NavButton { 
            iconTxt: "🕒"
            labelTxt: "HISTORY"
            idx: 2 
        } 
        NavButton { 
            iconTxt: "🧠"
            labelTxt: "TOOLS"
            idx: 3 
        }

        // [MỚI] SPACER - Đẩy mọi thứ bên dưới xuống đáy
        Item {
            Layout.fillHeight: true
        }

        // [MỚI] NÚT EXIT SYSTEM
        Button {
            width: 80
            height: 80
            background: Rectangle {
                color: parent.down ? "#c0392b" : "#2d3436" // Màu xám, nhấn vào đỏ
                radius: 15
            }
            contentItem: ColumnLayout {
                anchors.centerIn: parent
                spacing: 5
                Text { 
                    text: "⏻" // Icon Nguồn
                    color: parent.parent.down ? "white" : "#e74c3c" // Icon màu đỏ
                    font.pixelSize: 32
                    Layout.alignment: Qt.AlignHCenter 
                }
                Text { 
                    text: "EXIT"
                    color: parent.parent.down ? "white" : "#e74c3c"
                    font.pixelSize: 10
                    font.bold: true
                    Layout.alignment: Qt.AlignHCenter 
                }
            }
            // Bắn tín hiệu thoát
            onClicked: quitDialog.open()
        }
    }
}