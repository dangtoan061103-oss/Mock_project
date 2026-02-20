#ifndef MUSIC_LIBRARY_H
#define MUSIC_LIBRARY_H

#include "Song.hpp"
#include <vector>
#include <map>
#include <unordered_map>
#include <string>

class MusicLibrary {
private:
    std::vector<Song> songs; // Part 1: Main storage

    // Part 2: Indexing
    std::unordered_map<int, Song*> songIndexByID; // O(1) Search
    std::map<std::string, Song*> songIndexByTitle; // Sorted Search
    std::unordered_map<std::string, std::vector<Song*>> artistIndex; // Advanced Challenge

public:
    void loadLibrary(const std::vector<Song>& newSongs);
    
    Song* findSongByID(int id) const;
    Song* findSongByTitle(const std::string& title) const;
    
    // Trả về danh sách bài hát của Artist (dùng cho BFS Part 4)
    std::vector<Song*> findSongsByArtist(const std::string& artist) const;
    
    // Helper function cho Part 1 (addAlbumToQueue) và BFS Part 4
    std::vector<Song*> findSongsByAlbum(const std::string& album) const;
    
    const std::vector<Song>& getAllSongs() const { return songs; }
};
#endif