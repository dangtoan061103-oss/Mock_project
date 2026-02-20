#include "MusicView.hpp"
#include <iostream>
#include <iomanip>

// =========================================================
// 1. ĐỊNH NGHĨA MÀU SẮC (ANSI CODES)
// =========================================================
#define RESET   "\033[0m"
#define RED     "\033[31m"      // Lỗi / Empty
#define GREEN   "\033[32m"      // Tên bài hát / Info
#define YELLOW  "\033[33m"      // ID / Header
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"      // Số thứ tự menu
#define CYAN    "\033[36m"      // Viền bảng (Border)
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"       // In đậm

// --- PRIVATE HELPERS ---

void MusicView::drawLine() {
    // Viền màu CYAN
    std::cout << CYAN << "   +" << std::string(WIDTH - 2, '-') << "+" << RESET << "\n";
}

std::string MusicView::truncate(std::string str, size_t width) {
    if (str.length() > width) {
        return str.substr(0, width - 3) + "...";
    }
    return str;
}

// --- PUBLIC METHODS ---

void MusicView::displayMessage(const std::string& msg) {
    // Tự động chọn màu: Đỏ nếu lỗi/rỗng, Xanh lá nếu thông báo thường
    std::string color = GREEN;
    if (msg.find("empty") != std::string::npos || msg.find("EMPTY") != std::string::npos || msg.find("Error") != std::string::npos) {
        color = RED;
    }

    std::string content = "  [INFO]: " + msg;
    
    // Cắt nếu quá dài
    if (content.length() > WIDTH - 2) {
        content = content.substr(0, WIDTH - 5) + "...";
    }
    
    // Resize trên chuỗi trơn (chưa có màu) để tính độ rộng chính xác
    content.resize(WIDTH - 2, ' '); 

    // In ra: Viền CYAN - Nội dung có màu - Viền CYAN
    std::cout << CYAN << "   |" << color << content << CYAN << "|" << RESET << "\n";
}

void MusicView::drawHeader(const std::string& text) {
    std::cout << "\n";
    drawLine();
    int padding = (WIDTH - 2 - text.length()) / 2;
    
    // Header màu Vàng và In đậm
    std::cout << CYAN << "   |" << std::string(padding, ' ') 
              << BOLD << YELLOW << text << RESET 
              << std::string(WIDTH - 2 - padding - text.length(), ' ') 
              << CYAN << "|" << RESET << "\n";
    drawLine();
}

void MusicView::drawRow(const std::string& text) {
    std::string content = "  " + text; 
    if (content.length() > WIDTH - 2) {
        content = content.substr(0, WIDTH - 5) + "...";
    }
    content.resize(WIDTH - 2, ' '); 

    // Nội dung mặc định màu trắng, viền Cyan
    std::cout << CYAN << "   |" << RESET << content << CYAN << "|" << RESET << "\n";
}

void MusicView::drawOption(int id, const std::string& text) {
    // Số ID màu MAGENTA, Text màu trắng
    std::cout << CYAN << "   |  " << MAGENTA << std::left << std::setw(3) << id << RESET
              << ". " << std::setw(WIDTH - 8) << text << CYAN << "|" << RESET << "\n";
}

void MusicView::drawInputPrompt(const std::string& prompt) {
    // Prompt màu Xanh lá
    std::cout << CYAN << "   |  " << GREEN << prompt << ": " << RESET;
}

void MusicView::drawFooter() {
    drawLine();
}

void MusicView::displayCurrentSong(const Song& song) {
    drawHeader("NOW PLAYING");
    // Format hiển thị Now Playing với màu sắc
    std::string info = "Title: " + song.title + " | Artist: " + song.artist;
    
    // Căn giữa dòng này
    int padding = (WIDTH - 2 - info.length()) / 2;
    if (padding < 0) padding = 0;

    std::cout << CYAN << "   |" << std::string(padding, ' ')
              << BOLD << GREEN << "Title: " << RESET << song.title 
              << " | " << BOLD << GREEN << "Artist: " << RESET << song.artist
              << std::string(WIDTH - 2 - padding - info.length(), ' ') // Bù khoảng trắng (tương đối)
              << CYAN << "|" << RESET << "\n"; 
              
    // Lưu ý: dòng trên tính toán padding hơi thủ công vì chuỗi có màu khó resize chuẩn.
    // Để an toàn ta dùng drawRow cho các thông tin chi tiết:
    drawRow("Album:   " + song.album);
    drawRow("Duration: " + formatDuration(song.duration));
    drawFooter();
}

