/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x44];
    s32 handle;
    u8 pad48[0x8];
    u8 f50[0xD0];
    u8 f120[0x10];
} State;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 started;
    u8 pad21[0x8B];
    State *state;
    u8 padB0[0x40];
    vu0_q fF0;
} Obj;

/* First lane of a 4-float scale vector {0.05f, 0.05f, 0.05f, 0}, reached gp-relative. */
f32 D_L07_00221CE0 = 0.05f;

extern void func_L07_0053ECC0(Obj *, void *, s32, s32, s32, s32, s32, s32, s32, s32, void *);
extern void func_004DFF28(s32 *handle_ptr, s32 owner, s32 param);
extern void func_L07_0053EFC0(Obj *, void *, s32);
extern void func_L01_00599C28(void *, vu0_q, void *, void *);
extern void func_L07_00499C30(Obj *);

static inline void vec_copy(vu0_q *dst, vu0_q *src)
{
    *dst = *src;
}

/* Copies moby->fF0 and moby->pos, starts the effect once, restarts the state handle, then passes the xyz movement of
   moby->pos since the copy to func_L01_00599C28 and calls func_L07_00499C30. */
void func_L07_00499B30(Obj *moby)
{
    State *state = moby->state;
    vu0_q saved_f0;
    vu0_q saved_pos;
    vu0_q moved;
    s32 *handle;
    void *f50;

    if (state != 0) {
        vec_copy(&saved_f0, &moby->fF0);
        handle = &state->handle;
        vec_copy(&saved_pos, &moby->pos);
        f50 = state->f50;
        if (moby->started == 0) {
            func_L07_0053ECC0(moby, f50, 0, 0, 0, 0, 0, 0, 0, 0, &D_L07_00221CE0);
            moby->started = 1;
            *handle = -1;
        }
        func_004DFF28(handle, (s32)moby, 0);
        func_L07_0053EFC0(moby, f50, 0);
        __asm__("vsub.xyz %0, %1, %2" : "=j"(moved) : "0"(moby->pos), "j"(saved_pos));
        func_L01_00599C28(state->f120, moved, &saved_f0, &moby->fF0);
        func_L07_00499C30(moby);
    }
}
