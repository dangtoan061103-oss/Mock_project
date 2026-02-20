import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    property var vm

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 20

        // --- 1. NÚT CHỨC NĂNG DUY NHẤT (RESTORE / BACK) ---
        // Nút này bấm 1 cái là nghe lại bài vừa xong, bấm tiếp là nghe bài trước đó nữa
        Button {
            Layout.fillWidth: true
            Layout.preferredHeight: 60
            
            // Vô hiệu hóa nếu history trống
            enabled: vm.historyModel.count > 0 
            
            background: Rectangle {
                // Đổi màu xám nếu không còn gì để restore
                color: parent.enabled ? (parent.down ? "#d63031" : "#ff4757") : "#444" 
                radius: 10
            }

            contentItem: Item {
                anchors.fill: parent
                
                // Icon đồng hồ cát hoặc quay lại
                Text { 
                    text: "⏮" 
                    color: parent.enabled ? "white" : "#888"
                    font.pixelSize: 24 
                    anchors.left: parent.left
                    anchors.leftMargin: 20 // Cách lề trái 20px
                    anchors.verticalCenter: parent.verticalCenter
                }
                
                ColumnLayout {
                    anchors.centerIn: parent // Đứng giữa nút
                    spacing: 2                    
                    Text { 
                        text: "RESTORE LAST PLAYED"
                        color: parent.enabled ? "white" : "#888"
                        font.bold: true
                        font.pixelSize: 16 
                        anchors.horizontalCenter: parent.horizontalCenter // Căn giữa trong Column                    
                    }
                    // Hiển thị tên bài sẽ được restore tiếp theo (User sẽ biết mình sắp nghe gì)
                    Text {
                        text: vm.historyModel.count > 0 ? 
                              "(Next: " + vm.historyModel.get(0).title + ")" : 
                              "(History Empty)"
                        color: parent.enabled ? "#ffd32a" : "#666" // Màu vàng nổi bật
                        font.pixelSize: 12
                        anchors.horizontalCenter: parent.horizontalCenter // Căn giữa trong Column                    
                    }
                }
            }
            // GỌI HÀM RESTORE TỪ VM
            onClicked: vm.restoreLastSong()
        }

        // --- 2. DANH SÁCH LỊCH SỬ (CHỈ HIỂN THỊ) ---
        // Không còn nút bấm trên từng dòng nữa
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#1e1e1e"
            radius: 10
            clip: true // Cắt nội dung tràn ra ngoài

            ListView {
                id: historyList
                anchors.fill: parent
                model: vm.historyModel // Link tới model trong VM
                spacing: 1

                // HIỆU ỨNG KHI XÓA (POP)
                // Khi bài trên cùng bị xóa, nó mờ đi và danh sách trượt lên
                remove: Transition {
                    ParallelAnimation {
                        NumberAnimation { property: "opacity"; to: 0; duration: 300 }
                        NumberAnimation { property: "x"; to: -100; duration: 300 } // Bay sang trái
                    }
                }
                // Các bài bên dưới trượt lên lấp chỗ trống
                displaced: Transition {
                    NumberAnimation { properties: "y"; duration: 300; easing.type: Easing.OutQuad }
                }

                delegate: Rectangle {
                    width: ListView.view.width
                    height: 50
                    color: "transparent" // Trong suốt để thấy nền của cha

                    // Hiệu ứng hover chuột
                    Rectangle {
                        anchors.fill: parent
                        color: "#333"
                        opacity: 0
                        
                        MouseArea {
                            anchors.fill: parent
                            hoverEnabled: true
                            onEntered: parent.opacity = 0.5
                            onExited: parent.opacity = 0
                        }
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 20
                        anchors.rightMargin: 20
                        
                        // Icon đồng hồ
                        Text { text: "🕒"; color: "#666" }

                        // Tên bài hát
                        Text { 
                            text: model.title 
                            color: "#aaa" // Màu xám (để thể hiện là quá khứ)
                            font.pixelSize: 16
                            Layout.fillWidth: true 
                        }

                        // Nghệ sĩ
                        Text { 
                            text: model.artist 
                            color: "#666"
                            font.pixelSize: 14 
                            Layout.preferredWidth: 100
                        }

                        // Thời gian nghe
                        Text { 
                            text: model.time 
                            color: "#444"
                            font.pixelSize: 12 
                        }
                    }
                    
                    // Đường kẻ mờ ngăn cách
                    Rectangle {
                        width: parent.width - 40
                        height: 1
                        color: "#333"
                        anchors.bottom: parent.bottom
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                }
            }
            
            // Text thông báo khi trống
            Text {
                anchors.centerIn: parent
                text: "No history available"
                color: "#444"
                visible: vm.historyModel.count === 0
            }
        }
    }
}