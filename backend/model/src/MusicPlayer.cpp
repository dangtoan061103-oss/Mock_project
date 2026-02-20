#include "MusicPlayer.hpp"
#include <set>
#include <iostream>
#include <vector>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QAudioDevice>
#include <QMediaDevices>
#include <QUrl>
#include <QDir>
#include <QFileInfo>

MusicPlayer::MusicPlayer(QObject *parent) : QObject(parent) { 
    m_player = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    

    m_audioOutput->setDevice(QMediaDevices::defaultAudioOutput());
    
    m_player->setAudioOutput(m_audioOutput);
    
    currentVolume = 100; // Thử để volume cao hẳn lên để test
    m_audioOutput->setVolume(1.0); // 1.0 là mức tối đa của Qt
    
    connect(m_player, &QMediaPlayer::mediaStatusChanged, this, &MusicPlayer::handleMediaStatusChanged);
    std::cout << "[SYSTEM]: Audio Device: " << m_audioOutput->device().description().toStdString() << std::endl;
}
MusicPlayer::~MusicPlayer() {}
void MusicPlayer::handleMediaStatusChanged(QMediaPlayer::MediaStatus status) {
    if (status == QMediaPlayer::EndOfMedia) {
        std::cout << "\n[EVENT]: Music finished. Preparing next track...\n";
        resetAudioToNormal();
        nextSong(); 
        if (currentSong.id != 0) {
            playPhysicalFile(currentSong.title);
        }
    }
}


void MusicPlayer::loadData(const std::vector<Song>& songs) {
    library.loadLibrary(songs);
}

void MusicPlayer::selectAndPlaySong(int songID) {
    Song* found = library.findSongByID(songID);
    if (!found) return;

    if (isPlaying) history.pushToHistory(currentSong);

    currentSong = *found;
    isPlaying = true;

    playPhysicalFile(currentSong.title);
    playbackQueue.addSong(*found);
}

void MusicPlayer::selectAndPlaySong(const std::string& title) {
    Song* found = library.findSongByTitle(title);
    if (!found) return;

    // 1. If playing, push to History
    if (isPlaying) {
        history.pushToHistory(currentSong);
    }

    // 2. Set new song
    currentSong = *found;
    isPlaying = true;

    playPhysicalFile(currentSong.title);
    // 3. Add to PlaybackQueue
    playbackQueue.addSong(*found);
}

void MusicPlayer::addAlbumToQueue(const std::string& albumName){
    // 1. Tìm tất cả bài hát thuộc album từ Library
    std::vector<Song*> songs = library.findSongsByAlbum(albumName);

    // 2. Add từng bài vào Queue
    for (const auto* s : songs) {
        if (s) { // Kiểm tra pointer cho chắc chắn
            playbackQueue.addSong(*s);
        }
    }
    std::cout << "Integrated Function: Added " << songs.size() 
              << " songs from album '" << albumName << "' to the queue.\n";
}

// === Part 3: Play Next Queue && Previous Song && smartShuffle ===
void MusicPlayer::queueNext(int songID) {


    Song* s = library.findSongByID(songID);
    if (s) {
        playNextQueue.push(*s); // FIFO: Add to back
    }
}

void MusicPlayer::nextSong() {
    // 1. Lưu bài hiện tại vào lịch sử nếu đang phát
    if (isPlaying && currentSong.id != 0) {
        history.pushToHistory(currentSong);
    }

    bool foundNext = false;

    // 2. ƯU TIÊN 1: Play Next Queue
    if (!playNextQueue.empty()) {
        currentSong = playNextQueue.front();
        playNextQueue.pop();
        foundNext = true;
        std::cout << "  [PLAYER]: Playing from Priority Queue: " << currentSong.title << "\n";
    }
    // 3. ƯU TIÊN 2: Playback Queue
    else if (!playbackQueue.isEmpty()) { 
        currentSong = playbackQueue.getList().front(); 
        // Ép kiểu để xóa bài khỏi list (Bạn nên cân nhắc thêm hàm removeFront vào class PlaybackQueue nhé)
        const_cast<std::list<Song>&>(playbackQueue.getList()).pop_front(); 
        foundNext = true;
        std::cout << "[PLAYER]: Playing from Main Queue: " << currentSong.title << "\n";
    }

    // 4. Xử lý kết quả tìm kiếm
    if (foundNext) {
        isPlaying = true;
        // QUAN TRỌNG: Gọi phát nhạc thực tế tại đây!
        playPhysicalFile(currentSong.title); 
    } else {
        // Hết nhạc hoàn toàn
        isPlaying = false;
        currentSong.id = 0;
        m_player->stop(); // Dừng player Qt
        std::cout << "[PLAYER]: Playlist Ended.\n";
    }
}

