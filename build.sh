#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
: "${PSPDEV:?Set PSPDEV to the PSPSDK installation prefix}"
: "${PSPSDK:=$PSPDEV/psp/sdk}"
export PSPSDK
export PATH="$PSPDEV/bin:$PSPSDK/bin:$PATH"
make clean
make
mkdir -p release/PSP/GAME/FIREWATER/DATA
cp EBOOT.PBP release/PSP/GAME/FIREWATER/
cp DATA/background.raw release/PSP/GAME/FIREWATER/DATA/
echo 'Ready: release/PSP/GAME/FIREWATER'
