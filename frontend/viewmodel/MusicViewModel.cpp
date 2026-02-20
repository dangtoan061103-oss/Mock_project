#include "MusicViewModel.hpp"
#include <QVariantMap>
#include <QDebug>

MusicViewModel::MusicViewModel(QObject *parent) 
    : QObject(parent) 
{
    m_songModel.clear();
}

// Hàm này sẽ được gọi từ main.cpp sau khi bạn có database thực tế
void MusicViewModel::updateDataFromDatabase(const std::vector<Song>& db) {
    m_songModel.clear();
    
    for (const auto& song : db) {
        QVariantMap map;
        map["songId"] = song.id;
        // Sử dụng QString::fromStdString để chuyển đổi từ dữ liệu C++ thuần sang Qt
        map["title"] = QString::fromStdString(song.title);
        map["artist"] = QString::fromStdString(song.artist);
        
        // Chuyển đổi giây (int) sang định dạng phút:giây (string)
        int mins = song.duration / 60;
        int secs = song.duration % 60;
        map["duration"] = QString("%1:%2").arg(mins).arg(secs, 2, 10, QChar('0'));
        
        m_songModel.append(map);
    }
    
    emit songModelChanged();
    qDebug() << "ViewModel: Database synced with" << m_songModel.count() << "songs.";
}

void MusicViewModel::playSong(int id) {
    qDebug() << "IVI Backend: Request to play Song ID:" << id;
    // Ở đây Kiện sẽ gọi tới MusicController hoặc MusicPlayer để phát nhạc thực
}