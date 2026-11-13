#!/usr/bin/env bash
set -e

REPO="V-A-Y-U/MavOps"
DEPS_TAG="${MAVOPS_DEPS_TAG:-v1.0-deps}"
MAPS_TAG="${MAVOPS_MAPS_TAG:-v1.0-maps}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "${SCRIPT_DIR}"

fetch_and_extract() {
    local target_dir="$1"
    local tag="$2"
    local archive_name="${target_dir}.tar.gz"
    local download_url="https://github.com/${REPO}/releases/download/${tag}/${archive_name}"

    if [ -d "${target_dir}" ] && [ "$(ls -A "${target_dir}" 2>/dev/null)" ]; then
        echo "==> '${target_dir}/' already exists. Skipping."
        return 0
    fi

    if [ -f "${archive_name}" ]; then
        echo "==> Found local ${archive_name}, extracting into ${target_dir}/..."
        tar -xzf "${archive_name}"
        return 0
    elif [ -f "${target_dir}.tgz" ]; then
        echo "==> Found local ${target_dir}.tgz, extracting into ${target_dir}/..."
        tar -xzf "${target_dir}.tgz"
        return 0
    fi

    echo "==> Downloading ${archive_name} from GitHub Releases (${tag})..."
    if command -v curl >/dev/null 2>&1; then
        curl -fSL "${download_url}" -o "${archive_name}" --progress-bar
    elif command -v wget >/dev/null 2>&1; then
        wget -q --show-progress "${download_url}" -O "${archive_name}"
    else
        echo "Error: Neither curl nor wget is installed." >&2
        exit 1
    fi

    echo "==> Extracting ${archive_name} into ${target_dir}/..."
    tar -xzf "${archive_name}"
}

MODE="${1:---all}"

case "${MODE}" in
    --deps-only)
        fetch_and_extract "extern" "${DEPS_TAG}"
        ;;
    --maps-only)
        fetch_and_extract "maps" "${MAPS_TAG}"
        ;;
    --all|*)
        fetch_and_extract "extern" "${DEPS_TAG}"
        fetch_and_extract "maps" "${MAPS_TAG}"
        ;;
esac

echo "==> Setup complete!"
echo "==> You can now build MavOps with:"
echo "    cmake -B build -S ."
echo "    cmake --build build -j\$(nproc)"
