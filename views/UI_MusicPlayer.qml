import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    id: rootWindow
    visible: true
    width: 1024; height: 600
    minimumWidth: 1024; minimumHeight: 600; maximumWidth: 1024; maximumHeight: 600
    title: "IVI Music Player Pro"
    color: "#000000"
    flags: Qt.Window | Qt.WindowMinimizeButtonHint | Qt.WindowCloseButtonHint

    // --- MOCK BACKEND ---
    property var musicVM: QtObject {
        // [MỚI] 1. Khai báo tín hiệu thông báo
        signal showMessage(string msg)

        // Các thuộc tính cũ
        property string trackTitle: "Hotel California"
        property string trackArtist: "Eagles"
        property int duration: 320
        property int position: 120
        property bool isPlaying: false
        property bool isShuffle: false
        property bool isAutoPlay: false
        property string nextTitle: "Bohemian Rhapsody"
        property string nextArtist: "Queen"
        property int volume: 50
        property real playbackRate: 1.0
        property var historyModel: ListModel {
            Component.onCompleted: {
                append({title: "Yesterday", artist: "The Beatles", time: "10:00 AM"})
                append({title: "Memories", artist: "Maroon 5", time: "09:45 AM"})
                append({title: "Past Lives", artist: "BØRNS", time: "09:30 AM"})
            }
        }
        function cyclePlaybackRate() {
            if (playbackRate === 1.0) {
                playbackRate = 2.0
            } else {
                playbackRate = 1.0
            }
            
            // Hiện thông báo
            showMessage("⏩ Speed set to: " + playbackRate + "x")
            console.log("CMD: Set Speed -> " + playbackRate)
        }
            // 2. [MỚI] HÀM KHÔI PHỤC BÀI GẦN NHẤT (POP)
        function restoreLastSong() {
            if (historyModel.count > 0) {
                // Lấy bài mới nhất (ở vị trí đầu tiên - index 0)
                var lastSong = historyModel.get(0);
                
                // Giả lập phát nhạc
                console.log("Restoring: " + lastSong.title);
                
                // Hiện thông báo
                showMessage("⏮ Restored: " + lastSong.title);
                
                // XÓA KHỎI HISTORY (Vì đã lấy ra nghe rồi)
                historyModel.remove(0);
            } else {
                showMessage("⚠️ History is empty!");
            }
        }

        // [SỬA] Các hàm logic sẽ phát tín hiệu showMessage
        function playPause() { 
            isPlaying = !isPlaying; 
            // Không cần thông báo cái này vì nút đổi icon rồi, nhưng nếu thích thì uncomment:
            // showMessage(isPlaying ? "▶ Resumed" : "⏸ Paused") 
        }

        function toggleShuffle() { 
            isShuffle = !isShuffle;
            console.log("CMD: Shuffle " + isShuffle)
            // [MỚI] Phát thông báo
            showMessage(isShuffle ? "🔀 Shuffle Mode: ON" : "🔀 Shuffle Mode: OFF")
        }

        function toggleAutoPlay() { 
            isAutoPlay = !isAutoPlay;
            console.log("CMD: AutoPlay " + isAutoPlay)
            showMessage(isAutoPlay ? "♾️ AutoPlay: ON" : "♾️ AutoPlay: OFF")
        }

        function createSmartMix(seed, size) { 
            console.log("CMD: SmartMix | Seed: " + seed + " Size: " + size)
            // [MỚI] Giả lập xử lý 1 chút rồi báo thành công
            showMessage("✨ Smart Mix Generated Successfully!")
        }
        
        // Hàm xóa bài hát (dùng cho PlaylistView)
        function removeSong(id) { 
             console.log("CMD: Remove ID -> " + id)
             showMessage("🗑️ Removed from Playlist")
        }
        
        function addAlbum(name) { showMessage("💿 Album Added: " + name) }

        // Các hàm khác giữ nguyên (next, prev, search...)
        function next() { console.log("CMD: Next") }
        function prev() { console.log("CMD: Prev") }
        function search(text) { console.log("Search: " + text) }
        function playByID(id) { console.log("PlayID: " + id) }
        function removePriority(id) { showMessage("⚡ Removed from Priority") }
        function setVolume(val) { volume = val }
    }

    // ... (Phần Layout Sidebar và Content giữ nguyên như cũ) ...
    property int currentTab: 0
    property var tabTitles: ["NOW PLAYING", "MY PLAYLIST", "RECENT HISTORY", "SMART TOOLS"]

    RowLayout {
        anchors.fill: parent
        spacing: 0
        // ... (Code Sidebar cũ) ...
        SideBar {
             currentTab: rootWindow.currentTab
             onTabSelected: rootWindow.currentTab = index
             onQuitClicked: Qt.quit()
        }
        // ... (Code Content Area cũ) ...
        Rectangle {
            Layout.fillWidth: true; Layout.fillHeight: true; color: "#121212"; clip: true
            ColumnLayout {
                anchors.fill: parent; spacing: 0
                HeaderBar { currentTab: rootWindow.currentTab; tabTitles: rootWindow.tabTitles }
                StackLayout {
                    Layout.fillWidth: true; Layout.fillHeight: true; currentIndex: rootWindow.currentTab
                    PlayerView   { vm: rootWindow.musicVM }
                    PlaylistView { vm: rootWindow.musicVM } // Đảm bảo PlaylistView dùng đúng vm
                    HistoryView  { vm: rootWindow.musicVM }
                    ToolsView    { vm: rootWindow.musicVM }
                }
            }
        }
    }

    // --- [MỚI] 2. COMPONENT TOAST (ĐÈ LÊN TẤT CẢ) ---
    // Đặt ở cuối cùng của ApplicationWindow để nó có Z-index cao nhất
    
    // Kết nối tín hiệu từ VM vào Toast UI
    Connections {
        target: rootWindow.musicVM
        function onShowMessage(msg) {
            toastPopup.show(msg)
        }
    }

    Rectangle {
        id: toastPopup
        property alias text: msgText.text
        
        // Hàm kích hoạt
        function show(msg) {
            text = msg
            anim.restart()
        }

        width: msgText.implicitWidth + 60
        height: 50
        radius: 25
        color: "#CC1e1e1e" // Màu tối trong suốt
        border.color: "#444"
        border.width: 1

        // Căn giữa phía dưới màn hình
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 50
        anchors.horizontalCenter: parent.horizontalCenter
        
        opacity: 0
        visible: opacity > 0

        Row {
            anchors.centerIn: parent
            spacing: 10
            Text { text: "✅"; font.pixelSize: 18 }
            Text { 
                id: msgText
                text: "Success"
                color: "white"
                font.bold: true; font.pixelSize: 16
            }
        }

        SequentialAnimation {
            id: anim
            NumberAnimation { target: toastPopup; property: "opacity"; to: 1; duration: 200; easing.type: Easing.OutQuad }
            PauseAnimation  { duration: 2000 } // Hiện trong 2 giây
            NumberAnimation { target: toastPopup; property: "opacity"; to: 0; duration: 500 }
        }
    }
    // ===============================================
