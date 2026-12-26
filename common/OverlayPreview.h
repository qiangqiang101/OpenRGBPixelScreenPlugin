/*---------------------------------------------------------*\
| OverlayPreview.h                                          |
|                                                           |
|   Keeps the overlay in a controller's color buffer        |
|   without losing the background underneath it             |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace pixelscreen
{

/*---------------------------------------------------------*\
| OpenRGB's device view draws the controller's colors, so a |
| visible preview has to leave the overlay in that buffer.  |
| Remembering what was drawn, and over what, lets the next  |
| frame start from the clean background again.              |
|                                                           |
| Not thread safe: the owner must serialize all calls.      |
\*---------------------------------------------------------*/
template<typename Color>
class OverlayPreview final
{
public:
    using Range = std::pair<std::size_t, std::size_t>; // first LED, end LED

    void Store(std::vector<Color> background, std::vector<Color> rendered)
    {
        background_ = std::move(background);
        rendered_   = std::move(rendered);
    }

    /* Turns colors read back from the controller into the background.
     *
     * An LED which still has the color we drew was normally not written since,
     * so its background is the remembered one.  Someone may also have written
     * that very color, which is only recognizable from the rest of the zone:
     * a stream of effect frames, or a fill, replaces the zone as a whole. */
    void RecoverBackground(std::vector<Color>& colors,
                           const std::vector<Range>& zones,
                           bool streaming) const
    {
        if (colors.size() != rendered_.size() || colors.size() != background_.size())
        {
            return; // Resized: everything has been rewritten.
        }

        std::vector<bool> keep(colors.size());
        for (std::size_t led = 0; led < colors.size(); ++led)
        {
            keep[led] = colors[led] == rendered_[led];
        }

        for (const Range& zone : zones)
        {
            if (ZoneWasReplaced(colors, keep, zone, streaming))
            {
                std::fill(keep.begin() + zone.first, keep.begin() + zone.second, false);
            }
        }

        for (std::size_t led = 0; led < colors.size(); ++led)
        {
            if (keep[led])
            {
                colors[led] = background_[led];
            }
        }
    }

private:
    bool ZoneWasReplaced(const std::vector<Color>& colors,
                         const std::vector<bool>& unchanged,
                         const Range& zone,
                         bool streaming) const
    {
        bool any_changed       = false;
        bool rendered_uniform  = true;
        bool unchanged_uniform = true;
        const Color* unchanged_color = nullptr;

        for (std::size_t led = zone.first; led < zone.second; ++led)
        {
            rendered_uniform = rendered_uniform && rendered_[led] == rendered_[zone.first];
            if (!unchanged[led])
            {
                any_changed = true;
            }
            else if (!unchanged_color)
            {
                unchanged_color = &colors[led];
            }
            else if (*unchanged_color != colors[led])
            {
                unchanged_uniform = false;
            }
        }

        return any_changed && (streaming || (!rendered_uniform && unchanged_uniform));
    }

    std::vector<Color> background_;
    std::vector<Color> rendered_;
};

} // namespace pixelscreen
