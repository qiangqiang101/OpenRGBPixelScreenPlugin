/*---------------------------------------------------------*\
| SpotifyLyrics.h                                           |
|                                                           |
|   Synchronized lyrics of the track playing in Spotify     |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <QByteArray>
#include <QObject>
#include <QPointer>
#include <QProcess>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QUrl>
#include <chrono>
#include <map>
#include <mutex>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "SpotifyPlayer.h"
#include "SyncedLyrics.h"

namespace pixelscreen
{

/*---------------------------------------------------------*\
| Spotify has no public lyrics API, so lyrics come from     |
| lrclib.net.  Title and artist are sent there, but only    |
| while a device uses the lyrics mode.                      |
|                                                           |
| Update() and Stop() belong to the GUI thread, GetView()   |
| may be called from any thread.                            |
\*---------------------------------------------------------*/
class SpotifyLyrics final : public QObject
{
public:
    using Clock = std::chrono::steady_clock;

    explicit SpotifyLyrics(QObject* parent = nullptr) : QObject(parent) {}
    ~SpotifyLyrics() override { Stop(); }

    /* Call regularly.  Does nothing but stopping while no device needs it. */
    void Update(bool needed)
    {
        if (!needed)
        {
            Stop();
            return;
        }
        player_.Start();

        const SpotifyTrack track = player_.GetTrack();
        const std::string key = track.artist + "\n" + track.title + "\n" + std::to_string(track.duration_ms / 1000);
        const auto now = Clock::now();
        if (key != current_key_)
        {
            // Wait a moment: while skipping through tracks, or while
            // Spotify has only updated half of the information, look up nothing.
            CancelRequest();
            current_key_ = key;
            retry_at_ = now + std::chrono::milliseconds(400);
            Publish(track, {});
            return;
        }

        const auto cached = cache_.find(key);
        if (cached != cache_.end())
        {
            Publish(track, cached->second);
            return;
        }
        Publish(track, {});

        // Advertisements have no artist or duration.
        if (!request_ && track.playing && now >= retry_at_
            && !track.title.empty() && !track.artist.empty() && track.duration_ms > 0)
        {
            RequestLyrics(track, key, true);
        }
    }

    void Stop()
    {
        CancelRequest();
        player_.Stop();
        current_key_.clear();
        Publish(SpotifyTrack(), {});
        std::lock_guard<std::mutex> lock(mutex_);
        has_played_ = false;
    }

    /* True if nothing has been playing for the given time, or not at all since
     * the lyrics mode is in use. */
    bool IsIdle(std::chrono::minutes timeout) const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return !has_played_ || (!track_.playing && Clock::now() - last_playing_ >= timeout);
    }

    LyricView GetView() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!track_.running)
        {
            return {};
        }
        return FindLyric(lines_, title_, track_.PositionAt(Clock::now()), track_.duration_ms);
    }

    /* Spotify titles often carry additions which LRCLIB does not know, such as
     * "Song - Remastered 2011" or "Song (feat. Somebody)". */
    static SpotifyTrack Simplify(SpotifyTrack track)
    {
        static const QRegularExpression brackets("\\s*[\\(\\[][^\\)\\]]*[\\)\\]]");
        static const QRegularExpression version(
            "\\s+-\\s.*\\b(radio|edit|remaster|remastered|remix|mix|acoustic|live|version|mono|stereo|from)\\b.*",
            QRegularExpression::CaseInsensitiveOption);
        static const QRegularExpression featuring("\\s+(feat|ft)\\b.*", QRegularExpression::CaseInsensitiveOption);
        static const QRegularExpression more_artists("\\s*[,;/].*");

        const QString title = QString::fromStdString(track.title)
            .remove(brackets).remove(version).remove(featuring).trimmed();
        const QString artist = QString::fromStdString(track.artist)
            .remove(featuring).remove(more_artists).trimmed();
        if (!title.isEmpty())  track.title  = title.toStdString();
        if (!artist.isEmpty()) track.artist = artist.toStdString();
        return track;
    }

    /* Replaces characters the pixel fonts do not have by similar ones. */
    static std::string ToDisplayText(const std::string& text)
    {
        QString result;
        for (const QChar c : QString::fromStdString(text))
        {
            switch (c.unicode())
            {
                case 0x2018: case 0x2019: case 0x02BC: result += '\''; break;
                case 0x201C: case 0x201D:              result += '"';  break;
                case 0x2010: case 0x2011: case 0x2012:
                case 0x2013: case 0x2014:              result += '-';  break;
                case 0x2026:                           result += "..."; break;
                case 0x00A0: case 0x3000:              result += ' ';  break;
                case 0x00DF:                           result += "ss"; break;
                case 0x00D8:                           result += 'O';  break;
                case 0x00F8:                           result += 'o';  break;
                case 0x00C6:                           result += "AE"; break;
                case 0x00E6:                           result += "ae"; break;
                case 0x2669: case 0x266A: case 0x266B: case 0x266C: break; // notes
                default:
                    if (c.unicode() >= 0xFF01 && c.unicode() <= 0xFF5E)
                    {
                        result += QChar(c.unicode() - 0xFEE0); // full width ASCII
                    }
                    else if (c.unicode() >= 0x80 && c.unicode() < 0x250)
                    {
                        const QString decomposed = QString(c).normalized(QString::NormalizationForm_D);
                        result += decomposed[0]; // without the accent
                    }
                    else if (c.category() != QChar::Mark_NonSpacing)
                    {
                        result += c;
                    }
            }
        }
        return result.trimmed().toStdString();
    }

