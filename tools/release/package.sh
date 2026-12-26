#!/bin/sh
# package.sh VERSION ARTIFACTS DIST: the release's downloads, from the build workflow's artifacts
#   OdellDownUnder-VERSION-windows-x64.zip, OdellDownUnder-VERSION-linux-x64.tar.gz (the Steam Deck too),
#   OdellDownUnder-VERSION-android.apk
set -eu
V=$1
A=$2
D=$3
HERE=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$D"
rm -f "$D/OdellDownUnder-$V-"*       # zip would add to an old one
D=$(cd "$D" && pwd)

# one desktop download: the program, README, licenses, START-HERE.txt and an empty gamefiles folder
stage() {   # stage NAME ARTIFACT PROGRAM_PATH PROGRAM_NAME
    s=$(mktemp -d)/$1
    mkdir -p "$s/gamefiles"
    cp "$A/$2/$3" "$s/"
    cp -R "$A/$2/README.md" "$A/$2/CHANGELOG.md" "$A/$2/COPYING" "$A/$2/licenses" "$s/"
    sed -e "s|@VERSION@|$V|" -e "s|@PROGRAM@|$4|" "$HERE/START-HERE.txt" > "$s/START-HERE.txt"
    cp "$HERE/gamefiles-README.txt" "$s/gamefiles/README.txt"
    echo "$s"
}

w=$(stage "OdellDownUnder-$V-windows-x64" odell-windows build/OdellDownUnder.exe OdellDownUnder.exe)
(cd "$(dirname "$w")" && zip -qr "$D/OdellDownUnder-$V-windows-x64.zip" "$(basename "$w")")

l=$(stage "OdellDownUnder-$V-linux-x64" odell-linux build/OdellDownUnder "./OdellDownUnder (on the Steam Deck: add it to Steam as a non-Steam game)")
cp "$HERE/../../res/odell.png" "$l/OdellDownUnder.png"    # for a shortcut or Steam
chmod +x "$l/OdellDownUnder"      # artifacts lose the executable bit
tar -C "$(dirname "$l")" -czf "$D/OdellDownUnder-$V-linux-x64.tar.gz" "$(basename "$l")"

cp "$A/odell-android/app-release.apk" "$D/OdellDownUnder-$V-android.apk"
ls -l "$D"
