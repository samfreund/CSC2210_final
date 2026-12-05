# WebRTC H.264 file streamer

Stream a local video file to a browser without uploading it. The C++ sender
loops the clip in real time and sends video only to one viewer over WebRTC.

## Platform and dependencies

Target: Linux with a C++17 compiler (GCC or Clang), POSIX sockets and process
APIs. Use CMake 3.16 or newer, Git, a C++ build toolchain, OpenSSL development
headers and libraries, FFmpeg on `PATH` with the `libx264` encoder, and a recent
Chromium/Chrome browser with WebRTC and H.264 support. The submission
environment used GCC 16.2.1, CMake 4.5.1, OpenSSL 4.1.1, and FFmpeg 9.1;
these are environment versions, not minimums (except where stated).

On Debian/Ubuntu, install the build and media tools:

```sh
sudo apt install build-essential cmake git libssl-dev ffmpeg
```

Use your distribution's Chromium package or install Google Chrome. Check
that your FFmpeg build lists `libx264` in `ffmpeg -encoders`.

## Build from a fresh clone

Run these commands from the repository root. libdatachannel is not tracked by
this repository; install the pinned copy (v0.24.6) before configuring CMake.

```sh
git clone https://github.com/samfreund/CSC2210_final.git
cd CSC2210_final
git clone https://github.com/paullouisageneau/libdatachannel.git third_party/libdatachannel
git -C third_party/libdatachannel checkout 2afeedc70878043bcd59d2d726e1476824f687c3
git -C third_party/libdatachannel submodule update --init --recursive
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

The first build needs internet access to fetch the pinned dependencies.
Playback on the same computer does not require an internet service.

## Play the included sample

From the repository root (the sender loads `www/receiver.html` relative to
the working directory):

```sh
./build/sender sample/demo.mp4
```

Open <http://localhost:8000/receiver.html>. The page connects automatically;
look for a connected peer, a playing video, and increasing frame counts.
Press `Ctrl+C` in the sender terminal to end the demo session.

Usage: `./build/sender <video-file> [ws-port] [http-port]`. The default
WebSocket signaling port is 8080, separate from the HTTP page port 8000.
For example, `./build/sender sample/demo.mp4 9080 9000` uses
<http://localhost:9000/receiver.html?ws=9080>. Opening the signaling port as
a page returns HTTP 426 rather than the video player.

The included clip is a synthetic FFmpeg pattern, with no private data.
Regenerate it from the repository root:

```sh
ffmpeg -f lavfi -i testsrc2=size=480x270:rate=30 -t 5 -an \
  -c:v libx264 -preset fast -crf 24 -pix_fmt yuv420p -movflags +faststart sample/demo.mp4
```

## Project layout

| Path | Responsibility |
| --- | --- |
| `src/sender.cpp` | CLI, HTTP and WebSocket signaling, viewer session, FFmpeg process, access-unit assembly and sending |
| `src/annex_b.h`, `src/annex_b.cpp` | Incremental Annex B NAL boundary detection |
| `www/receiver.html` | Receive-only WebRTC connection, video element, and inbound statistics |
| `sample/demo.mp4` | Synthetic local sample clip |
| `submission/` | Report, presentation, demo backup, and submission checklist |

The sender launches FFmpeg to produce 30 fps H.264 baseline video without
audio or B-frames. The parser locates complete NAL units in pipe data, and
the sender assembles them for libdatachannel's H.264 RTP packetizer. The
browser negotiates via WebSocket and receives the media separately as SRTP.

## Known limitations

- One viewer, one looping file, video only. Use a fresh sender process for
  each demonstration; reconnect and teardown are not verified.
- Intended for a trusted local setup. The servers listen on network
  interfaces, not just loopback. No authentication, HTTPS, TURN setup, or
  public-internet deployment support is provided.
- H.264 playback depends on the browser build. Windows, macOS, other
  browsers, and remote-network operation are not verified.
- Missing arguments are rejected, but port parsing is permissive; file and
  encoder failures can surface only after the viewer connects.
- Source inspection is not a leak check. See the report for the ownership
  risks and the distinction between a demo and formal test evidence.
