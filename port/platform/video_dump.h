// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// OPENRAC_VIDEO_DUMP=FILE: every frame the window shows, written as a 60 fps video by an ffmpeg
// child process (h264_nvenc), for recordings that keep each frame whatever the machine is doing.

#pragma once

#include <cstdint>

namespace openrac::platform::video_dump {

// The count of sample frames OPENRAC_AUDIO_DUMP has written: the video's clock while there is one
// (a video frame is 1/60 s of them), so the two files line up. Any thread may call it.
using AudioClock = std::uint64_t (*)();

// Whether OPENRAC_VIDEO_DUMP asks for a video. The first call starts the wall clock the video falls
// back on (no audio clock, no OPENRAC_AUDIO_TICKED): the window calls it as it opens.
bool wanted();

// Sets the audio clock; null drops it. The sound output sets it when its dump opens.
void set_audio_clock(AudioClock clock);

// Reads the frame in the current OpenGL context's back buffer (drawable `width` x `height`), on
// the thread that draws, just before the swap. The first frame's size is the video's; a later size
// is scaled to it. The read is asynchronous: a frame is handed to the encoder two frames later.
void capture(int width, int height);

// Finishes the video: the frames handed on are written and the encoder ends its file. Any thread;
// frames still being read are left out. Later captures do nothing.
void close();

}  // namespace openrac::platform::video_dump
