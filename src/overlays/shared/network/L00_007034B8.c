#include "common.h"
#include "names/level_00.h"

extern void func_L00_005BCBF0(void *dst, void *src, s32 n);
extern void func_L00_006BD738(u8 *player, u8 *input);
extern u8 *hero_by_player[];

/* Copies a 16-byte message and, if the addressed hero has network data, passes it to
   func_L00_006BD738, which accumulates it for a remote hero. Returns 16. */
s32 func_L00_007034B8(s32 unused0, s32 unused1, s32 unused2, void *message) {
    u8 buffer[0x10];
    u8 *hero;
    s64 a1;
    s32 b;
    u8 *tmp;

    func_L00_005BCBF0(buffer, message, 0x10);
    hero = hero_by_player[buffer[0xD] & 0xF];
    a1 = 0;
    if (hero == NULL)
        goto check;
    if (*(s32 *)(hero + 0x25CC) == 0x9B)
        goto check;
    tmp = *(u8 **)(hero + 0x2F28);
    if (tmp == NULL)
        goto check;
    b = *(u32 *)(tmp + 4) != 0;
    a1 = b;
check:
    if ((a1 & 0xFF) != 0)
        func_L00_006BD738(hero, buffer);
    return 0x10;
}
