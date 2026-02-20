#ifndef PLAYBACK_HISTORY_H
#define PLAYBACK_HISTORY_H

#include "Song.hpp"
#include <stack>

class PlaybackHistory {
private:
    std::stack<Song> historyStack; // Part 3: LIFO structure

public:
    void pushToHistory(const Song& song);
    Song playPreviousSong(); // Pop and return
    bool isEmpty() const;
    std::stack<Song> getHistory(){return historyStack;}
};
#endif