#include "MusicLibrabry.hpp"
#include <iostream>
void MusicLibrary::loadLibrary(const std::vector<Song>& newSongs) {
    songs = newSongs;
    songIndexByID.clear();
    songIndexByTitle.clear();
    artistIndex.clear();

    // Rebuild Indexes
    for (size_t i = 0; i < songs.size(); ++i) {
        Song* s = &songs[i]; // Lấy địa chỉ ổn định từ vector (giả sử vector ko resize sau này)
        songIndexByID[s->id] = s;
        songIndexByTitle[s->title] = s;
        artistIndex[s->artist].push_back(s);
    }
        std::cout << "------------Initialized Success-----------" << std::endl; 

}

Song* MusicLibrary::findSongByID(int id) const {
    auto it = songIndexByID.find(id);
    return (it != songIndexByID.end()) ? it->second : nullptr; 
}

Song* MusicLibrary::findSongByTitle(const std::string& title) const {
    auto it = songIndexByTitle.find(title);
    return (it != songIndexByTitle.end()) ? it->second : nullptr;
}

std::vector<Song*> MusicLibrary::findSongsByArtist(const std::string& artist) const {
    auto it = artistIndex.find(artist);
    return (it != artistIndex.end()) ? it->second : std::vector<Song*>();
}

std::vector<Song*> MusicLibrary::findSongsByAlbum(const std::string& album) const {
    std::vector<Song*> result;
    for (const auto& song : songs) {
        if (song.album == album) {
            result.push_back(const_cast<Song*>(&song));
        }
    }
    return result;
}