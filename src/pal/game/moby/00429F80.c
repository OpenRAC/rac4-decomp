#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *moby_spawn_pal(s32 classId, s32 flags);

/* Spawns a moby of class 0x24F0 at the source's position and rotation, with the given matrix and
   settings in its pvars. Returns it, or 0. */
u8 *func_00429F80(u8 *source, s32 value, u8 *matrix, s32 kind, s32 flag)
{
    u8 *moby = moby_spawn_pal(0x24F0, 0x90);

    if (moby != NULL) {
        u8 *vars;
        u8 *source_owner;
        moby[0x20] = 1;
        *(u16 *)(moby + 0x32) = *(u16 *)(source + 0x32);
        moby[0x30] = 0xFF;
        moby[0x31] = 1;
        vars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *(u128 *)(source + 0x10);
        source_owner = *(u8 **)(source + 0xB8);
        if (source_owner == NULL)
            source_owner = source;
        *(u8 **)(moby + 0xB8) = source_owner;
        *(u128 *)(moby + 0xF0) = *(u128 *)(source + 0xF0);
        *(u128 *)(moby + 0xC0) = *(u128 *)(source + 0xC0);
        *(u128 *)(moby + 0xD0) = *(u128 *)(source + 0xD0);
        *(u128 *)(moby + 0xE0) = *(u128 *)(source + 0xE0);
        *(f32 *)(moby + 0x70) = 0.1f;
        vars[0x4C] = flag;
        *(s32 *)(vars + 0x44) = 30;
        vars[0x4F] = kind;
        *(u128 *)(vars + 0x00) = *(u128 *)(matrix + 0x00);
        *(u128 *)(vars + 0x10) = *(u128 *)(matrix + 0x10);
        *(u128 *)(vars + 0x20) = *(u128 *)(matrix + 0x20);
        *(u128 *)(vars + 0x30) = *(u128 *)(matrix + 0x30);
        *(s32 *)(vars + 0x40) = value;
        *(s32 *)(vars + 0x48) = -1;
        vars[0x4D] = 0;
    }
    return moby;
}
