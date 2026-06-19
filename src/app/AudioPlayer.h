#pragma once

#include "raylib.h"

#include <string>

namespace tetris::app {

class AudioPlayer {
public:
    AudioPlayer();
    ~AudioPlayer();

    AudioPlayer(const AudioPlayer&) = delete;
    AudioPlayer& operator=(const AudioPlayer&) = delete;

    void playMove();
    void playRotate();
    void playSoftDrop();
    void playHardDrop();
    void playLineClear();
    void updateMusic(bool shouldPlay);
    void toggleMute();
    [[nodiscard]] bool isMuted() const;

private:
    bool ready_{false};
    bool muted_{false};
    bool musicPlaying_{false};
    bool musicStarted_{false};
    Sound move_{};
    Sound rotate_{};
    Sound softDrop_{};
    Sound hardDrop_{};
    Sound lineClear_{};
    Music music_{};

    [[nodiscard]] static std::string audioPath(const char* fileName);
    [[nodiscard]] Sound loadSound(const char* fileName) const;
    [[nodiscard]] Music loadMusic(const char* fileName) const;
    void applyMuteState();
    void setMusicPlaying(bool shouldPlay);
    void play(Sound sound) const;
};

} // namespace tetris::app
