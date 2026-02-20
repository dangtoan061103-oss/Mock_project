#ifndef MUSICVIEWMODEL_H
#define MUSICVIEWMODEL_H

#include <QObject>
#include <QVariantList>
#include "Song.hpp"

class MusicViewModel : public QObject {
    Q_OBJECT
    
    Q_PROPERTY(QVariantList songModel READ songModel NOTIFY songModelChanged)
    
    Q_PROPERTY(int currentPlayingID READ currentPlayingID NOTIFY currentPlayingIDChanged)

public:
    explicit MusicViewModel(QObject *parent = nullptr);

    QVariantList songModel() const { return m_songModel; }
    int currentPlayingID() const { return m_currentPlayingID; }
    void updateDataFromDatabase(const std::vector<Song>& db);

    Q_INVOKABLE void playSong(int id);

signals:
    void songModelChanged();
    void currentPlayingIDChanged();

private:
    QVariantList m_songModel;
    int m_currentPlayingID = -1; 
};

#endif