void MusicPlayer::startPlay() {
    if (currentSong.id == 0 || !isPlaying) {
        nextSong();
    }

}

void MusicPlayer::PlayPrevious(){
// 1. Kiểm tra xem có lịch sử không
if (history.isEmpty()) {
        std::cout << "[PLAYER]: History is empty. Cannot go back.\n";
        return;
    }    
    // 2. Lấy bài cũ từ History ra
    Song prevSong = history.playPreviousSong(); // Pop từ Stack

    // 3. LOGIC QUAN TRỌNG MÀ BẠN HỎI:
    if (isPlaying) { // isPlaying là biến check xem có đang hát ko
        playbackQueue.push_front(currentSong);
    }

    // 4. Set bài cũ làm bài hiện tại
    currentSong = prevSong; 
    isPlaying = true;
    
}

void MusicPlayer::playShuffleNext(){
    int nextID = shuffleManager.getNextSongID();
    //if(nextID != -1) selectAndPlaySong(nextID);
    playNextQueue = std::queue<Song>();
    queueNext(nextID);
}
std::vector<Song> MusicPlayer ::checkListShuffle(){ 
    std::vector<Song> resultList;
        // 1. Lấy list ID từ bộ trộn
    std::vector<int> ids = shuffleManager.getShuffleList();

    // 2. Duyệt qua từng ID và tìm bài hát tương ứng trong kho
    for (int id : ids) {
        Song* s = library.findSongByID(id); // Hàm tìm kiếm O(1)
        if (s != nullptr) {
            resultList.push_back(*s); // Copy dữ liệu bài hát vào list kết quả
        }
    }
    return resultList;
}


// === Part 4: Smart Playlist (BFS) ===
const std::list<Song>& MusicPlayer::setPlaybackQueue(const PlaybackQueue& newQueue){ 
        playbackQueue = newQueue;
        return playbackQueue.getList();
}

PlaybackQueue MusicPlayer::generateSmartPlaylist(const Song& startSong, const MusicLibrary& library, int maxSize) {
    PlaybackQueue resultQueue;
    
    // 1. Cấu trúc dữ liệu cho BFS
    std::queue<const Song*> bfsQueue; // Hàng đợi chứa các bài hát cần "khám phá"
    std::set<int> visitedIDs;         // Set chứa các ID đã thêm để không trùng lặp

    // 2. Khởi tạo với bài hát gốc (Start Song)
    const Song* root = library.findSongByID(startSong.id);
    if (!root) return resultQueue; // Nếu không tìm thấy bài gốc trong kho thì trả về rỗng

    bfsQueue.push(root);
    visitedIDs.insert(root->id);
    
    // Thêm bài gốc vào playlist kết quả luôn (hoặc không tùy logic, ở đây ta thêm vào)
    resultQueue.addSong(*root);

    // 3. Vòng lặp BFS (Chạy khi còn hàng đợi VÀ chưa đủ số lượng)
    while (!bfsQueue.empty() && (int)resultQueue.getList().size() < maxSize) {
        // Lấy bài hát hiện tại ra để xét
        const Song* current = bfsQueue.front();
        bfsQueue.pop();

        // --- TÌM HÀNG XÓM (NEIGHBORS) ---
        
        // Nhóm 1: Các bài hát cùng Ca sĩ (Artist)
        std::vector<Song*> artistNeighbors = library.findSongsByArtist(current->artist);
        
        // Nhóm 2: Các bài hát cùng Album
        std::vector<Song*> albumNeighbors = library.findSongsByAlbum(current->album);

        // Gộp chung 2 nhóm này vào một vector để duyệt cho gọn
        std::vector<Song*> allNeighbors = artistNeighbors;
        allNeighbors.insert(allNeighbors.end(), albumNeighbors.begin(), albumNeighbors.end());

        // --- DUYỆT HÀNG XÓM ---
        for (const auto* neighbor : allNeighbors) {
            // Kiểm tra: Nếu bài này CHƯA từng được thêm vào (check trong Set)
            if (visitedIDs.find(neighbor->id) == visitedIDs.end()) {
                
                // Double check size trước khi thêm
                if ((int)resultQueue.getList().size() >= maxSize) break;

                // 1. Đánh dấu đã thăm
                visitedIDs.insert(neighbor->id);
                
                // 2. Thêm vào Queue duyệt BFS (để tí nữa tìm tiếp bạn của bài này)
                bfsQueue.push(neighbor);
                
                // 3. Thêm vào kết quả trả về
                resultQueue.addSong(*neighbor);
            }
        }
    }

    return resultQueue;
}