private:
    void Publish(const SpotifyTrack& track, const std::vector<LyricLine>& lines)
    {
        std::string title = track.title;
        if (!track.artist.empty())
        {
            title += " - " + track.artist;
        }
        title = ToDisplayText(title);

        std::lock_guard<std::mutex> lock(mutex_);
        track_ = track;
        if (track.playing)
        {
            has_played_ = true;
            last_playing_ = Clock::now();
        }
        title_ = std::move(title);
        lines_ = lines;
    }

    void CancelRequest()
    {
        if (!request_) return;
        QProcess* process = request_.data();
        request_ = nullptr;
        process->disconnect();
        if (process->state() != QProcess::NotRunning)
        {
            process->kill();
            process->waitForFinished(300);
        }
        process->deleteLater();
    }

    void RequestLyrics(const SpotifyTrack& track, const std::string& key, bool try_simplified)
    {
        QProcess* process = new QProcess(this);
        request_ = process;
        retry_at_ = Clock::now() + std::chrono::seconds(30); // if this one fails

        connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, process, track, key, try_simplified](int exit_code, QProcess::ExitStatus status)
        {
            if (request_ == process) request_ = nullptr;
            process->deleteLater();
            if (status != QProcess::NormalExit || exit_code != 0) return;

            const QByteArray data = process->readAllStandardOutput();
            const nlohmann::json results = nlohmann::json::parse(data.constData(), data.constData() + data.size(), nullptr, false);
            if (!results.is_array()) return;

            std::vector<LyricLine> lines = SelectLyrics(results, track.duration_ms);
            if (lines.empty() && try_simplified)
            {
                const SpotifyTrack simplified = Simplify(track);
                if (simplified.title != track.title || simplified.artist != track.artist)
                {
                    RequestLyrics(simplified, key, false);
                    return;
                }
            }
            for (LyricLine& line : lines)
            {
                line.text = ToDisplayText(line.text);
            }
            if (cache_.size() >= 100) cache_.clear();
            cache_[key] = std::move(lines); // also if empty, to not ask again
        });
        connect(process, &QProcess::errorOccurred, this, [this, process](QProcess::ProcessError error)
        {
            if (error != QProcess::FailedToStart) return; // finished() follows
            if (request_ == process) request_ = nullptr;
            process->deleteLater();
        });

        // Encoded here: curl would receive other characters in the ANSI code page.
        const QByteArray url = "https://lrclib.net/api/search?track_name="
            + QUrl::toPercentEncoding(QString::fromStdString(track.title))
            + "&artist_name=" + QUrl::toPercentEncoding(QString::fromStdString(track.artist));
        process->start("curl", QStringList() << "-s" << "--fail" << "--connect-timeout" << "5"
            << "--max-time" << "15" << QString::fromLatin1(url));
    }

    // GUI thread only
    SpotifyPlayer                                 player_;
    QPointer<QProcess>                            request_;
    std::string                                   current_key_;
    Clock::time_point                             retry_at_;
    std::map<std::string, std::vector<LyricLine>> cache_;

    // Shown by GetView(), guarded by mutex_
    mutable std::mutex                            mutex_;
    SpotifyTrack                                  track_;
    std::string                                   title_;
    std::vector<LyricLine>                        lines_;
    bool                                          has_played_ = false;
    Clock::time_point                             last_playing_;
};

} // namespace pixelscreen
