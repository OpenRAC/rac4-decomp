/* cflags: @divpad */
#include "common.h"
#include "pal/record_001F1480.h"
#include "pal/moby_hit_lookup.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 D_0021E8A4, D_0021E8A8;
extern u32 play_time_frames;
extern void moby_update_tint(u8 *, u8 *);
extern s32 timer_tick_short(u16 *);
extern s32 timer_tick_pal(s32 *);
extern u8 *vehicle_get_ntsc(s32);
extern s32 func_L02_006619D0(void);
extern void moby_set_tint(u8 *, s32, s32, void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_set_state(void *, u8, s32);

/* Apply the pending hit and clear its record index. */
s32 vehicle_health_handle_hit(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    s32 changed;
    moby_update_tint(moby, NULL);
    timer_tick_short((u16 *)(vars + 0x7A));
    timer_tick_pal((s32 *)(vars + 0xF0));
    if (moby[0x2C] == 0xFF || (&damage_queue[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x1800, 0);
    }
    if (hit != NULL) {
        changed = 0;
        if (*(u16 *)(hit + 0x2A) == 0x2052) {
            s32 i = 0;
            u8 *p = vehicle_get_ntsc(i);
            f32 total = 0.0f;
            f32 ratio, amount, health;
            while (i < func_L02_006619D0()) {
                if (p) {
                    u8 *obj = *(u8 **)(p + 0x2B0);
                    if (obj && *(s16 *)(obj + 0xBC) == 0x2038 &&
                        (*(s32 *)(p + 0x2B8) || *(s32 *)(p + 0x2BC))) {
                        u8 *data = *(u8 **)(obj + 0xAC);
                        total = (data[0x59] + data[0x5A]) * 6.0f;
                        goto found;
                    }
                }
                p = vehicle_get_ntsc(++i);
            }
        found:
            amount = (f32)(s32)*(f32 *)(hit + 0x2C);
            ratio = amount / total;
            health = *(f32 *)(vars + 0x50);
            if (ratio >= 0.8f) amount = health - health;
            else amount = health - ratio * *(s32 *)(vars + 0x54);
            *(f32 *)(vars + 0x50) = amount;
            *(s16 *)(vars + 0x7A) = 8;
            changed = 1;
        } else if (D_0021E8A4 == 0 && D_0021E8A8 == 0 && !*(s32 *)(vars + 0xF0)) {
            if (play_time_frames - message_records[0x721].f4 > 2250) {
                message_records[0x721].f4 = 0;
            }
            message_request_once_after_delay(0x32D6, 0x721, 1500, 2);
            *(f32 *)(vars + 0x50) -= (s32)*(f32 *)(hit + 0x2C);
            *(s32 *)(vars + 0xF0) = 8;
            changed = 1;
        }
        if (changed) {
            moby_set_tint(moby, 1, 0, NULL);
            sound_play_moby(0, 0, moby);
        }
        if (*(f32 *)(vars + 0x50) <= 0.0f) {
            moby_set_state(moby, 2, -1);
        }
    }
    moby[0x2C] = 0xFF;
    return 1;
}
