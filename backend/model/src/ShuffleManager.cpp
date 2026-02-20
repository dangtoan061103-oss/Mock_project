#include "ShuffleManager.hpp"
#include <algorithm>
#include <random>

ShuffleManager::ShuffleManager() : currentIndex(0) {}

void ShuffleManager::prepareShuffle(const std::vector<Song>& allSongs) {
    currentShuffleList.clear();
    playedIDs.clear();
    for (const auto& s : allSongs) {
        currentShuffleList.push_back(s.id);
    }
    
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(currentShuffleList.begin(), currentShuffleList.end(), g);
    currentIndex = 0;
}
int ShuffleManager::getNextSongID() {
    // Bảo vệ trường hợp danh sách rỗng
    if (currentShuffleList.empty()) return -1;

    // Part 3 Requirement: Dùng Set để kiểm tra trùng lặp
    while (currentIndex < currentShuffleList.size()) {
        int id = currentShuffleList[currentIndex];
        
        // Kiểm tra xem ID này đã nằm trong Set (đã phát) chưa?
        if (playedIDs.find(id) == playedIDs.end()) {
            // -> Chưa phát: Thêm vào Set và trả về ID
            playedIDs.insert(id);
            currentIndex++;
            return id;
        } else {
            // -> Đã phát (theo yêu cầu đề bài): Skip và kiểm tra bài kế tiếp
            currentIndex++;
        }
    }
    
    // --- HẾT CHU KỲ (CYCLE) ---
    // Khi đã duyệt hết danh sách, ta reset để bắt đầu vòng lặp mới
    
    playedIDs.clear(); // 1. Xóa lịch sử đã nghe
    currentIndex = 0;  // 2. Quay về đầu
    
    // [QUAN TRỌNG - SỬA LỖI]: Phải xáo trộn lại để Cycle mới không giống Cycle cũ
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(currentShuffleList.begin(), currentShuffleList.end(), g);
    
    // Đệ quy: Gọi lại chính hàm này để lấy bài đầu tiên của danh sách vừa xáo
    return getNextSongID();
}