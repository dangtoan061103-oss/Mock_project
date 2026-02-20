#ifndef MUSIC_CONTROLLER_H
#define MUSIC_CONTROLLER_H

#include "MusicPlayer.hpp"
#include "MusicView.hpp"
#include <limits>
#include <stack>
#include <chrono>   
#include <thread>
class MusicController {
private:
    MusicPlayer player;
    MusicView view;

    void clearInputBuffer() {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

public:
    MusicController() = default;
    void initialize(const std::vector<Song>& data);

    //-----------UI DELEGATION--------------
    void renderHeader(std::string text);
    void renderInputPrompt(std::string text);
    void renderFooter();
    void renderLibrary(); // Main gọi hàm này, Controller sẽ lấy dữ liệu đưa cho View vẽ
    void showMenu(){view.showMainMenu();}


    //----------ACTION DELEGATION-----------    
    void userPlayQueue(); 

    void userSelectSong(int id);
    void userSelectSong(const std::string& title);
    void userAddAlbum(std::string album);
    void userAddNextSong(int songID);
    void PlayNextSong(void);
    void PlayPreviousSong(void);
    void startShuffle(void);
    void nextShuffle(void);
    void createSmartMix(int startId, int maxSize);
    void runAutoPlaySimulation();
    void playPreviousWithSimulation();
    void userRemoveSong(int id);

    void handleSearchAndPlay(const std::string& inputName);

    void userTogglePlayPause();

    void increaseVolume();
    void decreaseVolume();
    void handleX2Button();
    void updateView();

};
#endif