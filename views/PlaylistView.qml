import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    property var vm
    property int playlistTab: 0

    // --- 1. DATA MODELS ---
    ListModel {
        id: libraryModel
        Component.onCompleted: {
            for(var i=0; i<30; i++) {
                append({
                    "songId": 100 + i, // [MỚI] Tạo ID giả lập (bắt đầu từ 100)
                    "title": "Song Title " + i,
                    "artist": "Artist " + String.fromCharCode(65 + (i%26)), // A, B, C...
                    "duration": "3:45"
                })
            }
        }
    }

    ListModel { id: playbackQueueModel }
    ListModel { id: priorityModel }

    // --- 2. LOGIC FUNCTIONS ---
    function addToPlayback(itemData) {
        // [QUAN TRỌNG] Tạo object mới chứa đầy đủ ID
        playbackQueueModel.append({
            "songId": itemData.songId,
            "title": itemData.title,
            "artist": itemData.artist
        });
        vm.showMessage("▶ Added ID: " + itemData.songId);
    }

    function addToPriority(itemData) {
        priorityModel.append({
            "songId": itemData.songId,
            "title": itemData.title,
            "artist": itemData.artist
        });
        vm.showMessage("⚡ Added Priority ID: " + itemData.songId);
    }

    function removeFromQueue(modelId, index) {
        modelId.remove(index);
    }

    function checkMatch(title, id, keyword) {
        if (!keyword || keyword === "") return true;
        var lowerKey = keyword.toLowerCase();
        // [NÂNG CẤP] Tìm kiếm theo cả Tên bài hát HOẶC ID
        return title.toLowerCase().indexOf(lowerKey) !== -1 || 
               id.toString().indexOf(lowerKey) !== -1;
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 15

        // --- TABS (Giữ nguyên) ---
        RowLayout {
            Layout.fillWidth: true; spacing: 10
            Button {
                text: "📚 Library (" + libraryModel.count + ")"
                Layout.preferredWidth: 160
                background: Rectangle { color: root.playlistTab === 0 ? "#0984e3" : "#333"; radius: 5 }
                contentItem: Text { text: parent.text; color: "white"; font.bold: true; anchors.centerIn: parent }
                onClicked: root.playlistTab = 0
            }
            Button {
                text: "▶ Queue (" + playbackQueueModel.count + ")"
                Layout.preferredWidth: 160
                background: Rectangle { color: root.playlistTab === 1 ? "#ff4757" : "#333"; radius: 5 }
                contentItem: Text { text: parent.text; color: "white"; font.bold: true; anchors.centerIn: parent }
                onClicked: root.playlistTab = 1
            }
            Button {
                text: "⚡ Priority (" + priorityModel.count + ")"
                Layout.preferredWidth: 160
                background: Rectangle { color: root.playlistTab === 2 ? "#ffa502" : "#333"; radius: 5 }
                contentItem: Text { text: parent.text; color: "white"; font.bold: true; anchors.centerIn: parent }
                onClicked: root.playlistTab = 2
            }
            Item { Layout.fillWidth: true }
        }

        // --- SEARCH BAR ---
        RowLayout {
            Layout.fillWidth: true
            visible: root.playlistTab === 0
            TextField {
                id: searchBox
                placeholderText: "🔍 Search by Title or ID..." // [MỚI] Gợi ý tìm theo ID
                Layout.fillWidth: true
                color: "white"
                font.pixelSize: 16
                background: Rectangle { color: "#2d3436"; radius: 8; height: 40 }
            }
        }

        // --- CONTENT ---
        StackLayout {
            Layout.fillWidth: true; Layout.fillHeight: true
            currentIndex: root.playlistTab

            // === TAB 0: LIBRARY ===
            Item {
                // Header (Tùy chọn cho đẹp)
                ColumnLayout {
                    anchors.fill: parent
                    Rectangle {
                        Layout.fillWidth: true; height: 30; color: "transparent"
                        RowLayout {
                            anchors.fill: parent; anchors.leftMargin: 10
                            Text { text: "ID"; width: 50; color: "#888"; font.bold: true }
                            Text { text: "TITLE"; Layout.fillWidth: true; color: "#888"; font.bold: true }
                            Text { text: "ARTIST"; width: 120; color: "#888"; font.bold: true }
                            Text { text: "ACTIONS"; width: 100; color: "#888"; font.bold: true }
                        }
                    }

                    ListView {
                        Layout.fillWidth: true; Layout.fillHeight: true
                        clip: true
                        model: libraryModel
                        spacing: 5
                        
                        delegate: Rectangle {
                            width: ListView.view.width
                            // [MỚI] Truyền cả ID vào hàm tìm kiếm
                            property bool isMatch: root.checkMatch(model.title, model.songId, searchBox.text)
                            visible: isMatch
                            height: isMatch ? 50 : 0 // Giảm height chút cho gọn
                            color: index % 2 == 0 ? "#1e272e" : '#585252'; radius: 5

                            RowLayout {
                                anchors.fill: parent; anchors.leftMargin: 10; anchors.rightMargin: 10
                                visible: parent.visible

                                // [HIỂN THỊ ID]
                                Text { 
                                    text: "#" + model.songId
                                    width: 50
                                    color: "#74b9ff" // Màu xanh nhạt cho ID
                                    font.family: "Courier"; font.bold: true // Font đơn cách cho số đẹp
                                }

                                Text { text: model.title; color: "white"; Layout.fillWidth: true; font.bold: true }
                                Text { text: model.artist; color: "#aaa"; width: 120; elide: Text.ElideRight }

                                // Buttons
                                Button {
                                    text: "+ ▶"
                                    Layout.preferredWidth: 40
                                    background: Rectangle { color: "#333"; radius: 5; border.color: "#555" }
                                    contentItem: Text { text: parent.text; color: "#ff4757"; font.bold: true; anchors.centerIn: parent }
                                    onClicked: root.addToPlayback(model)
                                }
                                Button {
                                    text: "+ ⚡"
                                    Layout.preferredWidth: 40
                                    background: Rectangle { color: "#333"; radius: 5; border.color: "#555" }
                                    contentItem: Text { text: parent.text; color: "#ffa502"; font.bold: true; anchors.centerIn: parent }
                                    onClicked: root.addToPriority(model)
                                }
                            }
                        }
                    }
                }
            }

            // === TAB 1: PLAYBACK QUEUE ===
            Item {
                ListView {
                    anchors.fill: parent
                    clip: true
                    model: playbackQueueModel
                    spacing: 2
                    
                    delegate: Rectangle {
                        width: ListView.view.width; height: 50
                        color: "#1e272e"; radius: 5

                        RowLayout {
                            anchors.fill: parent; anchors.leftMargin: 15; anchors.rightMargin: 15
                            
                            // [HIỂN THỊ ID Ở QUEUE]
                            Text { 
                                text: model.songId // Lấy từ model đã copy sang
                                width: 40
                                color: "#555" 
                            }
                            
                            Text { text: model.title; color: "white"; Layout.fillWidth: true }
                            Button {
                                text: "✕"; width: 40
                                background: Rectangle { color: "transparent" }
                                contentItem: Text { text: "✕"; color: "#ff4757"; font.bold: true; anchors.centerIn: parent }
                                onClicked: root.removeFromQueue(playbackQueueModel, index)
                            }
                        }
                    }
                }
            }

            // === TAB 2: PRIORITY QUEUE ===
            Item {
                ListView {
                    anchors.fill: parent
                    clip: true
                    model: priorityModel
                    spacing: 2
                    
                    delegate: Rectangle {
                        width: ListView.view.width; height: 50
                        color: "#2d2006"; border.color: "#ffa502"; border.width: 1; radius: 5

                        RowLayout {
                            anchors.fill: parent; anchors.leftMargin: 15; anchors.rightMargin: 15
                            
                            // [HIỂN THỊ ID]
                            Text { 
                                text: "#" + model.songId 
                                width: 40
                                color: "#ffa502"
                                font.bold: true
                            }
                            
                            Text { text: model.title; color: "#ffa502"; Layout.fillWidth: true; font.bold: true }
                            Button {
                                width: 40
                                background: Rectangle { color: "transparent" }
                                contentItem: Text { text: "✕"; color: "#ff4757"; font.bold: true; anchors.centerIn: parent }
                                onClicked: root.removeFromQueue(priorityModel, index)
                            }
                        }
                    }
                }
            }
        }
    }
}