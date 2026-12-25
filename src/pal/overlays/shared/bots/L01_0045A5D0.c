/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern u8 D_0021DEC3[];
extern s64 func_L01_0045D380(void *);
extern s32 func_L01_0045C5A0(u8 *);
extern void func_L01_0045AC58(u8 *);
extern void func_L01_0045D240(void *);
extern s32 text_id_remap(s32);
extern s32 func_L01_005926C8(u8 *, s32, s32);
extern void func_L01_0056B7C8(void *);
extern s32 moby_handle_hit(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern f32 func_00488A58(void *);
extern s32 func_004765F0(void *);
extern void moby_set_state(void *, u8, s32);
extern void moby_update_tint(u8 *, u8 *);
extern void func_L01_005AC970(u8 *, s32, s32);
extern void func_L01_0045B258(u8 *);
extern void func_L00_005F15B8(s32);
extern void func_L01_0045AD40(u8 *);
extern u8 func_00483368(void *);
extern s32 timer_tick_short(s16 *);

/* Update the paired objects and save the first active position. */
void func_L01_0045A5D0(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    if (func_L01_0045D380(obj)) {
        if (vars[0x458] && vars[0x45A] && func_L01_0045C5A0(obj)) {
            func_L01_0045AC58(obj);
            func_L01_0045D240(obj);
        }
        return;
    }
    if (D_0021DEC3[0]) {
        if (*(s16 *)(obj + 0xBC) != 0x2727) {
            func_L01_005926C8(obj, 0x2727, text_id_remap(*(s16 *)(obj + 0xBC)));
            func_L01_005926C8(*(u8 **)(vars + 0xAC), 0x2726,
                              text_id_remap(*(s16 *)(*(u8 **)(vars + 0xAC) + 0xBC)));
        }
    } else if (*(s16 *)(obj + 0xBC) == 0x2727) {
        func_L01_005926C8(obj, 0x2130, text_id_remap(*(s16 *)(obj + 0xBC)));
        func_L01_005926C8(*(u8 **)(vars + 0xAC), 0x2133,
                          text_id_remap(*(s16 *)(*(u8 **)(vars + 0xAC) + 0xBC)));
        func_L01_0056B7C8(obj);
        func_L01_0056B7C8(*(u8 **)(vars + 0xAC));
    }
    if (moby_handle_hit(obj)) sound_play_moby(8, 0, obj);
    if (func_00488A58(obj) <= 0.0f && func_004765F0(obj) &&
        !(*(s32 *)((u8 *)func_004765F0(obj) + 4) & 0x100)) {
        moby_set_state(obj, 2, 2);
    }
    moby_update_tint(obj, NULL);
    if (*(f32 *)(vars + 0x280) < *(s32 *)(vars + 0x284) * 0.5f) {
        if (*(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) & 6) {
            *(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) &= ~6;
            *(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) |= 0x18;
        }
    }
    if (obj[0x20] == 9 || obj[0x20] == 6) *(s32 *)(vars + 0x50) &= ~8;
    else *(s32 *)(vars + 0x50) |= 8;
    func_L01_005AC970(obj, 5, -1);
    func_L01_0045B258(obj);
    func_L00_005F15B8((s32)obj);
    func_L01_0045AD40(obj);
    vars[0x482] = 0;
    if (func_00483368(obj)) *(s16 *)(vars + 0x60E) = 0;
    else timer_tick_short((s16 *)(vars + 0x60E));
    if (!vars[0x61A] && *(s32 *)(vars + 0x140)) {
        *(vu0_q *)(vars + 0x590) = *(vu0_q *)(obj + 0x10);
        vars[0x61A] = 1;
    }
}
