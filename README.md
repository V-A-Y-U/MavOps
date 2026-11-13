# MavOps

MavOps is a modern ground monitoring station and operations dashboard for MAVLink/PX4-enabled autonomous multirotor fleets,

---

## Quick Start / Setup

### 1. System Dependencies (Debian / Ubuntu)

Install standard system build tools and runtime display libraries:

```bash
sudo apt update && sudo apt install -y \
    build-essential cmake \
    libgl1-mesa-dev libxkbcommon-x11-0 libxcb-cursor0 \
    libxcb-icccm4 libxcb-image0 libxcb-keysyms1 libxcb-randr0 \
    libxcb-render-util0 libxcb-shape0 libxcb-xfixes0 libxcb-xkb1 \
    libsecret-1-0 curl
```

### 2. Fetch Dependencies & Offline Maps

Run [`setup.sh`](file:///home/vayu/MavOps/setup.sh) to automatically download and unpack the prebuilt dependencies (`extern/`: Qt 6.8.2, ArcGIS Runtime, MAVSDK, pugixml) and offline map tile packages (`maps/`):

```bash
./setup.sh
```

_(You can also run `./setup.sh --deps-only` or `./setup.sh --maps-only`)_

### 3. Build & Run

```bash
# Configure
cmake -B build -S .

# Build
cmake --build build -j$(nproc)

# Launch
./build/mavops
```

---

## Release Asset Distribution

To keep the git repository lightweight, third-party libraries and offline map packages are distributed via GitHub Releases:

| Package                | Archive         | Release Tag | Contents                                                             |
| :--------------------- | :-------------- | :---------- | :------------------------------------------------------------------- |
| **External Libraries** | `extern.tar.gz` | `v1.0-deps` | Qt 6.8.2 SDK, ArcGIS Runtime 300.1, MAVSDK, pugixml                  |
| **Offline Maps**       | `maps.tar.gz`   | `v1.0-maps` | Offline `.tpk` tile packages (Salt Lake City imagery, roads, places) |
