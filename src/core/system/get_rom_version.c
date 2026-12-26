/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A7D0 (NTSC-U func_0013A7D0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s8 rom_version[];
extern char str_rom0_romver_2[];
extern s32 sceOpen();
extern void sceRead();
extern void sceClose();

/* Returns the console's ROM version string, reading it from the ROM file the first time and
   caching it. */
s8 *get_rom_version(void) {
    s32 fd;
    if (rom_version[0] == 0) {
        fd = sceOpen(str_rom0_romver_2, 1);
        if (fd >= 0) {
            sceRead(fd, rom_version, 0xE);
            sceClose(fd);
        }
    }
    return rom_version;
}
