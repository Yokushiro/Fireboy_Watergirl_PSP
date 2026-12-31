TARGET = TwinRelay
OBJS = src/main.o src/game.o
CFLAGS = -O2 -G0 -Wall -Wextra -std=gnu99
ASFLAGS = $(CFLAGS)
BUILD_PRX = 1
PSP_FW_VERSION = 660
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lpspaudio -lpspkernel
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Twin Relay
PSPSDK ?= $(PSPDEV)/psp/sdk
include $(PSPSDK)/lib/build.mak
