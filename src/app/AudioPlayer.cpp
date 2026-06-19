#include "AudioPlayer.h"

#include <string>

namespace tetris::app {

namespace {

constexpr float MusicVolume = 1.0F;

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
    TraceLog(LOG_INFO, "AUDIO: tetris audio device ready: %s", ready_ ? "true" : "false");

    move_ = loadSound("tick_001.ogg");
    rotate_ = loadSound("switch_002.ogg");
    softDrop_ = loadSound("drop_001.ogg");
    hardDrop_ = loadSound("drop_004.ogg");
    lineClear_ = loadSound("confirmation_001.ogg");
    music_ = loadMusic("music_loop.ogg");

    if (ready_ && music_.stream.buffer != nullptr) {
        music_.looping = true;
        SetMusicVolume(music_, MusicVolume);
        TraceLog(LOG_INFO, "AUDIO: background music ready, length %.2f seconds", GetMusicTimeLength(music_));
    }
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
    UnloadMusicStream(music_);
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

void AudioPlayer::updateMusic(bool shouldPlay)
{
    if (!ready_ || music_.stream.buffer == nullptr) {
        return;
    }

    setMusicPlaying(shouldPlay);

    if (musicPlaying_) {
        UpdateMusicStream(music_);
    }
}

void AudioPlayer::toggleMute()
{
    muted_ = !muted_;
    applyMuteState();
}

bool AudioPlayer::isMuted() const
{
    return muted_;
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

Music AudioPlayer::loadMusic(const char* fileName) const
{
    if (!ready_) {
        return Music{};
    }

    const std::string path = audioPath(fileName);
    TraceLog(LOG_INFO, "AUDIO: loading background music from %s", path.c_str());
    TraceLog(LOG_INFO, "AUDIO: background music file exists: %s", FileExists(path.c_str()) ? "true" : "false");
    return LoadMusicStream(path.c_str());
}

void AudioPlayer::applyMuteState()
{
    if (!ready_ || music_.stream.buffer == nullptr) {
        return;
    }

    SetMusicVolume(music_, muted_ ? 0.0F : MusicVolume);
}

void AudioPlayer::setMusicPlaying(bool shouldPlay)
{
    if (shouldPlay == musicPlaying_) {
        return;
    }

    musicPlaying_ = shouldPlay;

    if (musicPlaying_) {
        if (!musicStarted_) {
            TraceLog(LOG_INFO, "AUDIO: starting background music");
            PlayMusicStream(music_);
            musicStarted_ = true;
        } else {
            TraceLog(LOG_INFO, "AUDIO: resuming background music");
            ResumeMusicStream(music_);
        }
        return;
    }

    TraceLog(LOG_INFO, "AUDIO: pausing background music");
    PauseMusicStream(music_);
}

void AudioPlayer::play(Sound sound) const
{
    if (!ready_ || muted_ || sound.frameCount == 0) {
        return;
    }

    PlaySound(sound);
}

} // namespace tetris::app
