#include "PlaybackHistory.hpp"

void PlaybackHistory::pushToHistory(const Song& song) {
    historyStack.push(song);
}

Song PlaybackHistory::playPreviousSong() {
    if (historyStack.empty()) return Song{0, "", "", "", 0};
    
    Song prev = historyStack.top();
    historyStack.pop();
    return prev;
}

bool PlaybackHistory::isEmpty() const {
    return historyStack.empty();
}