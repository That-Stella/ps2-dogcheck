PROG ?= dogcheck

EE_BIN  = $(PROG).elf
EE_OBJS = $(PROG).o

GSKIT ?= $(PS2DEV)/gsKit

EE_INCS    = -I$(GSKIT)/include -I$(PS2SDK)/ports/include
EE_LDFLAGS = -L$(GSKIT)/lib -L$(PS2SDK)/ports/lib
EE_LIBS    = -lgskit_toolkit -lgskit -ldmakit -laudsrv -lpatches

all: $(EE_BIN)

packed: all
	$(PS2DEV)/bin/ps2-packer ./$(EE_BIN) ./$(PROG)-packed.elf

clean:
	rm -f $(EE_BIN) $(EE_OBJS) $(PROG)-packed.elf

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
