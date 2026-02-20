#include "MusicController.hpp"

/************************************************************************************* 
 * @brief: initialize
 * @details: Khởi tạo hệ thống phát nhạc bằng cách nạp dữ liệu bài hát được cung cấp
 *           vào model và hiển thị thông báo khởi tạo.
 * @param[in]: data - Tham chiếu hằng đến vector chứa các đối tượng Song.
 * @return: void
 **************************************************************************************/
void MusicController::initialize(const std::vector<Song>& data) {
    player.loadData(data);
    view.displayMessage("System Initialized with " + std::to_string(data.size()) + " songs.");
}
// =============================== CHỌN BÀI HÁT ==============================

/***************************************************************************************
 * @brief: userSelectSong
 * @details: Chọn và phát bài hát dựa trên ID duy nhất.
 *           Cập nhật giao diện với bài hát hiện tại và trạng thái hàng đợi.
 * @param[in]: id - Định danh duy nhất của bài hát cần phát.
 * @return: void
 **************************************************************************************/
void MusicController::userSelectSong(int id) {
    player.selectAndPlaySong(id);
    if (player.getCurrentSong().id != 0) {
        player.playPhysicalFile(player.getCurrentSong().title); 
        view.displayCurrentSong(player.getCurrentSong());
        view.displayQueue(player.getCurrentQueue());
    } else {
        view.displayMessage("[ERROR]: Song ID " + std::to_string(id) + " not found!");
    }
}

/***************************************************************************************
 * @brief: userSelectSong
 * @details: Chọn và phát bài hát dựa trên tiêu đề.
 *           Cập nhật giao diện với bài hát hiện tại và trạng thái hàng đợi.
 * @param[in]: title - Tiêu đề của bài hát cần phát.
 * @return: void
 ***************************************************************************************/
void MusicController::userSelectSong(const std::string& title) {
    player.selectAndPlaySong(title);

    player.playPhysicalFile(title); 
    
    view.displayCurrentSong(player.getCurrentSong());
    view.displayQueue(player.getCurrentQueue());
}

/***************************************************************************************
 * @brief: userRemoveSong
 * @details: Xóa bài hát khỏi các hàng đợi phát (cả chính và ưu tiên) dựa trên ID.
 *           Làm mới hiển thị hàng đợi để phản ánh thay đổi.
 * @param[in]: id - Định danh duy nhất của bài hát cần xóa.
 * @return: void
 ***************************************************************************************/
void MusicController::userRemoveSong(int id) {
    // 1. Gọi Model xử lý
    player.removeSongNextQueues(id);
    
    // 2. Hiển thị lại Queue để người dùng thấy sự thay đổi
    view.displayQueue(player.getNextQueue());
    view.displayQueue(player.getCurrentQueue());
    
}
// --------------------lấy album vào playlist-------------
/***************************************************************************************
 * @brief: userAddAlbum
 * @details: Thêm tất cả bài hát từ một album cụ thể vào hàng đợi phát.
 *              Hiển thị thông báo xác nhận và hàng đợi đã cập nhật.
 * @param[in]: album - Tên của album cần thêm.
 * @return: void
 ***************************************************************************************/
void MusicController::userAddAlbum(std::string album) {
    player.addAlbumToQueue(album);
    view.displayMessage("Added album " + album + " to queue.");
    view.displayQueue(player.getCurrentQueue());
}

/***************************************************************************************
 * @brief: PlayPreviousSong
 * @details: Phát lại bài hát trước đó từ lịch sử.
 *              Xử lý trường hợp lịch sử trống và cập nhật giao diện.
 * @return: void
 ***************************************************************************************/
void MusicController::PlayPreviousSong(){
   if (player.isHistoryEmpty()) {
        view.displayMessage("ERROR: History is empty!");
        return;
    }
    player.PlayPrevious();
    
    // Phát file nhạc của bài vừa lùi lại
    player.playPhysicalFile(player.getCurrentSong().title);
    view.displayCurrentSong(player.getCurrentSong());
}

