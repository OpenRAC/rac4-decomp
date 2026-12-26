#include "common.h"
#include "names/pal/levels.h"

/* Address-only markers: retail reaches these through $gp ($gp = 0x2259FF = D_00220E7C + 0x4B83 (src/pal/game/network/guber_type7_spawn_event.c)). */
s32 D_L05_00222010 = 0;
s32 D_00222018 = 0;

/* Returns the spawner's table for a query kind and stores its size: 16 bytes for kind 11, 8
   bytes for kind 20, otherwise 0. From rac3-decomp's func_L04_00313D88. */
s32 *wave_spawner_get_interface_l05(s32 a0, s32 a1, s32 *a2) {
    switch (a1) {
    case 11:
        *a2 = 16;
        return &D_00222018;
    case 20:
        *a2 = 8;
        return &D_L05_00222010;
    }
    return 0;
}