void MusicView::showMainMenu(){
    drawHeader("AUTOMOTIVE MUSIC PLAYER - DASHBOARD");
    
    drawRow("LIBRARY & SEARCH");
    drawLine();
    drawOption(1, "Show All Songs (Library)");
    drawOption(2, "Play by ID (Fast Search)");
    drawOption(3, "Play by Title (Search)");
    drawOption(4, "Remove Song from Queues"); 
    drawOption(5, "[LIST] Current Playback Queue");
    std::cout << CYAN << "   |" << std::string(WIDTH - 2, ' ') << "|\n" << RESET;

    drawRow("PLAYBACK CONTROLS");
    drawLine();
    drawOption(6, "Add Album to Queue");
    drawOption(7, "Add Song to 'Play Next' (Priority)");
    drawOption(8, "[>>] Play NEXT Song");
    drawOption(9, "[<<] Play PREVIOUS (Back)");

    std::cout << CYAN << "   |" << std::string(WIDTH - 2, ' ') << "|\n" << RESET;

    drawRow("ADVANCED FEATURES");
    drawLine();
    drawOption(10, "Activate Shuffle Mode");
    drawOption(11, "Play Random Shuffle Song");
    drawOption(12, "Create Smart Mix (BFS Algorithm)");
    drawOption(13, "Run Auto Simulation");
    drawOption(14, "Play/Pause");
    drawOption(15, "+");
    drawOption(16, "-");
    drawOption(17, ">>");
    drawLine();
    drawOption(0, "SHUT DOWN SYSTEM");
    drawLine();
    std::cout << GREEN << "   >> Select Command: " << RESET;
}

// Hàm helper để in 1 dòng trong bảng (Dùng chung cho cả 4 hàm display list)
void printColoredTableRow(const std::string& idStr, const std::string& titleStr, const std::string& artistStr, const std::string& albumStr, const std::string& timeStr, int width) {
    // Tính toán khoảng trắng còn dư để điền vào cuối dòng
    // Độ dài thực tế của text: 2 + id + 2 + title + 2 + artist + 2 + album + 2 + time
    int contentLen = 2 + idStr.length() + 2 + titleStr.length() + 2 + artistStr.length() + 2 + albumStr.length() + 2 + timeStr.length();
    int paddingRight = width - 2 - contentLen;
    if (paddingRight < 0) paddingRight = 0;

    // In ra với màu sắc phối hợp
    // ID: Vàng | Title: Xanh lá | Còn lại: Trắng | Viền: Cyan
    std::cout << CYAN << "   |  " 
              << YELLOW << idStr << CYAN << "| " 
              << GREEN << titleStr << CYAN << "| " 
              << RESET << artistStr << CYAN << "| " 
              << RESET << albumStr << CYAN << "| " 
              << CYAN << timeStr 
              << std::string(paddingRight, ' ') << CYAN << "|" << RESET << "\n";
}

void MusicView::displayLibraryTable(const std::vector<Song>& songs) {
    drawHeader("MUSIC LIBRARY (FULL DETAIL)");
    
    std::string header = "  ID  | Title                | Artist          | Album           | Time";
    header.resize(WIDTH - 2, ' ');
    // Header in đậm
    std::cout << CYAN << "   |" << BOLD << header << RESET << CYAN << "|" << RESET << "\n";
    drawLine();
    
    for (const auto& s : songs) {
        // Xử lý string như cũ
        std::string idStr = std::to_string(s.id); if (idStr.length() < 4) idStr.resize(4, ' ');
        std::string titleStr = truncate(s.title, 20); titleStr.resize(21, ' ');
        std::string artistStr = truncate(s.artist, 15); artistStr.resize(16, ' ');
        std::string albumStr = truncate(s.album, 15); albumStr.resize(16, ' ');
        std::string timeStr = formatDuration(s.duration);

        // Gọi hàm in màu
        printColoredTableRow(idStr, titleStr, artistStr, albumStr, timeStr, WIDTH);
    }
    drawFooter();
}

std::string MusicView::formatDuration(int totalSeconds) {
    int m = totalSeconds / 60;
    int s = totalSeconds % 60;
    std::string sStr = (s < 10 ? "0" : "") + std::to_string(s);
    return std::to_string(m) + ":" + sStr;
}

