#!/bin/sh
# notes.sh VERSION: that version's part of CHANGELOG.md, the text of its release. Lines are joined, as GitHub keeps breaks.
set -eu
awk -v v="$1" '
    function flush() { if (text != "") print text; text = "" }
    /^[0-9]+\.[0-9]+\.[0-9]+$/ { flush(); on = $0 == v; next }
    !on || /^-+$/ { next }
    /^$/ || /^#/ || /^- / { flush() }
    /^$/ { print; next }
    { sub(/^  /, ""); text = text == "" ? $0 : text " " $0; found = 1 }
    END { flush(); if (!found) { print "CHANGELOG.md has nothing for " v > "/dev/stderr"; exit 1 } }
' "$(dirname "$0")/../../CHANGELOG.md"
