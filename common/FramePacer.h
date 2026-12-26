/*---------------------------------------------------------*\
| FramePacer.h                                              |
|                                                           |
|   Decides when the plugin must request device frames      |
|                                                           |
|   This file is part of the OpenRGB Pixel Screen Plugin    |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <algorithm>
#include <chrono>
#include <unordered_map>

namespace pixelscreen
{

/*---------------------------------------------------------*\
| The overlay is drawn while a frame is being sent, so it   |
| only animates if somebody sends frames.  When nothing     |
| else (e.g. the Effects plugin) is streaming to a device,  |
| the plugin requests frames itself at the configured FPS.  |
|                                                           |
| Not thread safe: the owner must serialize all calls.      |
\*---------------------------------------------------------*/
class FramePacer final
{
public:
    using Clock     = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    /* Two foreign frames closer together than this count as a stream.
     * Isolated ones, such as 1 Hz device keepalives, do not. */
    static constexpr std::chrono::milliseconds StreamTimeout{250};

    /* Record a device send.  Returns true if this plugin requested it. */
    bool OnFrameSent(const void* controller, bool has_overlay, TimePoint now)
    {
        State& state = states_[controller];
        state.has_overlay = has_overlay;

        if (state.request_pending)
        {
            state.request_pending = false;
            return true;
        }

        if (now - state.last_foreign_frame < StreamTimeout)
        {
            state.foreign_stream_until = now + StreamTimeout;
        }
        state.last_foreign_frame = now;
        return false;
    }

    /* Returns true if a frame is due now.  next_wake is lowered to the time
     * at which this controller needs to be checked again. */
    bool IsFrameDue(const void* controller, int fps, TimePoint now, TimePoint& next_wake)
    {
        State& state = states_[controller];
        if (now < state.foreign_stream_until)
        {
            next_wake = std::min(next_wake, state.foreign_stream_until);
            return false;
        }

        const bool due = now >= state.next_due;
        if (due)
        {
            const auto frame_time = std::chrono::duration_cast<Clock::duration>(
                std::chrono::duration<double>(1.0 / std::max(1, std::min(60, fps))));

            /* Advance from the previous deadline so timer latency does not
             * lower the frame rate, but never try to catch up on a backlog. */
            state.next_due += frame_time;
            if (state.next_due <= now)
            {
                state.next_due = now + frame_time;
            }
        }

        next_wake = std::min(next_wake, state.next_due);
        return due;
    }

    /* True while something else is continuously updating the device. */
    bool IsForeignStreaming(const void* controller, TimePoint now) const
    {
        const auto state = states_.find(controller);
        return state != states_.end() && now < state->second.foreign_stream_until;
    }

    void MarkRequested(const void* controller)
    {
        states_[controller].request_pending = true;
    }

    /* True if the last frame sent still shows the overlay. */
    bool HasOverlay(const void* controller) const
    {
        const auto state = states_.find(controller);
        return state != states_.end() && state->second.has_overlay;
    }

    void Forget(const void* controller)
    {
        states_.erase(controller);
    }

private:
    struct State
    {
        TimePoint next_due;
        TimePoint last_foreign_frame;
        TimePoint foreign_stream_until;
        bool      request_pending = false;
        bool      has_overlay = false;
    };

    std::unordered_map<const void*, State> states_;
};

} // namespace pixelscreen
