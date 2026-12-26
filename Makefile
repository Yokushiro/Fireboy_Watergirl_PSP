TARGET = EBOOT
OBJS = src/main.o
CFLAGS = -O2 -G0 -Wall -Wextra
BUILD_PRX = 1
PSP_FW_VERSION = 660
LIBS = -lpspdebug -lpspdisplay -lpspctrl -lpspkernel
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Fireboy & Watergirl PSP Demo
PSP_EBOOT_ICON = assets/ICON0.PNG
include $(PSPDEV)/lib/build.mak