// --- 1. HIỂN THỊ LIST (Queue Chính) ---
void MusicView::displayQueue(const std::list<Song>& queue) {
    drawHeader("CURRENT PLAYBACK QUEUE (Main)");

    if (queue.empty()) {
        std::string msg = "(Queue is empty)";
        int padding = (WIDTH - 2 - msg.length()) / 2;
        std::cout << CYAN << "   |" << std::string(padding, ' ') << RED << msg << RESET 
                  << std::string(WIDTH - 2 - padding - msg.length(), ' ') << CYAN << "|" << RESET << "\n";
    } else {
        // Cập nhật Header: ID dời xuống cuối
        std::string header = "  #   | Title                    | Artist            | Album             | Time  | ID";
        header.resize(WIDTH - 2, ' ');
        std::cout << CYAN << "   |" << BOLD << header << RESET << CYAN << "|" << RESET << "\n";
        drawLine();

        int idx = 1;
        for (const auto& s : queue) {
            // 1. Số thứ tự (STT) ở đầu
            std::string idxStr = std::to_string(idx++) + "."; 
            if (idxStr.length() < 4) idxStr.resize(4, ' ');

            // 2. Nội dung bài hát
            std::string tStr = truncate(s.title, 25); tStr.resize(26, ' ');
            std::string aStr = truncate(s.artist, 18); aStr.resize(19, ' ');
            std::string alStr = truncate(s.album, 18); alStr.resize(19, ' ');
            
            // 3. Thời gian và ID ở cuối
            std::string timeStr = formatDuration(s.duration);
            std::string idStr = "[" + std::to_string(s.id) + "]";

            // 4. In dòng (Kết hợp Time và ID vào cột cuối)
            // Lưu ý: Ta có thể gộp ID vào chuỗi timeStr hoặc sửa hàm print để nhận thêm cột
            std::string timeAndId = timeStr + "  | " + idStr;

            // Gọi hàm in dòng
            // Vì hàm printColoredTableRow của bạn nhận 5 tham số, ta sẽ truyền ID vào tham số cuối
            printColoredTableRow(idxStr, tStr, aStr, alStr, timeAndId, WIDTH);

            if (idx > 15) { 
                drawRow("... (and " + std::to_string(queue.size() - 15) + " more) ..."); 
                break; 
            }
        }
    }
    drawFooter();
}

// --- 2. HIỂN THỊ PRIORITY QUEUE ---
void MusicView::displayQueue(std::queue<Song> qCopy) {
    drawHeader("PRIORITY QUEUE (Play Next)");

    if (qCopy.empty()) {
        std::string msg = "(No Priority Songs)";
        int padding = (WIDTH - 2 - msg.length()) / 2;
        std::cout << CYAN << "   |" << std::string(padding, ' ') << RED << msg << RESET 
                  << std::string(WIDTH - 2 - padding - msg.length(), ' ') << CYAN << "|" << RESET << "\n";
    } else {
        std::string header = "  #   | Title                    | Artist            | Album             | Time";
        header.resize(WIDTH - 2, ' ');
        std::cout << CYAN << "   |" << BOLD << header << RESET << CYAN << "|" << RESET << "\n";
        drawLine();

        int idx = 1;
        while (!qCopy.empty()) {
            Song s = qCopy.front();
            
            std::string idxStr = std::to_string(idx++) + "."; if (idxStr.length() < 4) idxStr.resize(4, ' ');
            std::string tStr = truncate(s.title, 25); tStr.resize(26, ' ');
            std::string aStr = truncate(s.artist, 18); aStr.resize(19, ' ');
            std::string alStr = truncate(s.album, 18); alStr.resize(19, ' ');
            std::string timeStr = formatDuration(s.duration);

            printColoredTableRow(idxStr, tStr, aStr, alStr, timeStr, WIDTH);

            qCopy.pop();
        }
    }
    drawFooter();
}

// --- 3. HIỂN THỊ VECTOR ---
void MusicView::displayQueue(const std::vector<Song>& list) {
    drawHeader("SONG LIST RESULT (Vector)");

    if (list.empty()) {
        std::string msg = "(List is empty)";
        int padding = (WIDTH - 2 - msg.length()) / 2;
        std::cout << CYAN << "   |" << std::string(padding, ' ') << RED << msg << RESET 
                  << std::string(WIDTH - 2 - padding - msg.length(), ' ') << CYAN << "|" << RESET << "\n";
    } else {
        std::string header = "  #   | Title                    | Artist            | Album             | Time";
        header.resize(WIDTH - 2, ' ');
        std::cout << CYAN << "   |" << BOLD << header << RESET << CYAN << "|" << RESET << "\n";
        drawLine();

        int idx = 1;
        for (const auto& s : list) {
            std::string idxStr = std::to_string(idx++) + "."; if (idxStr.length() < 4) idxStr.resize(4, ' ');
            std::string tStr = truncate(s.title, 25); tStr.resize(26, ' ');
            std::string aStr = truncate(s.artist, 18); aStr.resize(19, ' ');
            std::string alStr = truncate(s.album, 18); alStr.resize(19, ' ');
            std::string timeStr = formatDuration(s.duration);

            printColoredTableRow(idxStr, tStr, aStr, alStr, timeStr, WIDTH);
            
            if (idx > 20) {
                 drawRow("... (and " + std::to_string(list.size() - 20) + " more) ...");
                 break;
            }
        }
    }
    drawFooter();
}

