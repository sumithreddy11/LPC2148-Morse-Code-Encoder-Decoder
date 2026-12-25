#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")/.."
build_dir="$(mktemp -d)"
trap 'rm -rf "$build_dir"' EXIT
cc -std=c99 -Wall -Wextra -Werror tests/test_core.c firmware/common/morse.c firmware/common/ring.c -o "$build_dir/test_core"
"$build_dir/test_core"
for app in encoder decoder; do
    cc -std=c99 -Wall -Wextra -Werror -Itests/mocks \
        "firmware/$app/main.c" firmware/uart.c firmware/lcd.c firmware/timer.c \
        firmware/speaker.c firmware/common/morse.c firmware/common/ring.c \
        tests/mocks/registers.c -o "$build_dir/$app"
    printf 'PASS: %s host syntax/link (mock registers; not executed)\n' "$app"
done
