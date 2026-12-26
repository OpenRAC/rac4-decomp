/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct Type001F1480 {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Type001F1480;

typedef char Type001F1480_size_check[sizeof(Type001F1480) == 12 ? 1 : -1];
typedef char Type001F1480_alignment_check[__alignof__(Type001F1480) == 4 ? 1 : -1];

extern Type001F1480 message_records[];
extern s32 message_request_once_after_delay(s16, s16, u32, s32);
extern s32 func_0045E2D8(s16, s16, u32, s32);

typedef struct {
    u8 pad00[0x24];
    u32 flags;
    u8 pad28[0x14];
    u8 *moby;
} PalMobyHitRecord;

extern PalMobyHitRecord damage_queue[];

u8 *moby_damage_get(u8 *moby, s32 mask, s32 preserve);

extern s32 is_multiplayer, local_play_mode;
extern u32 play_time_frames;
extern void moby_update_tint(u8 *, u8 *);
extern s32 timer_tick_short(u16 *);
extern s32 timer_tick(s32 *);
extern u8 *vehicle_get(s32);
extern s32 func_L01_006652B8(void);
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
    timer_tick((s32 *)(vars + 0xF0));
    if (moby[0x2C] == 0xFF || (&damage_queue[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x1800, 0);
    }
    if (hit != NULL) {
        changed = 0;
        if (*(u16 *)(hit + 0x2A) == 0x2052) {
            s32 i = 0;
            u8 *p = vehicle_get(i);
            f32 total = 0.0f;
            f32 ratio, amount, health;
            while (i < func_L01_006652B8()) {
                if (p) {
                    u8 *obj = *(u8 **)(p + 0x2B0);
                    if (obj && *(s16 *)(obj + 0xBC) == 0x2038 &&
                        (*(s32 *)(p + 0x2B8) || *(s32 *)(p + 0x2BC))) {
                        u8 *data = *(u8 **)(obj + 0xAC);
                        total = (data[0x59] + data[0x5A]) * 6.0f;
                        goto found;
                    }
                }
                p = vehicle_get(++i);
            }
        found:
            amount = (f32)(s32)*(f32 *)(hit + 0x2C);
            ratio = amount / total;
            health = *(f32 *)(vars + 0x50);
            if (ratio >= 0.8f) amount = health - health;
            else amount = health - ratio * *(s32 *)(vars + 0x54);
            *(f32 *)(vars + 0x50) = amount;
            *(s16 *)(vars + 0x7A) = 10;
            changed = 1;
        } else if (is_multiplayer == 0 && local_play_mode == 0 && !*(s32 *)(vars + 0xF0)) {
            if (play_time_frames - message_records[0x721].f4 > 2700) {
                message_records[0x721].f4 = 0;
            }
            message_request_once_after_delay(0x32D6, 0x721, 1800, 2);
            *(f32 *)(vars + 0x50) -= (s32)*(f32 *)(hit + 0x2C);
            *(s32 *)(vars + 0xF0) = 10;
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
