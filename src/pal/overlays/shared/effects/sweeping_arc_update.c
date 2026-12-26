#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_11.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 start_point;
    u128 end_point;
} Node;

typedef struct {
    s32 frames;
    Node *first_line;
    Node *second_line;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

extern s32 timer_tick_pal(void *);
extern void moby_delete_pal(void *);
extern s32 rand_below_pal(s32);
extern void sound_play_class_on_moby_pal(s32 a, s32 b, Moby *m, s32 c);
extern u128 vector_lerp(u128, u128, f32);
extern s32 rand_int_pal(s32, s32);
extern void ribbon_moby_request_spawn(void *, u128 *, u128 *, s32, s32, s32, void *, s32, s32, s32);
extern f32 D_0022260C;
extern s32 D_002225A0;
extern u8 sweeping_arc_style[];

/* Update of the sweeping arc: deletes itself when the timer ends. Every 10th frame it may, by
   chance, play a sound and add a beam between points interpolated along its two records. */
void sweeping_arc_update(Moby *moby) {
    Vars *vars = moby->pvars;
    u128 start;
    u128 end;

    if (timer_tick_pal(vars)) {
        moby_delete_pal(moby);
        return;
    }
    if (*(s32 *)vars % 10 != 0) {
        return;
    }
    if ((D_0022260C < 0.95f && rand_below_pal(3) == 0) || (D_0022260C > 0.95f && rand_below_pal(3) == 0)) {
        sound_play_class_on_moby_pal(1, 4, moby, 0x275C);
        start = vector_lerp((*(Node **)((u8 *)vars + 4))->start_point, (*(Node **)((u8 *)vars + 4))->end_point, (f32)*(s32 *)vars / 180.0f);
        end = vector_lerp((*(Node **)((u8 *)vars + 8))->start_point, (*(Node **)((u8 *)vars + 8))->end_point, (f32)*(s32 *)vars / 180.0f);
        ribbon_moby_request_spawn(&D_002225A0, &start, &end, rand_int_pal(0x32, 0x4B), 2, 1, sweeping_arc_style, 0, 0, -0x5556);
    }
}
