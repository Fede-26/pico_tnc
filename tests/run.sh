#!/bin/sh
# Builds the tests on a PC with the firmware sources and runs them.
cd "$(dirname "$0")" || exit 1
out=$(mktemp -d) || exit 1
trap 'rm -rf "$out"' EXIT
src=../pico_tnc
flags="-std=gnu11 -O2 -w -fsanitize=undefined -fno-sanitize-recover=undefined -include pico/stdlib.h -Istub -I$src"
status=0

run() {
    name=$1
    shift
    echo "== $name"
    ${CC:-cc} $flags "$name.c" "$@" -lm -o "$out/$name" && "$out/$name" || status=1
}

run test_kiss $src/kiss.c
run test_receive $src/decode.c $src/bell202.c $src/filter.c $src/fx25.c $src/fx25_frame.c
run test_level $src/level.c
run test_rgb_level -DWAVESHARE_RP2040_ZERO -DPICO_DEFAULT_WS2812_PIN=16 $src/level.c
exit $status
