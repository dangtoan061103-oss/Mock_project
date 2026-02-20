#ifndef MUSIC_VIEW_H
#define MUSIC_VIEW_H

#include "Song.hpp"
#include <string>
#include <iostream>
#include <list>
#include <vector>
#include <iomanip>
#include <queue>
#include <stack>
class MusicView {
    private:
    const int WIDTH = 90; // Độ rộng chuẩn của bảng
    
    // Các hàm helper nội bộ (private)
    void drawLine();
    std::string truncate(std::string str, size_t width);

public:
    // --- BASIC DISPLAY ---
    void displayMessage(const std::string& msg);
    
    // --- DASHBOARD UI COMPONENTS ---
    void drawHeader(const std::string& text);
    void drawRow(const std::string& text);
    void drawOption(int id, const std::string& text);
    void drawInputPrompt(const std::string& prompt);
    void drawFooter(); // Đóng bảng
    std::string formatDuration(int totalSeconds);
    // --- SPECIFIC SCREENS ---
    void displayLibraryTable(const std::vector<Song>& songs);
   // void displayQueueTable(const std::list<Song>& queue); // Cần update PlaybackQueue để lấy list này
    void displayCurrentSong(const Song& song);
    void showMainMenu();
    void displayQueue(const std::list<Song>& queue);
    void displayQueue( std::queue<Song> qCopy);
    void displayQueue( const std::vector<Song>& queue);
    void displayHistory(std::stack<Song> historyCopy);
    void displayCurrentPlayback(std::queue<Song> priorityQ, const std::list<Song>& mainQ);

};
#endif