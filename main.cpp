#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <set>
//#include<QApplication>
#include <QCoreApplication>
#include <QQmlContext>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

// Include đầy đủ các module
#include "Song.hpp"
#include "MusicLibrabry.hpp"
#include "PlaybackQueue.hpp"
#include "MusicViewModel.hpp"
#include "PlaybackHistory.hpp"
#include "MusicPlayer.hpp"
#include "MusicController.hpp"
#include <qt6/QtCore/qcoreapplication.h>
#include <qt6/QtGui/qguiapplication.h>
#include <qt6/QtGui/qguiapplication.h>



// =================================================================================
// MAIN FUNCTION - TEST SCENARIOS
// =================================================================================
void clearBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// int main(int argc, char *argv[]){
//      QGuiApplication app(argc, argv);

//     QQmlApplicationEngine engine;

//     engine.load(QUrl(QStringLiteral("qrc:/views/UI_MusicPlayer.qml")));

//     if (engine.rootObjects().isEmpty())
//         return -1;

//     return app.exec();
// }
int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    MusicViewModel vm;
    //QApplication app(argc, argv);
    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty("musicVM", &vm);
    QCoreApplication a(argc, argv);
    qputenv("QT_LOGGING_RULES", "qt.multimedia.ffmpeg.debug=false");
    std::vector<Song> database = {
        {1, "Shape of You", "Ed Sheeran", "a", 240},
        {2, "Castle on the Hill", "Ed Sheeran", "a", 260},
        {3, "Perfect", "Ed Sheeran", "a", 250},
        {4, "Starboy", "The Weeknd", "b", 220},
        {5, "I Feel It Coming", "The Weeknd", "b", 230},
        {6, "Blinding Lights", "The Weeknd", "a", 200},
        {7, "Save Your Tears", "The Weeknd", "b", 215},
        {8, "Numb", "Linkin Park", "a", 190},
        {9, "In the End", "Linkin Park", "b", 216},
        {10, "Faint", "Linkin Park", "b", 162},
        {11, "Rolling in the Deep", "Adele", "a", 228},
        {12, "Someone Like You", "Adele", "a", 285},
        {13, "Believer", "Imagine Dragons", "a", 204},
        {14, "Thunder", "Imagine Dragons", "a", 187},
        {15, "Radioactive", "Imagine Dragons", "a", 186}
    };
    vm.updateDataFromDatabase(database);
    // 2. Khởi tạo
    MusicController controller;
    controller.initialize(database);
    int choice = -1;
    bool isRunning = true;

    // 3. Vòng lặp chính (CONTROL FLOW)
    while (isRunning) {
        // A. Hiển thị Menu (Nhờ Controller bảo View vẽ)
        a.processEvents();
        controller.showMenu();

        // B. Nhận Input
        if (!(std::cin >> choice)) {
            std::cout << "Invalid Input!\n";
            std::cin.clear(); clearBuffer();
            continue;
        }

        // C. Xử lý luồng (ROUTING)
        std::cout << "\n"; // Xuống dòng cho đẹp

        switch (choice) {
            case 1: 
                // Main quyết định hiển thị Library
                controller.renderLibrary(); 
                break;

            case 2: {
                int id;
                // Main nhờ Controller vẽ cái khung nhập liệu đẹp
                controller.renderHeader("PLAY BY ID");
                controller.renderInputPrompt("Enter Song ID");
                std::cin >> id;
                controller.renderFooter(); // Đóng khung
                
                // Main ra lệnh thực thi
                controller.userSelectSong(id);
                QCoreApplication::processEvents();
                break;
            }

            case 3: {
                std::string title;
                controller.renderHeader("SEARCH BY TITLE");
                controller.renderInputPrompt("Enter Title");
                clearBuffer();
                std::getline(std::cin, title);
                controller.renderFooter();

                controller.userSelectSong(title);
                break;
            }

            case 4: {
            int removeID;
            if (std::cin >> removeID) {
                controller.userRemoveSong(removeID);
                clearBuffer();
            } else {
                // Xử lý lỗi nhập liệu
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid Input!\n";
            }
            break;
            }
            case 5: {
                controller.userPlayQueue(); 
                clearBuffer();
                break;
            }
            case 6: {
                std::string album;
                controller.renderHeader("ADD ALBUM");
                controller.renderInputPrompt("Album Name");
                clearBuffer();
                std::getline(std::cin, album);
                controller.renderFooter();
                controller.userAddAlbum(album);
                break;
            }

            case 7: {
                int id;
                controller.renderHeader("ADD PRIORITY");
                controller.renderInputPrompt("Song ID");
                std::cin >> id;
                controller.renderFooter();

                controller.userAddNextSong(id);
                break;
            }

            case 8: {
                controller.PlayNextSong();

                for(int i=0; i<10; i++) {
                    QCoreApplication::processEvents();
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                }
                break;
            }

            case 9: 
            controller.playPreviousWithSimulation();
            
            // Xóa buffer để tránh trôi lệnh sau khi Simulation kết thúc
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;

            case 10: 
                controller.renderHeader("SHUFFLE MODE");
                controller.startShuffle(); 
                break;

            case 11: 
                controller.renderHeader("NEXT RANDOM");
                controller.nextShuffle(); 
                break;

            case 12: {
                int id, size;
                controller.renderHeader("SMART MIX");
                controller.renderInputPrompt("Seed ID: ");
                std::cin >> id;
                controller.renderFooter();
                controller.renderInputPrompt("Size: ");
                std::cin >> size;
                controller.renderFooter();
                controller.createSmartMix(id,size);
                break;
            }
            case 13:{
                controller.runAutoPlaySimulation();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
            case 14:{
                controller.renderHeader("PLAY / PAUSE");
                controller.userTogglePlayPause();
                break;
            }
            case 15:{
                controller.increaseVolume();
            }
                break;
            case 16:{
                controller.decreaseVolume();
                break;
            }
            case 17:{
                controller.handleX2Button();
                break;
            }
            case 0:
                controller.renderHeader("SYSTEM SHUTDOWN");
                isRunning = false;
                break;

            default:
                std::cout << "Unknown command!\n";
        }


        if (isRunning) {
            std::cout << "\n   (Press Enter to continue)";
            clearBuffer();
            if (choice != 3 && choice != 5) std::cin.get(); 
        }
    }

    return 0;
}
