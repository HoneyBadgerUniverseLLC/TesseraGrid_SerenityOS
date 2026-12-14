#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for test in tests/*_test.c; do
 cc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined src/engine.c "$test" -o "$tmp/test"
 (cd "$tmp" && ./test)
done
if [ "$#" -gt 0 ]; then
 clang++ -std=c++23 -fno-exceptions -Wno-user-defined-literals -I"$1" -I"$1/Userland" -I"$1/Userland/Libraries" -c src/main.cpp -o "$tmp/main.o"
fi
