#include "PlaybackQueue.hpp"
#include <iostream>
void PlaybackQueue::addSong(const Song& song) {
    queue.push_back(song);
}

void PlaybackQueue::removeSong(int songID) {
    // std::list::remove_if rất hiệu quả
    queue.remove_if([songID](const Song& s) {
        std::cout << "  [PLAYER]: Removed song ID " << songID << " from Main Queue.\n";
        return s.id == songID;
    });
}

Song PlaybackQueue::getCurrentSong() const {
    if (!queue.empty()) return queue.front();
    return Song{0, "", "", "", 0}; // Dummy return
}
void PlaybackQueue::push_front(const Song& song){
    queue.push_front(song);
}
void PlaybackQueue::playNext() {
    if (!queue.empty()) {
        queue.pop_front();
    }
}