#ifndef SHUFFLE_MANAGER_H
#define SHUFFLE_MANAGER_H

#include "Song.hpp"
#include <vector>
#include <set>

class ShuffleManager {
private:
    std::vector<int> currentShuffleList;
    std::set<int> playedIDs; // Part 3: Set to track played songs in cycle
    size_t currentIndex;

public:
    ShuffleManager();
    void prepareShuffle(const std::vector<Song>& allSongs);
    int getNextSongID(); // Logic skip if in set
    std::vector<int> getShuffleList(){ return currentShuffleList;}
};
#endif