/*---------------------------------------------------------*\
| SpanLayout.h                                              |
|                                                           |
|   Joins several matrices into one wide canvas             |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <algorithm>
#include <cstddef>
#include <string>
#include <tuple>
#include <vector>

namespace pixelscreen
{

struct SpanMember
{
    int         group    = 0; // 0 = not part of a span
    int         position = 1; // from left to right
    std::string name;
    int         width    = 0;
    int         height   = 0;
};

struct SpanLayout
{
    std::size_t leader   = 0; // member whose content is shown on all of them
    int         offset_x = 0; // of this matrix within the canvas
    int         width    = 0; // of the canvas
    int         height   = 0;
};

/* members are the enabled matrices.  Equal positions are ordered by name. */
inline SpanLayout ComputeSpan(const std::vector<SpanMember>& members, std::size_t self)
{
    SpanLayout layout{self, 0, members[self].width, members[self].height};
    if (members[self].group == 0)
    {
        return layout;
    }

    const auto is_before = [&members](std::size_t a, std::size_t b)
    {
        return std::tie(members[a].position, members[a].name, a) < std::tie(members[b].position, members[b].name, b);
    };

    layout.width = 0;
    for (std::size_t i = 0; i < members.size(); ++i)
    {
        if (members[i].group != members[self].group)
        {
            continue;
        }
        layout.width += members[i].width;
        layout.height = std::max(layout.height, members[i].height);
        if (is_before(i, self))          layout.offset_x += members[i].width;
        if (is_before(i, layout.leader)) layout.leader = i;
    }
    return layout;
}

} // namespace pixelscreen
