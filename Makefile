TARGET = TwinRelay
OBJS = src/main.o src/game.o src/audio.o src/music.o
CFLAGS = -O2 -G0 -Wall -Wextra -std=gnu99
ASFLAGS = $(CFLAGS)
BUILD_PRX = 1
PSP_FW_VERSION = 660
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lpspaudio -lpspkernel
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Twin Relay
PSP_EBOOT_ICON = assets/ICON0.PNG
PSP_EBOOT_PIC1 = assets/PIC1.PNG
PSPSDK ?= $(PSPDEV)/psp/sdk
include $(PSPSDK)/lib/build.mak
