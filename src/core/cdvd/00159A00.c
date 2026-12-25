#include "common.h"

/* Builds a four-byte block on the stack, passes it as the fourth argument to func_001593C8, then calls func_00159128, func_00157F98 and func_00159488(0). */
extern u8 D_0021DD84;
extern void func_00159128(void);
extern void func_00157F98(void);
extern s32 func_00159488(s32 arg0);
extern void func_001593C8(s32 arg0, s32 arg1, s32 arg2, void *arg3);

/* Reads disc sectors into dest with a mode block of 0x20 and the byte at D_0021DD84, then waits
   for the read to finish. */
void func_00159A00(s32 sector, s32 sector_count, s32 dest) {
    u8 read_mode[4];

    read_mode[0] = 0x20;
    read_mode[1] = D_0021DD84;
    read_mode[2] = 0;
    read_mode[3] = 0;
    func_001593C8(sector, sector_count, dest, read_mode);
    func_00159128();
    func_00157F98();
    func_00159488(0);
}
