import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    // Biến nhận Backend
    property var vm 
    property int mockDuration: 300 // Giả sử bài hát dài 300 giây (5 phút)
    property int mockPosition: 0   // Vị trí hiện tại (bắt đầu từ 0)
    // --- ĐỊNH NGHĨA COMPONENT CHỮ CHẠY TẠI CHỖ ---
    component MarqueeText : Item {
        property string textContent
        property int textSize: 16
        property color textColor: "white"
        property bool textBold: false
        property int speed: 40 // Tốc độ chạy (ms per pixel)

        clip: true // Cắt phần chữ tràn ra ngoài
        height: textSize * 1.5 // Chiều cao tự động theo font

        Row {
            id: container
            spacing: 50 // Khoảng cách giữa 2 lần lặp

            // Animation chạy vô tận
            NumberAnimation on x {
                from: 0
                to: -(txtMain.width + 150 ) // Chạy hết chữ + khoảng cách
                duration: (txtMain.width + 50) * speed
                loops: Animation.Infinite
                running: true
            }

            // Text chính
            Text { 
                id: txtMain
                text: textContent
                color: textColor
                font.pixelSize: textSize
                font.bold: textBold
            }

            // Text phụ (để tạo hiệu ứng nối đuôi liên tục)
            Text { 
                text: textContent
                color: textColor
                font.pixelSize: textSize
                font.bold: textBold
            }
        }
    }

    function formatTime(seconds) {
        var m = Math.floor(seconds / 60)
        var s = Math.floor(seconds % 60)
        return (m < 10 ? "0" + m : m) + ":" + (s < 10 ? "0" + s : s)
    }

    RowLayout {
        anchors.centerIn: parent
        anchors.verticalCenterOffset: -20
        spacing: 60
        
        // --- ẢNH BÌA ---
        Rectangle {
            width: 320
            height: 320
            radius: 20
            color: "#2c3e50"
            
            Gradient { 
                GradientStop { position: 0.0; color: "#ff6b6b" }
                GradientStop { position: 1.0; color: "#5f27cd" } 
            }
            
            Text { 
                anchors.centerIn: parent
                text: "🎵"
                font.pixelSize: 100 
            }
        }

        // --- CỤM ĐIỀU KHIỂN ---
        ColumnLayout {
            spacing: 25
            Layout.preferredWidth: 400
            
            ColumnLayout {
                spacing: 5
                Layout.fillWidth: true
                
                // [SỬ DỤNG] Chữ chạy cho Tên Bài Hát
                MarqueeText {
                    Layout.fillWidth: true
                    textContent: vm.trackTitle
                    textSize: 36
                    textBold: true
                    textColor: "white"
                }

                // [SỬ DỤNG] Chữ chạy cho Tên Ca Sĩ
                MarqueeText {
                    Layout.fillWidth: true
                    textContent: vm.trackArtist
                    textSize: 24
                    textColor: "#ff4757"
                }
            }

            // --- SLIDER (LOGIC KÉO THẢ THỦ CÔNG) ---
            Slider {
                id: timeSlider
                Layout.fillWidth: true
                z: 10 // Nổi lên trên cùng

                from: 0
                to: mockDuration // Max 300s
                value: mockPosition // Vị trí hiện tại

                // LOGIC KÉO THẢ (QUAN TRỌNG)
                onMoved: {
                    // Khi kéo thì cập nhật ngay vị trí hiển thị
                    mockPosition = value
                }

                // --- PHẦN 1: BACKGROUND (NỀN) ---
                background: Rectangle {
                    x: timeSlider.leftPadding
                    y: timeSlider.topPadding + timeSlider.availableHeight / 2 - height / 2
                
                    width: timeSlider.availableWidth
                    height: 6
                    radius: 3
                    color: "#333" // Màu nền xám tối

                    // Thanh màu đỏ đã chạy
                    Rectangle {
                        width: timeSlider.visualPosition * parent.width
                        height: parent.height
                        color: "#ff4757" // Màu đỏ chủ đạo
                        radius: 3
                    }
                }

                // --- PHẦN 2: HANDLE (NÚT KÉO) - TÁCH RA KHỎI BACKGROUND ---
                handle: Rectangle {
                    // Công thức tính tọa độ chuẩn của Slider
                    x: timeSlider.leftPadding + timeSlider.visualPosition * (timeSlider.availableWidth - width)
                    y: timeSlider.topPadding + timeSlider.availableHeight / 2 - height / 2
                    
                    implicitWidth: 24
                    implicitHeight: 24
                    radius: 12
                    color: "white"
                    border.color: "#ff4757"
                    border.width: 1
                
                    // Hiệu ứng phóng to khi nhấn
                    scale: timeSlider.pressed ? 1.3 : 1.0
                    Behavior on scale { NumberAnimation { duration: 100 } }
                }
            }

            // --- KẾT NỐI SLIDER ---
            // Connections {
            //     target: vm
            //     function onPositionChanged() {
            //         if (!timeSlider.pressed) {
            //             timeSlider.value = vm.position
            //         }
            //     }
            // }

            // --- THỜI GIAN ---
            RowLayout { 
                Layout.fillWidth: true
                Text { 
                    text: formatTime(timeSlider.value)
                    color: "#888" 
                }
                Item { Layout.fillWidth: true }
                Text { 
                    text: formatTime(vm.duration)
                    color: "#888" 
                } 
            }

            // --- CÁC NÚT BẤM ---
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 20
                
                RoundButton { 
                    text: "🔀"
                    width: 50
                    height: 50
                    background: Rectangle { 
                        radius: 25
                        color: vm.isShuffle ? "#ff4757" : "#222" 
                    }
                    contentItem: Text { 
                        text: parent.text
                        color: "white"
                        anchors.centerIn: parent 
                    }
                    onClicked: vm.toggleShuffle() 
                }

                RoundButton { 
                    text: "⏮"
                    width: 60
                    height: 60
                    onClicked: vm.prev() 
                }

                RoundButton { 
                    text: vm.isPlaying ? "⏸" : "▶"
                    width: 90
                    height: 90
                    background: Rectangle { 
                        radius: 45
                        color: "#ff4757" 
                    }
                    contentItem: Text { 
                        text: parent.text
                        color: "white"
                        font.pixelSize: 40
                        anchors.centerIn: parent 
                    }
                    onClicked: vm.playPause() 
                }

                RoundButton { 
                    text: "⏭"
                    width: 60
                    height: 60
                    onClicked: vm.next() 
                }

                RoundButton { 
                    text: "♾️"
                    width: 50
                    height: 50
                    background: Rectangle { 
                        radius: 25
                        color: vm.isAutoPlay ? "#ff4757" : "#222" 
                    }
                    contentItem: Text { 
                        text: parent.text
                        color: "white"
                        anchors.centerIn: parent 
                    }
                    onClicked: vm.toggleAutoPlay() 
                }

            }
        }
    }
   Rectangle {
    id: volumePanel
    // Neo vị trí khung tổng thể
    anchors.right: parent.right
    anchors.top: parent.top
    anchors.rightMargin: 30
    anchors.topMargin: 30

    // Kích thước khung (Capsule)
    width: 260 
    height: 50
    
    color: "#2a2a2a"
    radius: 25       // Bo tròn 50/2 = 25 là tròn tuyệt đối
    border.color: "#444"
    border.width: 1

    RowLayout {
        // QUAN TRỌNG: Fill đầy khung cha để căn chỉnh dễ hơn
        anchors.fill: parent
        
        // Cách lề trái phải 20px để tránh đè vào phần bo tròn
        anchors.leftMargin: 20  
        anchors.rightMargin: 20
        spacing: 15 // Khoảng cách giữa các icon/slider

        // 1. Icon Loa
        Text {
            text: vm.volume === 0 ? "🔇" : (vm.volume < 50 ? "🔉" : "🔊")
            font.pixelSize: 22 // Giảm nhẹ size để cân đối với height 50
            color: vm.volume === 0 ? "#ff5555" : "white"
            
            // Căn giữa theo chiều dọc
            Layout.alignment: Qt.AlignVCenter 

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: vm.setVolume(vm.volume > 0 ? 0 : 50)
            }
        }

        // 2. Slider
        Slider {
            id: volSlider
            Layout.fillWidth: true       // Chiếm hết khoảng trống giữa
            Layout.alignment: Qt.AlignVCenter // Căn giữa theo chiều dọc
            
            from: 0
            to: 100
            stepSize: 1
            value: vm.volume
            onMoved: vm.setVolume(value)

            // Background (Thanh trượt)
            background: Rectangle {
                x: volSlider.leftPadding
                // Công thức căn giữa chính xác:
                y: volSlider.topPadding + volSlider.availableHeight / 2 - height / 2
                
                implicitHeight: 4      // Mảnh lại (4px) nhìn tinh tế hơn
                width: volSlider.availableWidth
                height: implicitHeight
                radius: 2
                color: "#444"

                Rectangle {
                    width: volSlider.visualPosition * parent.width
                    height: parent.height
                    color: "#00d2d3"
                    radius: 2
                }
            }

            // Handle (Nút kéo)
            handle: Rectangle {
                x: volSlider.leftPadding + volSlider.visualPosition * (volSlider.availableWidth - width)
                y: volSlider.topPadding + volSlider.availableHeight / 2 - height / 2
                
                implicitWidth: 18      // Kích thước 18x18 là vừa đẹp trong khung 50
                implicitHeight: 18
                radius: 9              // Bo tròn
                color: "white"
                border.color: "#00d2d3"
                border.width: 2
            }
        }

        // 3. Text %
        Text {
            text: Math.round(vm.volume) // Bỏ dấu % nếu muốn tối giản, hoặc thêm lại tùy bạn
            color: "#00d2d3"
            font.bold: true
            font.pixelSize: 14
            
            // Cố định chiều rộng để số nhảy (9 -> 100) không làm giật khung
            Layout.preferredWidth: 25 
            horizontalAlignment: Text.AlignRight
            
            // Căn giữa theo chiều dọc
            Layout.alignment: Qt.AlignVCenter 
        }
    }
}
    // --- THANH UP NEXT ---
    Rectangle {
        width: 380
        height: 60
        anchors.bottom: parent.bottom
        // anchors.left: parent.left
        // anchors.right: parent.right
        // anchors.margins: 20
        anchors.bottomMargin: 20            // Cách đáy 20px
        anchors.horizontalCenter: parent.horizontalCenter
        color: "#222"
        radius: 30
        border.color: "#333"
        
        MouseArea { 
            anchors.fill: parent
            onClicked: vm.next() 
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 25
            anchors.rightMargin: 25
            spacing: 15
            
            Text { 
                text: "UP NEXT"
                color: "#888"
                font.bold: true
                font.pixelSize: 12 
            }
            
            Rectangle { 
                width: 1
                height: 20
                color: "#444" 
            }
            
            // [SỬ DỤNG] Chữ chạy cho Bài Tiếp Theo
            MarqueeText {
                Layout.fillWidth: true
                textContent: vm.nextTitle + " • " + vm.nextArtist
                textSize: 14
                textBold: true
                textColor: "white"
                speed: 60 // Chạy chậm hơn chút
            }
        }
    }
}