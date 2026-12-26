/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 mode, pad21[2], life;
    u8 pad24[0x1C];
    u32 f40;
    f32 f44;
    u8 pad48[0xC];
    u8 f54, pad55[0x1F];
    u16 flags;
    u8 pad76[0x4A];
    vu0_q transform[3];
    vu0_q fF0;
} AfterimageMoby;

typedef struct {
    vu0_q positions[8], vectors[8];
    u8 pad100[0x10];
    s32 delays[4];
    AfterimageMoby *copies[4];
    f32 factors[4];
    s16 head, length;
    AfterimageMoby *original;
    s32 count, active;
} History;

extern void afterimage_clear(History *);
extern void moby_update_bounds(AfterimageMoby *);

/* Records the trail object's position and angles, places each copy its delay behind, and ends
   the trail when the object is gone or every copy has faded out. */
void afterimage_update(History *history, s32 ticks)
{
    AfterimageMoby *copy;
    s32 i, empty;
    if (!history->active) return;
    if (!history->original || history->original->mode == 0xFE || history->original->mode == 0xFD) {
        afterimage_clear(history);
        return;
    }
    *(vu0_q *)((history->head << 4) + (u32)history) = history->original->position;
    ((vu0_q *)history)[history->head + 8] = history->original->fF0;
    history->head = (history->head + 1) % 8;
    history->length++;
    history->length = history->length > 8 ? 8 : history->length;
    for (i = 0; i < history->count; i++) {
        s32 length = history->length;
        s32 delay = history->delays[i];
        if (length >= delay) {
            s32 slot;
            vu0_q pos;
            f32 factor;
            copy = history->copies[i];
            slot = (history->head - delay + 8) % 8;
            copy->f40 = history->original->f40;
            copy->f54 = history->original->f54;
            copy->f44 = history->original->f44;
            pos = *(vu0_q *)((slot << 4) + (u32)history);
            copy->position = pos;
            copy->fF0 = ((vu0_q *)history)[slot + 8];
            factor = history->factors[i];
            if (factor != 0.0f) {
                vu0_q delta = vu0_sub_xyz(pos, history->original->position);
                delta = vu0_scale_xyz(delta, vu0_float_x(factor));
                pos = vu0_add_xyz(pos, delta);
                copy->position = pos;
            }
            moby_update_bounds(copy);
            {
                AfterimageMoby *original = history->original;
                if (original->flags & 0x8000) {
                    copy->transform[0] = original->transform[0];
                    copy->transform[1] = original->transform[1];
                    copy->transform[2] = original->transform[2];
                }
            }
        }
    }
    if (!ticks) return;
    empty = 1;
    for (i = 0; i < history->count; i++) {
        AfterimageMoby *item = history->copies[i];
        if (item) {
            s32 amount = item->life;
            if (amount > ticks) amount = ticks;
            item->life -= amount;
            if (item->life) empty = 0;
        }
    }
    if (empty) afterimage_clear(history);
}