/***************************************************************************************
 * @brief: userAddNextSong
 * @details: Thêm một bài hát cụ thể vào hàng đợi ưu tiên "Play Next".
 *           Hiển thị thông báo thành công và trạng thái hàng đợi ưu tiên.
 * @param[in]: songID - Định danh duy nhất của bài hát cần ưu tiên.
 * @return: void
 ***************************************************************************************/
void MusicController::userAddNextSong(int songID){
    player.queueNext(songID);
    view.displayMessage("------Add NextSong SUCCESS-----");
    view.displayQueue(player.getNextQueue());
    
}
/***************************************************************************************
 * @brief: PlayNextSong
 * @details: Chuyển sang bài hát tiếp theo trong hàng đợi (Ưu tiên hoặc Chính).
 *           Cập nhật giao diện với bài hát mới hoặc trạng thái hàng đợi nếu trống.
 * @return: void
 ***************************************************************************************/
void MusicController::PlayNextSong(){
    view.displayMessage(">>> SWITCHING TO NEXT SONG <<<");
    player.nextSong();

    if (!player.getIsPlaying()) {
        view.displayMessage("ERROR: No more songs in queue!");
        return;
    }

    // Phát file nhạc của bài mới
    player.playPhysicalFile(player.getCurrentSong().title);
    view.displayCurrentSong(player.getCurrentSong());
    view.displayMessage("Song is now playing.");
}

/***************************************************************************************
 * @brief: startShuffle
 * @details: Kích hoạt chế độ phát ngẫu nhiên, trộn các bài hát có sẵn.
 *           Hiển thị hàng đợi đã trộn cho người dùng.
 * @return: void
 ***************************************************************************************/
void MusicController::startShuffle(){
    view.displayMessage("Controller: Activating Smart Shuffle Mode...");
    player.enableShuffleMode();
    view.displayMessage("Shuffle Ready! Songs have been mixed.");
    std::vector<Song> s= player.checkListShuffle();
    view.displayQueue(s);
}

/***************************************************************************************
 * @brief: nextShuffle
 * @details: Phát bài hát tiếp theo trong chuỗi ngẫu nhiên và bắt đầu mô phỏng tự động phát.
 * @return: void
 ***************************************************************************************/
void MusicController::nextShuffle(){
    player.playShuffleNext();
    runAutoPlaySimulation();
    view.displayCurrentSong(player.getCurrentSong());
}

//----------------UTILITIES---------------------
/***************************************************************************************
 * @brief: createSmartMix
 * @details: Tạo danh sách phát thông minh sử dụng thuật toán BFS dựa trên bài hát gốc.
 *           Cập nhật hàng đợi của trình phát với danh sách vừa tạo.
 * @param[in]: startId - ID của bài hát gốc.
 * @param[in]: maxSize - Số lượng bài hát tối đa trong danh sách phát được tạo.
 * @return: void
 ***************************************************************************************/
void MusicController::createSmartMix(int startId, int maxSize) {
view.displayMessage("-----------------------------------");
    view.displayMessage("[SMART MIX]: Initializing algorithm...");

    // 1. Tìm bài hát gốc từ ID người dùng nhập
    // (Controller hỏi Player: "Có bài nào ID này không?")
    Song* seedSong = player.getLibrary().findSongByID(startId);

    if (seedSong == nullptr) {
        view.displayMessage("[ERROR]: Song ID not found. Cannot generate mix.");
        return;
    }

    view.displayMessage("Seed Song: " + seedSong->title + " - " + seedSong->artist);

    // 2. Gọi thuật toán BFS (Part 4 Algorithm)
    PlaybackQueue smartQueue = player.generateSmartPlaylist(*seedSong, player.getLibrary(), maxSize);

    // 3. Kiểm tra kết quả
    if (smartQueue.isEmpty()) {
        view.displayMessage("[INFO]: Could not find related songs.");
        return;
    }

    // 4. Cập nhật lại Player
    const std::list<Song>& p = player.setPlaybackQueue(smartQueue);

    // 5. Thông báo và hiển thị kết quả ra màn hình
    view.displayMessage("Smart Playlist Created Successfully!");
    
    // Hiển thị danh sách mới (Cần getter getList() trong PlaybackQueue)
    view.displayQueue(p); 
    
    // player.selectAndPlaySong(p.front().id);
    // view.displayCurrentSong(player.getCurrentSong());
}

