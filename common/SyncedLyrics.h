/*---------------------------------------------------------*\
| SyncedLyrics.h                                            |
|                                                           |
|   Parses LRC lyrics and finds the line being sung         |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>

namespace pixelscreen
{

struct LyricLine
{
    std::int64_t start_ms = 0;
    std::string  text;
};

/* Text to show now.  progress runs from 0 to 1 while it is shown, a text wider
 * than the matrix is moved from its start to its end accordingly. */
struct LyricView
{
    std::string text;
    float       progress = 0.0f;
};

/* Parses "[mm:ss.xx] text" lines.  A line may carry several time stamps, tags
 * such as [ar:...] are skipped. */
inline std::vector<LyricLine> ParseLrc(const std::string& lrc)
{
    std::vector<LyricLine> lines;
    std::size_t begin = 0;
    while (begin < lrc.size())
    {
        const std::size_t end = std::min(lrc.find('\n', begin), lrc.size());
        const std::string line = lrc.substr(begin, end - begin);
        begin = end + 1;

        std::vector<std::int64_t> starts;
        std::size_t pos = 0;
        while (pos < line.size() && line[pos] == '[')
        {
            const std::size_t close = line.find(']', pos);
            const std::size_t colon = line.find(':', pos);
            if (close == std::string::npos || colon == std::string::npos || colon > close
                || line[pos + 1] < '0' || line[pos + 1] > '9')
            {
                break;
            }
            const long   minutes = std::strtol(line.c_str() + pos + 1, nullptr, 10);
            const std::string seconds = line.substr(colon + 1, close - colon - 1);

            // Not strtod: its decimal separator depends on the locale.
            std::int64_t ms = 0;
            std::int64_t scale = 0;
            for (const char c : seconds)
            {
                if ((c == '.' || c == ':') && scale == 0)
                {
                    ms *= 1000;
                    scale = 100;
                }
                else if (c >= '0' && c <= '9')
                {
                    if (scale == 0 && ms < 100)          ms = ms * 10 + (c - '0');
                    else if (scale > 0) { ms += (c - '0') * scale; scale = scale == 1 ? -1 : scale / 10; }
                }
            }
            if (scale == 0) ms *= 1000;

            starts.push_back(minutes * 60000 + ms);
            pos = close + 1;
        }

        const std::size_t first = line.find_first_not_of(" \t\r", pos);
        const std::size_t last  = line.find_last_not_of(" \t\r");
        const std::string text  = first == std::string::npos ? std::string() : line.substr(first, last - first + 1);
        for (const std::int64_t start : starts)
        {
            lines.push_back({start, text});
        }
    }

    std::stable_sort(lines.begin(), lines.end(),
        [](const LyricLine& a, const LyricLine& b) { return a.start_ms < b.start_ms; });
    return lines;
}

/* The title is shown until the first line starts, and for the whole track if
 * there are no synchronized lyrics. */
inline LyricView FindLyric(const std::vector<LyricLine>& lines,
                           const std::string& title,
                           std::int64_t position_ms,
                           std::int64_t duration_ms)
{
    const auto next = std::upper_bound(lines.begin(), lines.end(), position_ms,
        [](std::int64_t position, const LyricLine& line) { return position < line.start_ms; });

    if (next == lines.begin())
    {
        // Slowly back and forth, 8 seconds each way.
        const float phase = static_cast<float>(std::max<std::int64_t>(0, position_ms) % 16000) / 8000.0f;
        return {title, phase < 1.0f ? phase : 2.0f - phase};
    }

    const LyricLine& line = *(next - 1);
    std::int64_t end_ms = next != lines.end() ? next->start_ms : duration_ms;
    // Instrumental breaks: do not stretch the movement over a long pause.
    end_ms = std::min(end_ms, line.start_ms + 10000);
    const float length  = static_cast<float>(std::max<std::int64_t>(1, end_ms - line.start_ms));
    const float elapsed = static_cast<float>(position_ms - line.start_ms) / length;

    // Hold still for a moment at both ends so that they can be read.
    return {line.text, std::max(0.0f, std::min(1.0f, (elapsed - 0.15f) / 0.65f))};
}

/* Picks the synchronized lyrics from an LRCLIB search result whose duration is
 * closest to the track.  Empty if there are none for this recording. */
template<typename Json>
std::vector<LyricLine> SelectLyrics(const Json& results, std::int64_t duration_ms)
{
    std::string best;
    double best_difference = 5.0; // seconds, other versions are out of sync
    if (results.is_array())
    {
        for (const auto& result : results)
        {
            if (!result.is_object()) continue;
            const auto lyrics   = result.find("syncedLyrics");
            const auto duration = result.find("duration");
            if (lyrics == result.end() || !lyrics->is_string() || duration == result.end() || !duration->is_number())
            {
                continue;
            }
            const double difference = std::abs(duration->template get<double>() - duration_ms / 1000.0);
            if (difference < best_difference)
            {
                best_difference = difference;
                best = lyrics->template get<std::string>();
            }
        }
    }
    return ParseLrc(best);
}

} // namespace pixelscreen
