include $(PS5_PAYLOAD_SDK)/toolchain/prospero.mk
CFLAGS := -Wall -Wextra -O2
all: ForFes-firstperson_14.40_PPSA01547_01.003.001_v2.1.elf
ForFes-firstperson_14.40_PPSA01547_01.003.001_v2.1.elf: main.c camera.c notify.h auto_gate.h session.h camera.h camera_data.h phys_mem.h proc_list.h game_build.h pline.h
	$(CC) $(CFLAGS) -o $@ main.c camera.c
clean:
	rm -f ForFes-firstperson_14.40_PPSA01547_01.003.001_v2.1.elf
.PHONY: all clean
