#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
struct Moby {
    u8 _p0[0xF4];
    f32 fF4;
};

typedef struct Hero {
    u8 _p0[0x4D0];
    s32 f4D0;
    u8 _p4D4[0x520 - 0x4D4];
    f32 f520;
    u8 _p524[0x52C - 0x524];
    s16 f52C;
    u8 _p52E[0x1C60 - 0x52E];
    f32 f1C60;
    f32 f1C64;
    u8 _p1C68[0x25C4 - 0x1C68];
    f32 f25C4;
    u8 _p25C8[0x25CC - 0x25C8];
    s32 state;
    u8 _p25D0[0x25D8 - 0x25D0];
    s32 previous_state;
    u8 _p25DC[0x2EF0 - 0x25DC];
    Moby *moby;
} Hero;

extern f32 seconds_per_frame;

extern void moby_wobble(Moby *arg0, f32 *arg1, f32 *arg2, f32 fparg0, f32 fparg1, f32 fparg2);

/* In state 0x7E (also reached through 0x99), wobbles the hero's moby; while the value at 0x52C
   is set and 0x4D0 is clear, copies the value at 0x520 to the moby. */
void hero_update_moby_wobble(Hero *hero)
{
    if (hero->state == 0x7E || (hero->state == 0x99 && hero->previous_state == 0x7E)) {
        moby_wobble(hero->moby, &hero->f1C60, &hero->f1C64, 0.17453292f,
                      seconds_per_frame * 1.5707964f * hero->f25C4, seconds_per_frame * 2.0943952f * hero->f25C4);
    }
    if (hero->f52C != 0 && hero->f4D0 == 0) {
        hero->moby->fF4 = hero->f520;
    }
}
