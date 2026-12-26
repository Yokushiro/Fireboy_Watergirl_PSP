TARGET = EBOOT
OBJS = src/main.o

INCDIR =
CFLAGS = -O2 -G0 -Wall -Wextra
CXXFLAGS = $(CFLAGS)
ASFLAGS = $(CFLAGS)

BUILD_PRX = 1
PSP_FW_VERSION = 660

LIBS = -lpspdebug -lpspdisplay -lpspctrl -lpspkernel
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Fireboy & Watergirl PSP Demo
PSP_EBOOT_ICON = assets/ICON0.PNG

# PSPDEV images export PSPDEV, but may not export PSPSDK.
PSPSDK ?= $(PSPDEV)/psp/sdk

include $(PSPSDK)/lib/build.mak
