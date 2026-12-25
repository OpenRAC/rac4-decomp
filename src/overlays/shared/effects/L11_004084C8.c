#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 x10;
    u128 x20;
} Node;

typedef struct {
    s32 x0;
    Node *x4;
    Node *x8;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
} Moby;

extern s32 timer_tick(void *);
extern void moby_delete(void *);
extern s32 rand_below(s32);
extern void sound_play_class_on_moby(s32 a, s32 b, Moby *m, s32 c);
extern u128 vector_lerp(u128, u128, f32);
extern s32 rand_int(s32, s32);
extern void func_0044E100(void *, u128 *, u128 *, s32, s32, s32, void *, s32, s32, s32);
extern f32 D_0022258C;
extern s32 D_00222520;
extern u8 D_0039CA70[];

/* Update of the sweeping arc: deletes itself when the timer ends. Every 10th frame it may, by
   chance, play a sound and add a beam between points interpolated along its two records. */
void func_L11_004084C8(Moby *moby) {
    Vars *vars = moby->xAC;
    u128 start;
    u128 end;

    if (timer_tick(vars)) {
        moby_delete(moby);
        return;
    }
    if (*(s32 *)vars % 10 != 0) {
        return;
    }
    if ((D_0022258C < 0.95f && rand_below(3) == 0) || (D_0022258C > 0.95f && rand_below(3) == 0)) {
        sound_play_class_on_moby(1, 4, moby, 0x275C);
        start = vector_lerp((*(Node **)((u8 *)vars + 4))->x10, (*(Node **)((u8 *)vars + 4))->x20, (f32)*(s32 *)vars / 180.0f);
        end = vector_lerp((*(Node **)((u8 *)vars + 8))->x10, (*(Node **)((u8 *)vars + 8))->x20, (f32)*(s32 *)vars / 180.0f);
        func_0044E100(&D_00222520, &start, &end, rand_int(0x3C, 0x5A), 2, 1, D_0039CA70, 0, 0, -0x5556);
    }
}
