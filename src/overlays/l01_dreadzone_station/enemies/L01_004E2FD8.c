/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));
extern s64 func_L01_004E3748(u8 *object);
extern s32 func_L01_004E3690(u8 *);
extern void func_L01_004E35D0(void *arg0);
extern void func_L01_004E3640(void *object);
extern void func_L01_004E38D0(void *);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern s32 moby_handle_hit(void *p);
extern void moby_update_tint(void *, s32);
extern void func_L00_00658838(f32);
extern s32 timer_tick(void *p);
extern s32 rand_below(s32);
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_set_state(u8 *object, u8 new_state, s32 param);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_L00_0061E6E0(void *, s32, s32);
extern void func_L00_005F15B8(s32 arg0);
extern void moby_damage_sphere(void *, u128, s32, f32, f32, f32, s32, s32, s32);
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 *hero_pointers[];
extern s32 *hero_count_ptr;

typedef struct {
    u8 pad0[0x144];
    u8 *x144;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} Slot;
extern Slot cameras[];

/* Per-frame work of the boss before its state code: skips it once destroyed, else reacts to hits
   and the hero, now and then requests a taunt line, changes phase below 75% and 30% health, dies
   at 0 and takes over the camera slots. */
void func_L01_004E2FD8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 f20;
    s32 a1;
    s32 i;
    if (func_L01_004E3748(moby)) {
        if (vars[0x458] != 0) {
            if (func_L01_004E3690(moby) != 0) {
                func_L01_004E35D0(moby);
            }
        }
        return;
    }
    f20 = 0.0f;
    func_L01_004E38D0(moby);
    func_L01_00593D50(moby, 32.0f, -1.0f, f20);
    a1 = 1;
    if (*(f32 *)(hero_pointers[0] + 0x2E20) <= f20) {
        s32 b;
        if (D_0021E824 != 0) {
            a1 = 0;
        } else {
            b = D_0021E828;
            if (b == 1 && *(f32 *)(hero_pointers[1] + 0x2E20) <= f20) a1 = 0;
            else if (D_0021E824 != 0 || b != 1) a1 = 0;
        }
    }
    if (a1) {
        moby_handle_hit(moby);
    }
    moby_update_tint(moby, 0);
    func_L00_00658838(*(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284));
    f20 = *(f32 *)(vars + 0x280) / (f32)*(s32 *)(vars + 0x284);
    if (f20 > 0.25f) {
        if (timer_tick(vars + 0x544)) {
            *(s32 *)(vars + 0x544) = 0xA8C;
            switch (rand_below(4)) {
            case 0:
                message_request(0x2AE6, 0x43A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 1:
                message_request(0x2AE7, 0x43B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 2:
                message_request(0x2AE8, 0x43C, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            case 3:
                message_request(0x2AEC, 0x440, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                break;
            }
        }
    }
    if (*(s32 *)(vars + 0x54C) == 0) {
        if (f20 < 0.75f) {
            *(s32 *)(vars + 0x54C) = 1;
            moby_set_state(moby, 0xE, -1);
            if (moby[0x54] != 0x23) {
                moby_set_anim(moby, 0x23, 8, 0.0f);
            }
        }
    }
    if (*(s32 *)(vars + 0x54C) == 1) {
        if (f20 < 0.3f) {
            *(s32 *)(vars + 0x54C) = 2;
            moby_set_state(moby, 0xE, -1);
            if (moby[0x54] != 0x23) {
                moby_set_anim(moby, 0x23, 8, 0.0f);
            }
        }
    }
    if (*(f32 *)(vars + 0x280) <= 0.0f) {
        if (moby[0x54] != 0x21) {
            moby_set_anim(moby, 0x21, 10, 0.0f);
        }
        moby_set_state(moby, 0x17, -1);
        return;
    }
    func_L00_0061E6E0(moby, 5, -1);
    func_L01_004E3640(moby);
    func_L00_005F15B8((s32)moby);
    for (i = 0; i < *hero_count_ptr; i++) {
        Slot *e = &cameras[i];
        if (e->x144 == NULL) {
            e->x144 = moby;
            e->x148 = 0;
        }
    }
    moby_damage_sphere(moby, *(u128 *)(moby + 0x10), 0x400000, 3.0f, 1.0f, 1.0f, 0, 1, 0);
    vars[0x482] = 0;
}