void MusicPlayer::removeSongNextQueues(int songID) {
    // 1. Xóa khỏi PlaybackQueue (Dùng hàm xịn bạn vừa viết)
    playbackQueue.removeSong(songID); 

    // 2. Xóa khỏi Play Next Queue (Vẫn phải dùng cách thủ công vì std::queue không có remove_if)
    std::queue<Song> tempQueue;
    bool foundInPriority = false;

    while (!playNextQueue.empty()) {
        Song s = playNextQueue.front();
        playNextQueue.pop();

        if (s.id != songID) {
            tempQueue.push(s);
        } else {
            foundInPriority = true;
        }
    }
    playNextQueue = tempQueue;

    // Log kết quả
    if (foundInPriority) {
        std::cout << "  [PLAYER]: Removed song ID " << songID << " from Priority Queue.\n";
    } 
}
void MusicPlayer::playPhysicalFile(const std::string& title) {
    m_player->stop(); // Ép player dừng hẳn bài cũ/trạng thái cũ

    QString path = "../backend/music/" + QString::fromStdString(title) + ".mp3";
    QFileInfo fileInfo(path);
    
    if (!fileInfo.exists()) {
        std::cerr << "[ERROR]: File not found: " << fileInfo.absoluteFilePath().toStdString() << std::endl;
        return;
    }

    m_player->setSource(QUrl::fromLocalFile(fileInfo.absoluteFilePath()));
    
    // Đảm bảo audio output được kết nối lại (đề phòng bị ngắt khi stop)
    m_player->setAudioOutput(m_audioOutput);
    m_audioOutput->setVolume(currentVolume / 128.0);

    m_player->play();

    // In debug để kiểm tra xem nó có nhảy lên State 1 (Playing) không
    std::cout << "[DEBUG]: Command 'play' sent for: " << title << std::endl;
}
void MusicPlayer::togglePause() {

    if (currentSong.id == 0 || m_player->playbackState() == QMediaPlayer::StoppedState) {
        if (!playbackQueue.isEmpty() || !playNextQueue.empty()) {
            nextSong();
            if (currentSong.id != 0) playPhysicalFile(currentSong.title);
            return;
        }
    }

    if (m_player->playbackState() == QMediaPlayer::PlayingState) {
        m_player->pause();
        isPlaying = false;
    } else {
        m_player->play();
        isPlaying = true;
    }
}

bool MusicPlayer::isPaused() {
    return m_player->playbackState() == QMediaPlayer::PausedState;
}

void MusicPlayer::setVolume(int volume) {
    if (volume < 0) volume = 0;
    if (volume > 128) volume = 128;
    
    currentVolume = volume;
    m_audioOutput->setVolume(currentVolume / 128.0); 
}
void MusicPlayer::adjustVolume(int delta) {
    setVolume(currentVolume + delta);
}

int MusicPlayer::getVolume() const {
    return currentVolume;
}

void MusicPlayer::resetAudioToNormal() {
    m_playbackRate = 1.0f;
    m_player->setPlaybackRate(1.0f);
}

void MusicPlayer::toggleSpeedX2() {
    if (m_player->playbackState() != QMediaPlayer::PlayingState) return;

    // Thay đổi tốc độ cực mượt, không cần reset driver như SDL
    m_playbackRate = (m_playbackRate == 1.0f) ? 2.0f : 1.0f;
    m_player->setPlaybackRate(m_playbackRate);
    
    std::cout << "[SYSTEM]: Speed set to x" << m_playbackRate << std::endl;
}