/***************************************************************************************
 * @brief: userPlayQueue
 * @details: Lấy và hiển thị hàng đợi phát chính hiện tại.
 * @return: void
 ***************************************************************************************/
// void MusicController :: userPlayQueue(){
//     std::list<Song> q= player.getCurrentQueue();
//     view.displayQueue(q);
// }

// --- UI DELEGATION ---

/***************************************************************************************
 * @brief: renderHeader
 * @details: Ủy quyền việc vẽ tiêu đề cho view.
 * @param[in]: text - Nội dung văn bản tiêu đề.
 * @return: void
 ***************************************************************************************/
void MusicController::renderHeader(std::string text) {
    view.drawHeader(text);
}
/***************************************************************************************
 * @brief: renderInputPrompt
 * @details: Ủy quyền việc vẽ lời nhắc nhập liệu cho view.
 * @param[in]: text - Thông điệp nhắc nhở.
 * @return: void
 ***************************************************************************************/
void MusicController::renderInputPrompt(std::string text) {
    view.drawInputPrompt(text);
}
/***************************************************************************************
 * @brief: renderFooter
 * @details: Ủy quyền việc vẽ chân trang cho view.
 * @return: void
 ***************************************************************************************/
void MusicController::renderFooter() {
    view.drawFooter();
}
/***************************************************************************************
 * @brief: renderLibrary
 * @details: Lấy tất cả bài hát từ thư viện và ủy quyền việc vẽ bảng cho view.
 * @return: void
 ***************************************************************************************/
void MusicController::renderLibrary() {
    // Lấy dữ liệu từ Model, ném sang View
    view.displayLibraryTable(player.getLibrary().getAllSongs());
}

// /***************************************************************************************
//  * @brief: runAutoPlaySimulation
//  * @details: Chạy vòng lặp mô phỏng trong đó 1 giây thực tương đương 1 phút thời lượng nhạc.
//  *           Tự động chuyển bài và cập nhật giao diện người dùng.
//  * @return: void
//  ***************************************************************************************/
void MusicController::runAutoPlaySimulation() {
    view.displayMessage(">>> STARTING REAL PLAYBACK <<<");

    player.startPlay();

    if (player.getIsPlaying()) {
        player.playPhysicalFile(player.getCurrentSong().title);
        view.displayCurrentSong(player.getCurrentSong());
        view.displayQueue(player.getCurrentQueue());
        view.displayMessage("Playback started. Use 'Next' or 'Previous' to navigate.");
    } else {
        view.displayMessage("All queues are empty.");
    }
}
// void MusicController::runAutoPlaySimulation() {
//     view.displayMessage(">>> STARTING AUTO-PLAY SIMULATION <<<");
//     view.displayMessage("1 Real Second = 1 Minute Music Duration");

//     // Bắt đầu phát
//     player.startPlay();

//     while (player.getIsPlaying()) {
//         Song current = player.getCurrentSong();

//         // 1. Hiển thị thông tin
//         std::cout << "\n";
//         view.displayCurrentSong(current);

//         // 2. Hiển thị Queue sắp tới để user biết điều gì xảy ra
//         if (!player.isNextQueueEmpty()) {
//             view.displayQueue(player.getNextQueue()); // Hiện Priority
//         } else {
//             view.displayMessage("Priority Empty -> Playing Main Queue");
//             view.displayQueue(player.getCurrentQueue()); // Hiện Main List
//         }

//         // 3. Giả lập thời gian
//         int simSeconds = current.duration / 60;
//         if (simSeconds < 2) simSeconds = 2; // Tối thiểu 2s
//         if (simSeconds > 5) simSeconds = 5; // Tối đa 5s

//         for (int i = simSeconds; i > 0; --i) {
//             std::cout << "   >> [PLAYING] " << current.title << " ... Next in: " << i << "s \r" << std::flush;
//             std::this_thread::sleep_for(std::chrono::seconds(1));
//         }

