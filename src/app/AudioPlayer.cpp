#include "AudioPlayer.h"

#include <string>

namespace tetris::app {

namespace {

[[nodiscard]] std::string pathJoin(const std::string& base, const char* suffix)
{
    if (base.empty() || base.back() == '/') {
        return base + suffix;
    }

    return base + "/" + suffix;
}

} // namespace

AudioPlayer::AudioPlayer()
{
    InitAudioDevice();
    ready_ = IsAudioDeviceReady();

    move_ = loadSound("tick_001.ogg");
    rotate_ = loadSound("switch_002.ogg");
    softDrop_ = loadSound("drop_001.ogg");
    hardDrop_ = loadSound("drop_004.ogg");
    lineClear_ = loadSound("confirmation_001.ogg");
}

AudioPlayer::~AudioPlayer()
{
    if (!ready_) {
        return;
    }

    UnloadSound(move_);
    UnloadSound(rotate_);
    UnloadSound(softDrop_);
    UnloadSound(hardDrop_);
    UnloadSound(lineClear_);
    CloseAudioDevice();
}

void AudioPlayer::playMove()
{
    play(move_);
}

void AudioPlayer::playRotate()
{
    play(rotate_);
}

void AudioPlayer::playSoftDrop()
{
    play(softDrop_);
}

void AudioPlayer::playHardDrop()
{
    play(hardDrop_);
}

void AudioPlayer::playLineClear()
{
    play(lineClear_);
}

std::string AudioPlayer::audioPath(const char* fileName)
{
    const std::string relativePath = pathJoin("assets/audio", fileName);
    const std::string appPath = pathJoin(GetApplicationDirectory(), relativePath.c_str());

    if (FileExists(appPath.c_str())) {
        return appPath;
    }

    return relativePath;
}

Sound AudioPlayer::loadSound(const char* fileName) const
{
    if (!ready_) {
        return Sound{};
    }

    return LoadSound(audioPath(fileName).c_str());
}

void AudioPlayer::play(Sound sound) const
{
    if (!ready_ || sound.frameCount == 0) {
        return;
    }

    PlaySound(sound);
}

} // namespace tetris::app
