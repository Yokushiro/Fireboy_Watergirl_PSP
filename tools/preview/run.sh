#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
mkdir -p preview-output
cc -std=gnu99 -Itools/preview tools/preview/render.c src/game.c -o /tmp/twinrelay-preview
/tmp/twinrelay-preview
printf 'Wrote original 480x272 software-rendered preview frames to preview-output/\n'
