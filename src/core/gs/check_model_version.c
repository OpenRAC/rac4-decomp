/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012C088 (NTSC-U func_0012C088, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sceOpen(void *, s32);
extern s32 sceRead(s32, void *, s32);
extern void sceClose(s32);
extern s32 libc_atoi(void *);
extern u8 str_rom0_romver[];

/* Reads the first line of a system file and returns 1 if the number formed by its last digits is
   above 0x1315670, else 0. */
s32 checkModelVersion(void) {
    s8 text[0x100];
    s8 *p;
    s32 fd;
    u32 i;
    s8 ch;

    fd = sceOpen(str_rom0_romver, 1);
    if (fd < 0) {
        return -1;
    }
    i = 0;
    p = text;
    while (i < 0x100) {
        sceRead(fd, p, 1);
        ch = *p;
        p++;
        if (ch == 0) {
            break;
        }
        i++;
    }
    sceClose(fd);
    return 0x1315670 < libc_atoi(text + (i - 9));
}
