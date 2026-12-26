TARGET = FireboyWatergirl
OBJS = src/main.o
INCDIR =
CFLAGS = -O2 -G0 -Wall -Wextra
CXXFLAGS = $(CFLAGS)
ASFLAGS = $(CFLAGS)
LIBS = -lpspgum -lpspgu -lm

BUILD_PRX = 1
PSP_FW_VERSION = 660

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Fireboy & Watergirl - Forest Temple (Demo)
PSP_EBOOT_ICON = assets/ICON0.PNG

include $(PSPSDK)/lib/build.mak
