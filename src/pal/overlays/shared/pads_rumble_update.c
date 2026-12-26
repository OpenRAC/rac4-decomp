#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 v;
    u8 b;
} S_Out;

typedef struct {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
    u8 pad18A[0x559 - 0x18A];
    u8 f559;
    u8 pad55A[0x5C0 - 0x55A];
} S_Ent;

extern S_Ent main_pad[];
extern s32 pad_rumble_pulse_accumulators[];
extern u8 pad_rumble_enabled[];
s32 D_0021E734 = 0;
extern f32 view_black_fade;

extern s32 rumble_slots_step(S_Out *, S_Ent *);

void pads_rumble_update(void)
{
    S_Out out;
    s32 i;

    for (i = 0; i < 8; i++) {
        S_Ent *e = &main_pad[i];
        if (e->f559 != 0) {
            rumble_slots_step(&out, e);
            if (pad_rumble_enabled[i] != 0 && (D_0021E734 == 1 || view_black_fade < 1.0f)) {
                s32 v;
                v = pad_rumble_pulse_accumulators[i] += out.v;
                if (v >= 0x100) {
                    e->f188 = 1;
                    pad_rumble_pulse_accumulators[i] = v - 0xFF;
                } else {
                    e->f188 = 0;
                }
                e->f189 = out.b;
            }
        } else {
            e->f188 = 0;
            e->f189 = 0;
        }
    }
}
