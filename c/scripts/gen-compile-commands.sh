#!/usr/bin/env bash
#
# Regenerate compile_commands.json for clangd (Neovim IntelliSense).
#
# clangd has no idea about the libdragon/mips64 toolchain, so we handle it.
#
# N64 translation units are parsed for the real target (mips64-elf, o32 ABI,
# big-endian), so clangd models the console's 32-bit size_t/long/pointers and
# newlib's headers instead of the host's glibc headers.  Host/Unity tests keep
# the host target.
#
# -nostdinc is deliberate: newlib's <limits.h> ends with #include_next, which
# would otherwise reach /usr/include/limits.h and fail with
# "function-like macro '__GLIBC_USE' is not defined".  libdragon's headers and
# clang's own builtin headers are added explicitly instead.
#
# Run this after adding new files under src/, n64/ or tests/:
#
#   ./scripts/gen-compile-commands.sh
#
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$root"

if [[ -z "${N64_INST:-}" ]]; then
  echo "error: N64_INST is not set. Source your libdragon environment first." >&2
  exit 1
fi

libdragon_include="$N64_INST/mips64-elf/include"
if [[ ! -f "$libdragon_include/libdragon.h" ]]; then
  echo "error: libdragon headers not found in $libdragon_include" >&2
  exit 1
fi

if ! command -v jq >/dev/null 2>&1; then
  echo "error: jq is required to generate compile_commands.json" >&2
  exit 1
fi

if ! command -v clang >/dev/null 2>&1; then
  echo "error: clang is required to locate its builtin headers" >&2
  exit 1
fi

# clang's own headers (stddef.h, stdint.h, ...) are needed because the N64
# entries use -nostdinc to keep the host's glibc headers out.
clang_resource="$(clang -print-resource-dir)/include"

# Debug macro visibility for clangd.
#
# The host test build always compiles with -DAOC_DEBUG (see HOST_CFLAGS in
# the Makefile), so IntelliSense sees the debug branches by default too.
# Set AOC_DEBUG=0 when generating to preview the release view instead:
#
#   AOC_DEBUG=0 ./scripts/gen-compile-commands.sh
debug_flags=()
if [[ "${AOC_DEBUG:-1}" != "0" ]]; then
  debug_flags=(-DAOC_DEBUG)
fi

entries="$(mktemp)"
trap 'rm -f "$entries"' EXIT

# add_entry <absolute-file> <arguments...>
add_entry() {
  local file="$1"
  shift
  jq -cn --arg directory "$root" --arg file "$file" --args \
    '{directory: $directory, file: $file, arguments: $ARGS.positional}' \
    -- "$@" >>"$entries"
}

# --- N64 / libdragon translation units -------------------------------
# src/*.c are also compiled by the host tests, but the N64 view is the richer
# one (it resolves libdragon headers used by n64/main.c and future days).
#
# --target + -mabi=o32 make size_t/long 32-bit like the N64, which removes
# bogus -Wformat warnings (e.g. printf("%u", size_t)).  -EB matches the
# console's big-endian byte order.
n64_flags=(
  --target=mips64-elf -mabi=o32 -march=mips3 -EB -G0
  -nostdinc
  -isystem "$libdragon_include"
  -isystem "$clang_resource"
  -I"$root/include"
  -std=gnu17 -Wall -Wextra -Wpedantic
)

while IFS= read -r -d '' file; do
  add_entry "$root/$file" \
    clang "${n64_flags[@]}" "${debug_flags[@]}" \
    -c "$root/$file"
done < <(find src n64 -maxdepth 1 -name '*.c' -print0 2>/dev/null)

# --- Host / Unity unit tests -----------------------------------------
while IFS= read -r -d '' file; do
  add_entry "$root/$file" \
    clang -std=c17 -Wall -Wextra -Wpedantic -DTEST "${debug_flags[@]}" \
    -I"$root/include" -I"$root/tests/unity" \
    -c "$root/$file"
done < <(find tests -maxdepth 1 -name 'test_*.c' -print0 2>/dev/null)

jq -s '.' "$entries" >compile_commands.json

echo "wrote compile_commands.json ($(jq 'length' compile_commands.json) translation units)"