//         std::cout << "\n   [EVENT]: Finished! Switching song...\n";
//         player.nextSong(); // Player tự lo logic Priority -> Main

//         std::this_thread::sleep_for(std::chrono::milliseconds(500));
//     }

//     view.displayMessage("SIMULATION ENDED - All queues are empty.");
//     std::cout << "\n"; // Xuống dòng cho thoáng
//     view.displayMessage("Generating Session History Report...");
//     std::this_thread::sleep_for(std::chrono::seconds(1)); // Chờ 1s cho cảm giác "đang tải"
    
//     // Gọi hàm hiển thị History (Lấy stack từ Player đưa cho View)
//     view.displayHistory(player.getHistoryStack());
//     view.drawFooter();
// }

/***************************************************************************************
 * @brief: playPreviousWithSimulation
 * @details: Quay lại bài hát trước đó và chạy mô phỏng xem trước ngắn.
 *           Không tự động chuyển sang bài tiếp theo để tránh vòng lặp.
 * @return: void
 ***************************************************************************************/
void MusicController::playPreviousWithSimulation() {
    PlayPreviousSong();
    view.displayMessage("Returned to previous track and playing.");
}
// void MusicController::playPreviousWithSimulation() {
// if (player.isHistoryEmpty()) {
//         view.displayMessage("ERROR: History is Empty!");
//         return;
//     }

//     view.displayMessage("<<< REWINDING TO PREVIOUS SONG <<<");
    
//     // 2. Lùi bài (Model xử lý)
//     player.PlayPrevious();

//     // 3. CHỈ GIẢ LẬP BÀI VỪA LÙI (Không dùng runAutoPlaySimulation cũ)
//     Song current = player.getCurrentSong();
    
//     std::cout << "\n"; // Xuống dòng cho thoáng
//     view.displayMessage("Updated History Trace (Song popped):");
//     view.displayHistory(player.getHistoryStack());
//     view.displayCurrentSong(current); // Hiện bài cũ
    
//     // Giả lập thời gian ngắn (ví dụ 3s) để review
//     for (int i = 3; i > 0; --i) {
//          std::cout << "   >> [PREVIEW] Rewind... Resuming in: " << i << "s \r" << std::flush;
//          std::this_thread::sleep_for(std::chrono::seconds(1));
//     }
//     std::cout << "\n";

//     // 4. QUAN TRỌNG: KHÔNG GỌI nextSong() TỰ ĐỘNG
//     // Nếu gọi nextSong() ở đây, nó sẽ đẩy bài vừa nghe vào History -> Lỗi lặp bài.
//     // Ta dừng ở đây để user có quyền bấm Previous tiếp nếu muốn.
    
//     view.displayMessage("Ready to play. Select option to continue.");
// }

void MusicController::userPlayQueue() {
    // Lấy dữ liệu từ Player (Priority Queue và Main Queue)
    // view.displayCurrentPlayback sẽ tự động xử lý việc hiển thị cả hai
    view.displayCurrentPlayback(player.getNextQueue(), player.getCurrentQueue());
}
void MusicController::handleSearchAndPlay(const std::string& inputName) {
    // inputName lay tu giao dien (View), ví dụ: "bery"
    if (inputName.empty()) return;

    // Goi Model de quét va phat
    player.playPhysicalFile(inputName);
}

void MusicController::userTogglePlayPause() {
    player.togglePause();
    if (player.getIsPlaying()) {
        view.displayCurrentSong(player.getCurrentSong());
        view.displayQueue(player.getCurrentQueue());
    }
}
void MusicController::increaseVolume() {
    player.adjustVolume(10);
    view.displayMessage("Volume: " + std::to_string(player.getVolume() * 100 / 128) + "%");
}
void MusicController::decreaseVolume() {
    player.adjustVolume(-10); 
    view.displayMessage("Volume: " + std::to_string(player.getVolume() * 100 / 128) + "%");
}
void MusicController::handleX2Button() {
    player.toggleSpeedX2();
    view.displayMessage(player.getIsX2Mode() ? "Mode: x2 Speed" : "Mode: Normal Speed");
}
