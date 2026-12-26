# Building

Requirements: PSPDEV/PSPSDK and GNU Make.

```sh
export PSPDEV=/usr/local/pspdev
export PSPSDK="$PSPDEV/psp/sdk"
make clean
make
```

Output: EBOOT.PBP. GitHub Actions creates a tar.gz containing PSP/GAME/FWGAME/EBOOT.PBP and ICON0.PNG.