// --- HỘP THOẠI XÁC NHẬN THOÁT (CONFIRM DIALOG) ---
// ===============================================
Popup {
    id: quitDialog
    
    // Căn giữa màn hình
    anchors.centerIn: parent
    width: 320
    height: 180
    
    // [QUAN TRỌNG] Modal = true nghĩa là làm mờ nền và chặn bấm lung tung bên ngoài
    modal: true 
    focus: true
    
    // Hiệu ứng làm mờ nền phía sau (Overlay)
    Overlay.modal: Rectangle {
        color: "#AA000000" // Màu đen trong suốt (Alpha = AA)
    }

    // Giao diện của Hộp thoại
    background: Rectangle {
        color: "#1e1e1e"
        radius: 15
        border.color: "#444"
        border.width: 1
    }

    contentItem: ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 15

        // 1. Icon và Tiêu đề
        ColumnLayout {
            Layout.alignment: Qt.AlignHCenter
            spacing: 10
            
            Text { 
                text: "⚠️"
                font.pixelSize: 40
                Layout.alignment: Qt.AlignHCenter
            }
            
            Text { 
                text: "Confirm Exit"
                color: "white"
                font.bold: true
                font.pixelSize: 18 
                Layout.alignment: Qt.AlignHCenter
            }
            
            Text { 
                text: "Are you sure you want to quit?"
                color: "#aaa"
                font.pixelSize: 14 
                Layout.alignment: Qt.AlignHCenter
            }
        }

        // 2. Các nút bấm (NO / YES)
        RowLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter
            spacing: 20

            // Nút NO (Hủy)
            Button {
                text: "Cancel"
                Layout.preferredWidth: 100
                Layout.preferredHeight: 40
                
                background: Rectangle {
                    color: parent.down ? "#444" : "#333"
                    radius: 20
                }
                contentItem: Text {
                    text: parent.text
                    color: "white"
                    font.bold: true

                    horizontalAlignment: Text.AlignHCenter 
                    verticalAlignment: Text.AlignVCenter
                    elide: Text.ElideRight 
                }
                onClicked: quitDialog.close() // Đóng hộp thoại
            }

            // Nút YES (Thoát thật)
            Button {
                text: "Yes, Exit"
                Layout.preferredWidth: 100
                Layout.preferredHeight: 40
                
                background: Rectangle {
                    color: parent.down ? "#d63031" : "#ff4757" // Màu đỏ cảnh báo
                    radius: 20
                }
                contentItem: Text {
                    text: parent.text
                    color: "white"
                    font.bold: true

                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    elide: Text.ElideRight
                }
                onClicked: Qt.quit() // Lệnh thoát chương trình
            }
        }
    }

    // Hiệu ứng hiện ra (Scale từ nhỏ lên lớn)
    enter: Transition {
        NumberAnimation { property: "scale"; from: 0.5; to: 1.0; duration: 200; easing.type: Easing.OutBack }
        NumberAnimation { property: "opacity"; from: 0.0; to: 1.0; duration: 200 }
    }
    
    // Hiệu ứng biến mất
    exit: Transition {
        NumberAnimation { property: "scale"; to: 0.5; duration: 150 }
        NumberAnimation { property: "opacity"; to: 0.0; duration: 150 }
    }
}
    
}