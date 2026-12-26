/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x23];
    u8 alpha;
    u8 pad024[0x12];
    u16 f36;
    u8 pad038[0x74];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q fC0;
    vu0_q fD0;
} Moby;

extern s32 jumping_bot_is_out(void *);
extern s32 moby_motion_update(void *);
extern void jumping_bot_mark_tactical_map(void *, s32);
extern s32 draw_callback_queue_add(void *, void *, s32);
extern f32 int_move_toward(s32 *, s32, s32);
extern void moby_pack_render_fields_pal(void *, u32, u64, u64, u64);

// Ticks the bot's fade-out timer, scaling its orientation and lighting as it goes.
void jumping_bot_fade_out(Moby *moby) {
    u8 *vars;
    s32 timer;

    if (jumping_bot_is_out(moby) == 0) {
        vars = moby->vars;
        moby_motion_update(moby);
        if (vars[0x482] == 0) {
            draw_callback_queue_add(jumping_bot_mark_tactical_map, moby, 0);
        }
        if (vars[0x505] != 0) {
            timer = vars[0x505];
            int_move_toward(&timer, 0xFF, 4);
            if ((vars[0x505] = *(u8 *)&timer) < 0xFF) {
                vu0_q s = vu0_float_x((f32)timer / 255.0f);
                moby->fC0 = vu0_scale_xyz(moby->fC0, s);
                moby->fD0 = vu0_scale_xyz(moby->fD0, s);
            }
            moby_pack_render_fields_pal(moby, 0xFF209010, 15, 15, 0);
            moby->alpha = 0x46 - (timer >> 3);
            moby->f36 |= 8;
        }
    }
}
