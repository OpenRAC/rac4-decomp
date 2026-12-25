/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A840 (NTSC-U func_0013A840, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 rom_version[];
extern void get_rom_version(void);
/* Returns 1 if the fifth character of the ROM version is 'T' (a development console). */
s32 scf_is_t10k(void) {
    s8 *version = (s8 *)rom_version;
    if (*version == 0) {
        get_rom_version();
    }
    return *(s8 *)(version + 4) == 0x54;
}
