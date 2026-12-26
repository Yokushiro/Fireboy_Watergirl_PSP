TARGET = EBOOT
OBJS = src/main.o
INCDIR =
CFLAGS = -O2 -G0 -Wall -Wextra
CXXFLAGS = $(CFLAGS)
ASFLAGS = $(CFLAGS)
BUILD_PRX = 1
PSP_FW_VERSION = 660
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lpspkernel -lm
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Fireboy & Watergirl
PSP_EBOOT_ICON = assets/ICON0.PNG
PSPSDK ?= $(PSPDEV)/psp/sdk
include $(PSPSDK)/lib/build.mak
