/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Vars {
    u8 *list[15];
    s16 f3C;
    s16 f3E;
    f32 f40;
    f32 f44;
    u8 pad48[2];
    u8 f4A;
    u8 f4B;
} Vars;

extern void moby_set_state(void *o, u8 state, s32 type);
extern f32 collision_ground_height(u128, s32, s32, f32, f32);
extern u128 func_0047B420(u8 *);
extern s32 timer_tick_short(s16 *);
extern void func_L01_0042FA70(u128, u128, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void moby_delete(void *);
extern u128 D_00222C50;
u16 D_00221430 = 300;

/* State 0 sets f3E and f44; state 1 calls func_L01_0042FA70 per live listed moby and may call `moby_delete`. */
void func_L01_0042FE50(u8 *moby)
{
    Vars *vars = *(Vars **)(moby + 0xAC);
    s32 found;
    s32 i;
    u8 *m;

    switch (moby[0x20]) {
    case 0:
        moby_set_state(moby, 1, -1);
        vars->f3E = D_00221430;
        if (vars->f44 == -100000.0f) {
            vars->f44 = collision_ground_height(*(u128 *)(moby + 0x10), 0, 0, 0.5f, 32.0f) + 0.1f;
        }
        break;
    case 1:
        found = 0;
        for (i = 0; vars != NULL && i < vars->f3C; i++) {
            m = vars->list[i];
            if (m == NULL || m[0x20] == 0xFE || m[0x20] == 0xFD || (*(u16 *)(m + 0x34) & 2)
                || m[0x30] == 0 || *(void **)(m + 0xAC) == NULL) {
                vars->list[i] = NULL;
                continue;
            }
            func_L01_0042FA70(func_0047B420(m), D_00222C50, vars->f44, vars->f40, -11.0f, 0x1E, 7, 6, 2, 0x40, 2);
            found = 1;
        }
        if ((vars->f4A == 0 && (!found || timer_tick_short(&vars->f3E))) || (vars->f4A != 0 && vars->f4B != 0)) {
            moby_delete(moby);
        }
        break;
    }
}
