/*---------------------------------------------------------*\
| PixelArt.h                                                |
|                                                           |
|   Parses pixel art with one or more frames                |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <string>
#include <vector>

namespace pixelscreen
{

struct PixelArtCell
{
    float         level     = 0.0f;  // 0 = off, 1 = fully on
    bool          has_color = false; // false = use the configured text color
    unsigned char r         = 0;
    unsigned char g         = 0;
    unsigned char b         = 0;
};

using PixelArtFrame = std::vector<std::vector<PixelArtCell>>; // [row][column]

struct PixelArt
{
    std::vector<PixelArtFrame> frames;
    int width  = 0; // of the largest frame, so that scrolling stays steady
    int height = 0;

    const PixelArtFrame& FrameAt(std::chrono::steady_clock::time_point now, int frame_ms) const
    {
        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
        return frames[static_cast<std::size_t>(elapsed / std::max(1, frame_ms)) % frames.size()];
    }
};

/*---------------------------------------------------------*\
| 0 is off, 1 is on in the text color and a fraction is in  |
| between.  "#RRGGBB" or "#RGB" is on in that color.        |
| Anything else is off, so that one typo does not hide the  |
| whole picture.                                            |
\*---------------------------------------------------------*/
template<typename Json>
PixelArtCell ParsePixelArtCell(const Json& value)
{
    PixelArtCell cell;

    if (value.is_boolean())
    {
        cell.level = value.template get<bool>() ? 1.0f : 0.0f;
        return cell;
    }
    if (value.is_number())
    {
        cell.level = static_cast<float>(std::max(0.0, std::min(1.0, value.template get<double>())));
        return cell;
    }
    if (!value.is_string())
    {
        return cell;
    }

    std::string hex = value.template get<std::string>();
    if (!hex.empty() && hex[0] == '#')
    {
        hex.erase(0, 1);
    }
    if (hex.size() == 3)
    {
        hex = {hex[0], hex[0], hex[1], hex[1], hex[2], hex[2]};
    }
    if (hex.size() != 6 || hex.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos)
    {
        return cell;
    }

    const unsigned long rgb = std::stoul(hex, nullptr, 16);
    cell.level     = 1.0f;
    cell.has_color = true;
    cell.r         = static_cast<unsigned char>((rgb >> 16) & 0xFF);
    cell.g         = static_cast<unsigned char>((rgb >> 8) & 0xFF);
    cell.b         = static_cast<unsigned char>(rgb & 0xFF);
    return cell;
}

/*---------------------------------------------------------*\
| Accepts a single picture, [row, row, ...], or an animation|
| [picture, picture, ...].  Invalid JSON gives no frames.   |
\*---------------------------------------------------------*/
template<typename Json>
PixelArt ParsePixelArt(const std::string& text)
{
    PixelArt art;
    const Json root = Json::parse(text, nullptr, false);
    if (!root.is_array() || root.empty())
    {
        return art;
    }

    const auto add_frame = [&art](const Json& rows)
    {
        PixelArtFrame frame;
        for (const auto& row : rows)
        {
            frame.emplace_back();
            if (!row.is_array())
            {
                continue;
            }
            for (const auto& value : row)
            {
                frame.back().push_back(ParsePixelArtCell(value));
            }
            art.width = std::max(art.width, static_cast<int>(row.size()));
        }
        art.height = std::max(art.height, static_cast<int>(frame.size()));
        art.frames.push_back(std::move(frame));
    };

    const Json& first = root[0];
    if (first.is_array() && !first.empty() && first[0].is_array())
    {
        for (const auto& rows : root)
        {
            if (rows.is_array())
            {
                add_frame(rows);
            }
        }
    }
    else
    {
        add_frame(root);
    }

    if (art.width == 0)
    {
        art.frames.clear();
    }
    return art;
}

/* Mixes one 0-255 color channel, level 0 gives off and level 1 gives on. */
inline unsigned char MixChannel(unsigned int off, unsigned int on, float level)
{
    return static_cast<unsigned char>(static_cast<float>(off) * (1.0f - level) + static_cast<float>(on) * level + 0.5f);
}

} // namespace pixelscreen
