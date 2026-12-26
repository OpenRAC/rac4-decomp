#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_005BCBF0(void *, void *, s32);
extern void sound_instance_bind_update(void *a0);
extern s32 sound_system_short[];

/* Sets up the block at `sound_system_short` from the header at arg0 and runs each entry through the copy and fixup calls */
void level_sounds_load(s32 *arg0, s32 *arg1) {
    s32 n;
    s32 i;
    u8 *ptr;
    u8 *src;

    src = (u8 *)arg0 + 0x10;
    n = arg0[0];
    sound_system_short[0xAC] = n;
    if (n != 0) {
        sound_system_short[0xAD] = *arg1;
        *arg1 = (*arg1 + n * 0x90 + 0x3F) & 0xFFFFFFC0;
        func_L00_005BCAE0((void *)sound_system_short[0xAD], 0, sound_system_short[0xAC] * 0x90);
        for (i = 0; i < sound_system_short[0xAC]; i++) {
            ptr = (u8 *)sound_system_short[0xAD] + i * 0x90;
            func_L00_005BCBF0(ptr, src, 0x90);
            sound_instance_bind_update(ptr);
            src += 0x90;
        }
    } else {
        sound_system_short[0xAD] = 0;
    }
}
