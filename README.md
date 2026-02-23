# CyMO — CYber Museum Of

**CyMO** is a collaborative 3D virtual museum engine built by EyeDBox, a company I founded in 2010.

The project originated when a planned museum did not get built. Rather than let the existing design material go to waste, the idea was to reuse it to create a virtual version instead — an immersive, networked 3D environment where multiple visitors could explore the museum together online. The project received funding and CyMO was the result: a generic engine purpose-built for collaborative virtual museum experiences.

## Screenshots

The first CyMO instance was the *Musée Virtuel de l'Eau* (Virtual Water Museum), built for ARDA in Réunion Island.

![Aerial view of the museum island](doc/screenshots/museum-01.png)

![Museum building from the shore](doc/screenshots/museum-02.png)

![Avatar exploring the exterior](doc/screenshots/museum-03.png)

![Up close with the museum facade](doc/screenshots/museum-04.png)

![Welcome plaque — credits and partners](doc/screenshots/museum-05.png)

![Screening room with live video streaming](doc/screenshots/museum-06.png)

![Glass floor aquarium](doc/screenshots/museum-07.png)

![Gallery wall with photos and interactive elements](doc/screenshots/museum-08.png)

![Exhibition room with waterfall video](doc/screenshots/museum-09.png)

![Arched corridor between rooms](doc/screenshots/museum-10.png)

![Embedded web browser on an in-world screen](doc/screenshots/museum-11.png)

## Features

- Real-time 3D rendering of virtual spaces (OGRE 3D)
- Multi-user: visitors connect to a shared world and see each other as avatars
- VoIP: talk to other visitors in real time (Speex codec, echo cancellation)
- In-world media: video and audio streaming on virtual screens (Ogg/Vorbis/Theora)
- Slideshow/presentation system for curated museum tours
- Web content displayed on in-world surfaces (QtWebKit)
- Adaptive media streaming based on bandwidth
- Pathfinding navigation (Detour)

## Architecture

CyMO is a client-server system with several components:

| Module | Role |
|--------|------|
| `core/` | Static library — networking, services, media, audio, and utilities shared by all modules |
| `cymo/` | 3D client application (Qt + OGRE) — the visitor's window into the virtual museum |
| `cymom/` | Game Master server — message broker and session management |
| `cymos/` | Streamer server — media streaming to clients |
| `cymor/` | Resource server — serves assets to clients |
| `cymod/` | Lightweight daemon |

The networking layer is built on **RakNet 3.7+** and provides replication, group management, messaging, file synchronization, and prioritized data streaming. A pluggable **service system** (`ServiceManager`) organizes functionality into discrete services: Chat, Group, Replica, Voice, Actor, Screen, Environment, and more.

## Dependencies

- **Qt 4.6+** (Core, Xml, Gui, Network, WebKit)
- **OGRE 3D** — 3D rendering
- **RakNet 3.7+** — networking
- **OpenAL** — 3D positional audio
- **Speex** — voice codec / echo cancellation
- **Ogg / Vorbis / Theora** — media codecs
- **Boost**, **OIS** (input), **Hydrax** (water rendering), **SkyX** (sky rendering), **Detour** (pathfinding)

See `doc/dev_config_ubuntu_server.txt` for installation steps on Ubuntu.

## Building

The project uses **qmake**. Debug and release builds have separate project files.

```bash
# Debug build
qmake cymo_debug.pro && make

# Release build
qmake cymo_release.pro && make

# Full update cycle (clean, svn update, build, link media)
./update.sh
```

Binaries are output to `./debug/` or `./release/`.

To build a single module:

```bash
cd core && qmake core_debug.pro && make
```

## Tests

Test projects live in `test_*` directories. Each is a standalone application:

```bash
cd test_client && qmake test_client_debug.pro && make
../debug/test_client
```

## Asset Pipeline

The `batch/` directory contains Python scripts for media processing (FFmpeg-based video encoding to Theora, texture conversion, etc.).

## API Documentation

```bash
doxygen Doxyfile
```

## License

MIT License — see [LICENSE](LICENSE) for details.
