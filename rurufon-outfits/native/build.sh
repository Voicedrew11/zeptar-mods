#!/bin/sh
# Builds the plugin into the mod and tests it: ZEPTAR=<Zeptar's source> [MINGW=<llvm-mingw>/bin] ./build.sh
set -eu
cd "$(dirname "$0")"
: "${ZEPTAR:?set ZEPTAR to the folder of Zeptar\'s source}"
bin=../mods/rurufon-outfits/bin
flags="-std=c11 -O2 -Wall -Wextra -Werror -I $ZEPTAR/modding/include"
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT

${CC:-clang} -std=c11 -g -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all test_changes.c changes.c -o "$work/test"
"$work/test"
mkdir -p $bin/linux-x64
${CC:-clang} $flags -shared -fPIC -fvisibility=hidden -s rurufon_outfits.c changes.c -o $bin/linux-x64/rurufon_outfits.so
if [ -n "${MINGW:-}" ]; then
    mkdir -p $bin/windows-x64
    "$MINGW/x86_64-w64-mingw32-clang" $flags -shared -s rurufon_outfits.c changes.c -o $bin/windows-x64/rurufon_outfits.dll
fi
