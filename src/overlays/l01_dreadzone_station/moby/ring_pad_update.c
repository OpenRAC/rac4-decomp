/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 mode;
    u8 pad[0x18];
} SlotState;

extern void ui_ranked_list_set_priority_forward(u8 *, s32, s32);
extern void callback_list_append(void *, void *, u8 *);
extern void prompt_claim(s32, s32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 ring_pad_activate_once(u8 *);
extern void ring_pad_draw_rings(void);
extern void ui_player_open_menu_page(s32, s32);
extern s32 sound_voice_is_active(s32, u8 *);
extern SlotState player_prompt_slots[];
extern u8 draw_callbacks;
extern u8 *hero_pointers[];
extern s32 game_state;
s32 D_0021E814 = 0;

/* Act on the active actors tied to this object that are within 1.0 of it. */
void ring_pad_update(u8 *moby)
{
    vu0_q vectors[2];
    vu0_q result;
    u8 *hero;
    u8 **hero_entry;
    SlotState *state;
    s32 i;
    s32 value;
    s32 mode;
    f32 limit;

    if (ring_pad_activate_once(moby))
        return;

    ui_ranked_list_set_priority_forward(moby, 14, -1);
    if (!sound_voice_is_active(0, moby))
        sound_play_moby(0, 4, moby);
    if (moby[0x20] != 1)
        return;

    callback_list_append(&draw_callbacks, ring_pad_draw_rings, moby);
    limit = 1.0f;
    hero = hero_pointers[0];
    hero_entry = hero_pointers;
    state = player_prompt_slots;
    i = 0;
    do {
        if (hero && *(u8 **)(hero + 0x2EC) == moby &&
            *(s16 *)(hero + 0x2FE) == 0 && *(s32 *)(hero + 0x25CC) != 20) {
            vu0_q a = *(vu0_q *)(hero + 0xA0);
            vu0_q b = *(vu0_q *)(moby + 0x10);

            vu0_q t;

            __asm__("vsub.xyz %0, %0, %1\n\t"
                    "vmul.xyzw %0, %0, %0\n\t"
                    "vaddy.x %0, %0, %0y"
                    : "=j"(t) : "j"(a), "0"(b));
            __asm__("vsqrt Q, %1x\n\t"
                    "sqc2 %1, %0\n\t"
                    "vwaitq\n\t"
                    "vaddq.x %1, $vf0, Q\n\t"
                    "qmfc2.ni %2, %1"
                    : "=m"(vectors[0]), "+j"(t), "=r"(result));
            vectors[1] = t;
            if (vec_x(result) < limit && *(s32 *)(hero + 0x25CC) != 125) {
                prompt_claim(i, 12, 0x3228);
                if (*(s32 *)(*(u8 **)(hero + 0x2F00) + 0x1A4) & 0x10) {
                    value = 12;
                    mode = state->mode;
                    if (mode == value) {
                        mode = 2;
                        value = game_state;
                        if (value != mode && D_0021E814 != mode)
                            ui_player_open_menu_page(*(s32 *)(hero + 0x2F10), 24);
                    }
                }
            }
        }
        hero_entry++;
        i++;
        state++;
        hero = *hero_entry;
    } while (i < 10);
}
