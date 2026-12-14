#!/bin/sh
set -eu
tree=$(cd "${1:?Specify a SerenityOS source tree}" && pwd)
cd "$(dirname "$0")"
games="$tree/Userland/Games"
dest="$games/TesseraGrid"
test -f "$games/GameOfLife/CMakeLists.txt"
if [ -e "$dest" ] && ! cmp -s LICENSE "$dest/LICENSE"; then
 echo "Unrecognized TesseraGrid directory" >&2
 exit 1
fi
mkdir -p "$dest/src"
cp LICENSE CMakeLists.txt "$dest/"
cp src/*.h src/*.c src/*.cpp "$dest/src/"
cp TesseraGrid.af "$tree/Base/res/apps/"
for size in 16 32; do
 cp "icons/$size.png" "$tree/Base/res/icons/${size}x${size}/app-tesseragrid.png"
done
grep -Fxq 'add_subdirectory(TesseraGrid)' "$games/CMakeLists.txt" || echo 'add_subdirectory(TesseraGrid)' >> "$games/CMakeLists.txt"
