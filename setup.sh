#!/usr/bin/env bash
set -e

REPO="V-A-Y-U/MavOps"
DEPS_TAG="${MAVOPS_DEPS_TAG:-v1.0-deps}"
MAPS_TAG="${MAVOPS_MAPS_TAG:-v2.0-maps}"
MEDIAMTX_TAG="${MEDIAMTX_VERSION:-v1.9.3}"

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
        if [ "${target_dir}" = "maps" ]; then
            mkdir -p "${target_dir}"
            tar -xzf "${archive_name}" -C "${target_dir}"
        else
            tar -xzf "${archive_name}"
        fi
        return 0
    elif [ -f "${target_dir}.tgz" ]; then
        echo "==> Found local ${target_dir}.tgz, extracting into ${target_dir}/..."
        if [ "${target_dir}" = "maps" ]; then
            mkdir -p "${target_dir}"
            tar -xzf "${target_dir}.tgz" -C "${target_dir}"
        else
            tar -xzf "${target_dir}.tgz"
        fi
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
    if [ "${target_dir}" = "maps" ]; then
        mkdir -p "${target_dir}"
        tar -xzf "${archive_name}" -C "${target_dir}"
    else
        tar -xzf "${archive_name}"
    fi
}

fetch_mediamtx() {
    local target_dir="media"
    local binary="${target_dir}/mediamtx"
    local tag="${MEDIAMTX_TAG}"

    mkdir -p "${target_dir}"

    if [ ! -f "${binary}" ] || [ ! -x "${binary}" ]; then
        local arch="$(uname -m)"
        local mtx_arch="amd64"
        if [ "${arch}" = "aarch64" ] || [ "${arch}" = "arm64" ]; then
            mtx_arch="arm64v8"
        fi

        local archive_name="mediamtx_${tag}_linux_${mtx_arch}.tar.gz"
        local download_url="https://github.com/bluenviron/mediamtx/releases/download/${tag}/${archive_name}"

        echo "==> Downloading MediaMTX (${tag}) from GitHub..."
        if command -v curl >/dev/null 2>&1; then
            curl -fSL "${download_url}" -o "${archive_name}" --progress-bar
        elif command -v wget >/dev/null 2>&1; then
            wget -q --show-progress "${download_url}" -O "${archive_name}"
        else
            echo "Error: Neither curl nor wget is installed." >&2
            exit 1
        fi

        echo "==> Extracting mediamtx binary into ${target_dir}/..."
        tar -xzf "${archive_name}" -C "${target_dir}" mediamtx
        rm -f "${archive_name}"
        chmod +x "${binary}"
    else
        echo "==> '${binary}' already exists."
    fi

    if [ ! -f "${target_dir}/auto.crt" ] || [ ! -f "${target_dir}/auto.key" ]; then
        echo "==> Generating auto.crt and auto.key in ${target_dir}/..."
        if command -v openssl >/dev/null 2>&1; then
            openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 \
                -days 3650 -nodes \
                -keyout "${target_dir}/auto.key" \
                -out "${target_dir}/auto.crt" \
                -subj "/CN=mediamtx" >/dev/null 2>&1
        fi
    fi

    echo "==> MediaMTX setup complete in ${target_dir}/"
}

MODE="${1:---all}"

case "${MODE}" in
    --deps-only)
        fetch_and_extract "extern" "${DEPS_TAG}"
        ;;
    --maps-only)
        fetch_and_extract "maps" "${MAPS_TAG}"
        ;;
    --media-only)
        fetch_mediamtx
        ;;
    --all|*)
        fetch_and_extract "extern" "${DEPS_TAG}"
        fetch_and_extract "maps" "${MAPS_TAG}"
        fetch_mediamtx
        ;;
esac

echo "==> Setup complete!"
echo "==> You can now build MavOps with:"
echo "    cmake -B build -S ."
echo "    cmake --build build -j\$(nproc)"
