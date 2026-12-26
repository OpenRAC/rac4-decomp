#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void hero_play_footstep_sound(u8 *p, s32 a, s32 b, s32 en, s32 t);
extern void hero_play_sound(u8 *a0, s32 a1, s32 a2);
typedef struct {
    s16 active;
    s16 type;
    s16 timer;
    s16 arg;
} QueuedSound;
typedef struct {
    u8 pad0[1083];
    u8 b1083;
    u8 pad1[11552 - 1084];
    QueuedSound slots[2];
} Self_6CA3C0;
extern s32 timer_tick_short(s16 *timer);

/* PAL: from rac3-decomp's func_L39_0063A230 */
void hero_queued_sounds_update_mp(Self_6CA3C0 *self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (timer_tick_short(&self->slots[i].timer) == 2) {
            self->slots[i].active = 0;
            if (self->slots[i].type == 28) {
                ((void (*)(Self_6CA3C0 *self, s32 a, s32 b, s32 c, s32 d))hero_play_footstep_sound)(self, self->b1083, 1, 1, 50);
            } else {
                ((void (*)(Self_6CA3C0 *self, s32 type, s32 arg))hero_play_sound)(self, self->slots[i].type, self->slots[i].arg);
            }
        }
    }
}
