/*---------------------------------------------------------*\
| SpotifyPlayer.cpp                                         |
|                                                           |
|   Reads the current track from the Spotify desktop app    |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#ifdef _WIN32
// Only blocking calls are used here, but C++/WinRT includes the coroutine
// header of C++17 which newer compilers warn about.
#define _SILENCE_EXPERIMENTAL_COROUTINE_DEPRECATION_WARNINGS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#pragma comment(lib, "windowsapp")
#else
#include <QProcess>
#include <QStringList>
#endif

#include "SpotifyPlayer.h"

#include <algorithm>
#include <cwctype>

namespace pixelscreen
{

#ifdef _WIN32

namespace
{
using namespace winrt::Windows::Media::Control;

/* Waits with a timeout, so that a hanging service cannot block unloading. */
template<typename Operation>
auto WaitFor(const Operation& operation) -> decltype(operation.GetResults())
{
    if (operation.wait_for(std::chrono::seconds(2)) != winrt::Windows::Foundation::AsyncStatus::Completed)
    {
        operation.Cancel();
        throw winrt::hresult_canceled();
    }
    return operation.GetResults();
}

std::int64_t ToMilliseconds(winrt::Windows::Foundation::TimeSpan time)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(time).count();
}

SpotifyTrack ReadTrack(const GlobalSystemMediaTransportControlsSessionManager& manager)
{
    SpotifyTrack track;
    for (const auto& session : manager.GetSessions())
    {
        // "Spotify.exe", or "SpotifyAB.SpotifyMusic_..." from the Store
        std::wstring app(session.SourceAppUserModelId());
        std::transform(app.begin(), app.end(), app.begin(),
            [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
        if (app.find(L"spotify") == std::wstring::npos)
        {
            continue;
        }

        const auto properties = WaitFor(session.TryGetMediaPropertiesAsync());
        const auto timeline   = session.GetTimelineProperties();
        const auto playback   = session.GetPlaybackInfo();

        track.running     = true;
        track.playing     = playback.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
        track.title       = winrt::to_string(properties.Title());
        track.artist      = winrt::to_string(properties.Artist());
        track.duration_ms = ToMilliseconds(timeline.EndTime() - timeline.StartTime());
        track.position_ms = ToMilliseconds(timeline.Position());
        track.sampled_at  = std::chrono::steady_clock::now();

        // Spotify reports its position only now and then.
        if (track.playing)
        {
            const std::int64_t age = ToMilliseconds(winrt::clock::now() - timeline.LastUpdatedTime());
            if (age > 0 && age < track.duration_ms)
            {
                track.position_ms += age;
            }
        }
        break;
    }
    return track;
}
}

void SpotifyPlayer::Run()
{
    try
    {
        winrt::init_apartment();
    }
    catch (...)
    {
        return;
    }

    {
        GlobalSystemMediaTransportControlsSessionManager manager{nullptr};
        SpotifyTrack track;
        do
        {
            track = SpotifyTrack();
            try
            {
                if (!manager)
                {
                    manager = WaitFor(GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
                }
                track = ReadTrack(manager);
            }
            catch (...)
            {
                manager = nullptr; // Try again with a new one next time.
            }
        } while (PublishAndWait(std::move(track)));
    }
    winrt::uninit_apartment();
}

#else

void SpotifyPlayer::Run()
{
    SpotifyTrack track;
    do
    {
        track = SpotifyTrack();

        QProcess process;
        process.start("playerctl", QStringList() << "--player=spotify" << "metadata" << "--format"
            << "{{status}}\n{{position}}\n{{mpris:length}}\n{{artist}}\n{{title}}");
        if (process.waitForFinished(1500) && process.exitCode() == 0)
        {
            const QStringList fields = QString::fromUtf8(process.readAllStandardOutput()).split('\n');
            if (fields.size() >= 5)
            {
                track.running     = true;
                track.playing     = fields[0] == "Playing";
                track.position_ms = fields[1].toLongLong() / 1000; // microseconds
                track.duration_ms = fields[2].toLongLong() / 1000;
                track.artist      = fields[3].toStdString();
                track.title       = fields[4].toStdString();
                track.sampled_at  = std::chrono::steady_clock::now();
            }
        }
        else if (process.state() != QProcess::NotRunning)
        {
            process.kill();
            process.waitForFinished(300);
        }
    } while (PublishAndWait(std::move(track)));
}

#endif

} // namespace pixelscreen
