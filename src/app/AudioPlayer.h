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

private:
    bool ready_{false};
    Sound move_{};
    Sound rotate_{};
    Sound softDrop_{};
    Sound hardDrop_{};
    Sound lineClear_{};

    [[nodiscard]] static std::string audioPath(const char* fileName);
    [[nodiscard]] Sound loadSound(const char* fileName) const;
    void play(Sound sound) const;
};

} // namespace tetris::app