// --- 4. HIỂN THỊ HISTORY ---
void MusicView::displayHistory(std::stack<Song> historyCopy){
    drawHeader("PLAYBACK HISTORY (Recently Played)");

    if (historyCopy.empty()) {
        std::string msg = "[!] HISTORY IS EMPTY - NO SONGS PLAYED YET";
        int padding = (WIDTH - 2 - msg.length()) / 2;
        std::cout << CYAN << "   |" << std::string(padding, ' ') << RED << msg << RESET 
                  << std::string(WIDTH - 2 - padding - msg.length(), ' ') << CYAN << "|" << RESET << "\n";
    } else {
        std::string header = "  #   | Title                    | Artist            | Album             | Time";
        header.resize(WIDTH - 2, ' ');
        std::cout << CYAN << "   |" << BOLD << header << RESET << CYAN << "|" << RESET << "\n";
        drawLine();

        int idx = 1;
        while (!historyCopy.empty()) {
            Song s = historyCopy.top();

            std::string idxStr = std::to_string(idx++) + "."; if (idxStr.length() < 4) idxStr.resize(4, ' ');
            std::string tStr = truncate(s.title, 25); tStr.resize(26, ' ');
            std::string aStr = truncate(s.artist, 18); aStr.resize(19, ' ');
            std::string alStr = truncate(s.album, 18); alStr.resize(19, ' ');
            std::string timeStr = formatDuration(s.duration);

            printColoredTableRow(idxStr, tStr, aStr, alStr, timeStr, WIDTH);

            historyCopy.pop();
        }
    }
    drawFooter();
}
void MusicView::displayCurrentPlayback(std::queue<Song> priorityQ, const std::list<Song>& mainQ) {
    #ifdef _WIN32
        std::system("cls");
    #else
        std::system("clear");
    #endif

    drawHeader("FULL PLAYBACK QUEUE STATUS");

    if (priorityQ.empty() && mainQ.empty()) {
        displayMessage("The queue is currently empty.");
        drawFooter();
        return;
    }

    // Header chung cho cả 2 bảng: ID dời ra sau cột Time
    std::string header = "  #   | Title                    | Artist            | Album             | Time  | ID";
    header.resize(WIDTH - 2, ' ');

    // --- PHẦN 1: PRIORITY QUEUE (Sửa lỗi tại đây) ---
    if (!priorityQ.empty()) {
        // Sử dụng std::string() để bọc Macro màu sắc đầu tiên
        std::string priorityLabel = std::string(BOLD) + MAGENTA + ">>> PRIORITY QUEUE (Play Next)" + RESET;
        drawRow(priorityLabel);
        
        std::cout << CYAN << "   |" << BOLD << header << RESET << CYAN << "|" << RESET << "\n";
        drawLine();

        int idx = 1;
        while (!priorityQ.empty()) {
            Song s = priorityQ.front();
            std::string idxStr = std::to_string(idx++) + "."; idxStr.resize(4, ' ');
            std::string tStr = truncate(s.title, 25); tStr.resize(26, ' ');
            std::string aStr = truncate(s.artist, 18); aStr.resize(19, ' ');
            std::string alStr = truncate(s.album, 18); alStr.resize(19, ' ');
            
            // Format: Time ở trước, ID ở sau cùng
            std::string lastCol = formatDuration(s.duration) + "  | [" + std::to_string(s.id) + "]";

            printColoredTableRow(idxStr, tStr, aStr, alStr, lastCol, WIDTH);
            priorityQ.pop();
        }
        std::cout << CYAN << "   |" << std::string(WIDTH - 2, ' ') << "|\n" << RESET;
    }

    // --- PHẦN 2: MAIN QUEUE ---
    if (!mainQ.empty()) {
        // Sử dụng std::string() để tránh lỗi "expression must have integral type"
        std::string mainLabel = std::string(BOLD) + BLUE + ">>> MAIN QUEUE (Standard)" + RESET;
        drawRow(mainLabel);

        std::cout << CYAN << "   |" << BOLD << header << RESET << CYAN << "|" << RESET << "\n";
        drawLine();

        int idx = 1;
        for (const auto& s : mainQ) {
            std::string idxStr = std::to_string(idx++) + "."; idxStr.resize(4, ' ');
            std::string tStr = truncate(s.title, 25); tStr.resize(26, ' ');
            std::string aStr = truncate(s.artist, 18); aStr.resize(19, ' ');
            std::string alStr = truncate(s.album, 18); alStr.resize(19, ' ');
            
            std::string lastCol = formatDuration(s.duration) + "  | [" + std::to_string(s.id) + "]";

            printColoredTableRow(idxStr, tStr, aStr, alStr, lastCol, WIDTH);

            if (idx > 10) { 
                drawRow("... (and more songs in main queue) ...");
                break;
            }
        }
    }
    drawFooter();
}