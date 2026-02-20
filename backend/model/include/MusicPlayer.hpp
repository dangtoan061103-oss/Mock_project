#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include "MusicLibrabry.hpp"
#include "PlaybackQueue.hpp"
#include "PlaybackHistory.hpp"
#include "ShuffleManager.hpp"
#include <queue> 
#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>

class MusicPlayer : public QObject {
    Q_OBJECT

private:
    MusicLibrary library;
    PlaybackQueue playbackQueue;
    PlaybackHistory history;
    ShuffleManager shuffleManager;

    QMediaPlayer* m_player;
    QAudioOutput* m_audioOutput;
    
    std::queue<Song> playNextQueue; 

    Song currentSong;
    bool isPlaying;
    float m_playbackRate = 1.0f; 
    int currentVolume;
private slots:
    void handleMediaStatusChanged(QMediaPlayer::MediaStatus status);
public:

    explicit MusicPlayer(QObject *parent = nullptr); 

    void loadData(const std::vector<Song>& songs);
    void addAlbumToQueue(const std::string& albumName);

    // Part 2: Searching
    void selectAndPlaySong(int songID);
    void selectAndPlaySong(const std::string& title);
    bool isHistoryEmpty(void){ return history.isEmpty();}
    std::stack<Song> getHistoryStack(){return history.getHistory();}
    void removeSongNextQueues(int songID);
    // Part 3: Previous && Next && Shuffle
    void PlayPrevious(void);
    void queueNext(int songID);
    void nextSong(void);

    void enableShuffleMode(){ shuffleManager.prepareShuffle(library.getAllSongs());}
    void playShuffleNext(void);
    
    // Part 4: Smart List
    const std::list<Song>& setPlaybackQueue(const PlaybackQueue& newQueue);
    PlaybackQueue generateSmartPlaylist(const Song& startSong, const MusicLibrary& library, int maxSize);

    // Utilities && helpers
    Song getCurrentSong() const { return currentSong; }
    MusicLibrary& getLibrary(){return library;}
    std::list<Song> getCurrentQueue(){ return playbackQueue.getList();}
    std::queue<Song> getNextQueue(){return playNextQueue;}
    std::vector<Song> checkListShuffle();
    bool getIsPlaying() const { return isPlaying; }
    bool isNextQueueEmpty() { return playNextQueue.empty(); }
    void startPlay();
    void playPhysicalFile(const std::string& title);

    void togglePause(); 
    bool isPaused();    

    void setVolume(int volume);
    int getVolume() const;
    void adjustVolume(int delta); 

    void toggleSpeedX2();         
    void resetAudioToNormal(); 
    bool getIsX2Mode() const { return m_playbackRate > 1.0f; }
    virtual ~MusicPlayer();

};
#endif