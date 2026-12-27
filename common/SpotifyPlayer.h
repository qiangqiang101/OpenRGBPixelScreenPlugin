/*---------------------------------------------------------*\
| SpotifyPlayer.h                                           |
|                                                           |
|   Reads the current track from the Spotify desktop app    |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <string>
#include <thread>

namespace pixelscreen
{

struct SpotifyTrack
{
    bool         running     = false;
    bool         playing     = false;
    std::string  title;                 // UTF-8
    std::string  artist;
    std::int64_t duration_ms = 0;
    std::int64_t position_ms = 0;       // at sampled_at
    std::chrono::steady_clock::time_point sampled_at;

    std::int64_t PositionAt(std::chrono::steady_clock::time_point now) const
    {
        std::int64_t position = position_ms;
        if (playing)
        {
            position += std::chrono::duration_cast<std::chrono::milliseconds>(now - sampled_at).count();
        }
        return position;
    }
};

/*---------------------------------------------------------*\
| Polls the system's media controls in its own thread, no   |
| Spotify login is needed.                                  |
|   Windows: GlobalSystemMediaTransportControls             |
|   Linux:   playerctl (MPRIS)                              |
\*---------------------------------------------------------*/
class SpotifyPlayer final
{
public:
    ~SpotifyPlayer() { Stop(); }

    void Start()
    {
        if (thread_.joinable()) return;
        stop_ = false;
        thread_ = std::thread([this] { Run(); });
    }

    void Stop()
    {
        if (!thread_.joinable()) return;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }
        wake_.notify_all();
        thread_.join();
        track_ = SpotifyTrack();
    }

    SpotifyTrack GetTrack() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return track_;
    }

private:
#ifdef _WIN32
    static constexpr std::chrono::milliseconds PollInterval{250};
#else
    static constexpr std::chrono::milliseconds PollInterval{500}; // starts a process each time
#endif

    void Run(); // platform specific

    /* Publishes a sample and sleeps.  Returns false when asked to stop. */
    bool PublishAndWait(SpotifyTrack track)
    {
        std::unique_lock<std::mutex> lock(mutex_);
        track_ = std::move(track);
        return !wake_.wait_for(lock, PollInterval, [this] { return stop_; });
    }

    mutable std::mutex      mutex_;
    std::condition_variable wake_;
    std::thread             thread_;
    SpotifyTrack            track_;
    bool                    stop_ = false;
};

} // namespace pixelscreen
