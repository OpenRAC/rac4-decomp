/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
typedef unsigned int Quadword __attribute__((mode(TI)));
s32 area_contains_point(Quadword, s32);                       /* extern */
u8 *squad_get_pal(void);                                /* extern */
#include "pal/l05_00363038.h"

/* Returns 1 when none of the ten heroes and four other listed objects stands inside the area
   picked from the vars, or when there is no area. */
s32 turret_area_is_clear(void *moby) {
    s32 var_16_2;
    s32 var_17;
    s32 var_18;
    u8 **var_16;
    void *temp_2;
    void *temp_5;
    void *var_3;

    temp_5 = *(void **)((u8 *)moby + 0xAC);
    if (*(u8 *)((u8 *)temp_5 + 0x54A) == 0) {
        goto block_2;
    }
    var_18 = *(s32 *)((u8 *)temp_5 + 0x534);
    goto block_4;
block_2:
    var_18 = *(s32 *)((u8 *)temp_5 + 0x540);
block_4:
    if (var_18 != -1) {
        goto block_7;
    }
    return 1;
block_6:
    return 0;
block_7:
    var_17 = 0;
    var_16 = hero_list;
    var_3 = *var_16;
    do {
        if (var_3 != 0 && area_contains_point(*(Quadword *)((u8 *)var_3 + 0xA0), var_18) == 0) return 0;
        var_3 = *++var_16;
    } while (++var_17 < 10);
    var_16_2 = 0;
loop_14:
    temp_2 = *(void **)((u32)squad_get_pal() + ((u32)var_16_2 << 2) + 0x1D0);
    if (temp_2 == NULL) {
        goto block_18;
    }
    if (area_contains_point(*(Quadword *)((u8 *)temp_2 + 0x10), var_18) == 0) {
        goto block_17;
    }
    goto block_18;
block_17:
    goto block_6;
block_18:
    var_16_2 = var_16_2 + 1;
    if (var_16_2 < 4) {
        goto loop_14;
    }
    return 1;
}
