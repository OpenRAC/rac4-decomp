#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Builds a four-byte block on the stack, passes it as the fourth argument to `snd_cd_read`, then calls func_00159128, `snd_dispatch_callbacks` and `snd_cd_sync`(0). */
extern u8 disc_read_spindle_control;
extern void func_00159128(void);
extern void snd_dispatch_callbacks(void);
extern s32 snd_cd_sync(s32 arg0);
extern void snd_cd_read(s32 arg0, s32 arg1, s32 arg2, void *arg3);

/* Reads disc sectors into dest with a mode block of 0x20 and the byte at `disc_read_spindle_control`, then waits
   for the read to finish. */
void snd_cd_read_sync(s32 sector, s32 sector_count, s32 dest) {
    u8 read_mode[4];

    read_mode[0] = 0x20;
    read_mode[1] = disc_read_spindle_control;
    read_mode[2] = 0;
    read_mode[3] = 0;
    snd_cd_read(sector, sector_count, dest, read_mode);
    func_00159128();
    snd_dispatch_callbacks();
    snd_cd_sync(0);
}
