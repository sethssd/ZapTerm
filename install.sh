#!/usr/bin/env bash
set -euo pipefail

# ZapTerm build & install helper
# Builds a lightweight WhatsApp-focused nchat binary with native ncurses mouse support.

PREFIX="${HOME}/.local"
BUILD_DIR="build"
LOW_RAM=0
ALL_PROTOCOLS=0
RUN_TESTS=1
DO_INSTALL=1
JOBS=""

usage() {
  cat <<'EOF'
Usage: ./install.sh [OPTIONS]

Options:
  --prefix <DIR>      Install prefix (default: ~/.local)
  --low-ram           Single-threaded build (-j 1, GOMAXPROCS=1, GOFLAGS="-p=1", nice -n 19)
  --jobs <N>          Number of parallel build jobs (default: min(nproc, 2))
  --all-protocols     Also enable Telegram (TDLib) and Signal backends (heavier build)
  --no-test           Skip ctest verification
  --no-install        Build and test only, without installing
  -h, --help          Show this help message
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --prefix)
      PREFIX="$2"
      shift 2
      ;;
    --low-ram)
      LOW_RAM=1
      shift
      ;;
    --jobs)
      JOBS="$2"
      shift 2
      ;;
    --all-protocols)
      ALL_PROTOCOLS=1
      shift
      ;;
    --no-test)
      RUN_TESTS=0
      shift
      ;;
    --no-install)
      DO_INSTALL=0
      shift
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    *)
      echo "Unknown option: $1" >&2
      usage >&2
      exit 1
      ;;
  esac
done

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "${SCRIPT_DIR}"

if [[ "${LOW_RAM}" -eq 1 ]]; then
  JOBS=1
elif [[ -z "${JOBS}" ]]; then
  CORES="$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)"
  if [[ "${CORES}" -gt 2 ]]; then
    JOBS=2
  else
    JOBS="${CORES}"
  fi
fi

CMAKE_ARGS=(
  -DHAS_WHATSAPP=ON
  -DHAS_DUMMY=OFF
  "-DCMAKE_INSTALL_PREFIX=${PREFIX}"
)

if [[ "${ALL_PROTOCOLS}" -eq 1 ]]; then
  CMAKE_ARGS+=(-DHAS_TELEGRAM=ON -DHAS_SIGNAL=ON)
else
  CMAKE_ARGS+=(-DHAS_TELEGRAM=OFF -DHAS_SIGNAL=OFF)
fi

echo "==> Configuring ZapTerm (prefix: ${PREFIX}, jobs: ${JOBS}, all-protocols: ${ALL_PROTOCOLS})"
mkdir -p "${BUILD_DIR}"
cmake -S . -B "${BUILD_DIR}" "${CMAKE_ARGS[@]}"

echo "==> Building ZapTerm"
if [[ "${LOW_RAM}" -eq 1 ]]; then
  GOMAXPROCS=1 GOFLAGS="-p=1" nice -n 19 cmake --build "${BUILD_DIR}" -j 1
else
  cmake --build "${BUILD_DIR}" -j "${JOBS}"
fi

if [[ "${RUN_TESTS}" -eq 1 ]]; then
  echo "==> Running unit tests"
  ctest --test-dir "${BUILD_DIR}" --output-on-failure
fi

if [[ "${DO_INSTALL}" -eq 1 ]]; then
  echo "==> Installing to ${PREFIX}"
  if [[ -f "${PREFIX}/bin/nchat" && ! -f "${PREFIX}/bin/nchat-official" ]]; then
    cp "${PREFIX}/bin/nchat" "${PREFIX}/bin/nchat-official"
    echo "    Backed up existing binary to ${PREFIX}/bin/nchat-official"
  fi
  cmake --install "${BUILD_DIR}"
  echo ""
  echo "ZapTerm installed successfully at ${PREFIX}/bin/nchat"
  echo "Next steps:"
  echo "  1. Ensure ${PREFIX}/bin is in your PATH"
  echo "  2. Run: nchat --setup   (scan the WhatsApp QR code)"
  echo "  3. Run: nchat           (enjoy keyboard + native mouse support)"
fi
