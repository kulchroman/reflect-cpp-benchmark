#!/usr/bin/env bash
set -euo pipefail

# GCC-only build-time timing harness.
#
# Measures incremental clean build time for:
# - compile_baseline (generated types + PropertiesContainer)
# - compile_reflect  (baseline + reflect-cpp JSON write instantiation)
#
# Usage:
#   cmake/bench_build_time.sh <build_dir> [generator]
#
# Example:
#   cmake/bench_build_time.sh build Ninja

BUILD_DIR="${1:-build}"
GENERATOR="${2:-Ninja}"

if [[ ! -d "${BUILD_DIR}" ]]; then
  echo "Build dir '${BUILD_DIR}' does not exist. Configure first:"
  echo "  cmake -S . -B ${BUILD_DIR} -G ${GENERATOR} -DCMAKE_CXX_COMPILER=g++"
  exit 2
fi

TIME_BIN="${TIME_BIN:-/usr/bin/time}"
if [[ ! -x "${TIME_BIN}" ]]; then
  echo "Expected '${TIME_BIN}' to exist. Install 'time' (usually package: time)."
  exit 2
fi

run_one() {
  local target="$1"
  echo
  echo "== ${target} =="
  cmake --build "${BUILD_DIR}" --target clean >/dev/null 2>&1 || true
  "${TIME_BIN}" -f "real_s=%e user_s=%U sys_s=%S maxrss_kb=%M" \
    cmake --build "${BUILD_DIR}" --target "${target}"
}

run_one compile_baseline
run_one compile_reflect

