#pragma once
#include <string>
using namespace std;

    struct Song{
        int id;
        string title;
        string artist;
        string album;
        int duration;

        bool operator==(const Song& other){return (id == other.id);}
    };
