#ifndef PLAYBACK_QUEUE_H
#define PLAYBACK_QUEUE_H

#include "Song.hpp"
#include <list>

class PlaybackQueue {
private:
    std::list<Song> queue; // Part 1: std::list for dynamic queue

public:
    void addSong(const Song& song);
    void removeSong(int songID);
    Song getCurrentSong() const;
    void playNext(); 
    void push_front(const Song& song);
    bool isEmpty() const { return queue.empty(); }
    //void removeFront(){queue.pop_front();}
    const std::list<Song>& getList() const { return queue; }
};
#endif