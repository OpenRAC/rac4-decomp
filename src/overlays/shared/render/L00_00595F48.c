/* cflags: @divpad */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_view;
extern void (*D_002221E8[])(void);
extern void (*D_002221F8[])(void);
extern s32 D_0022249C;
extern s32 D_00222E30[];
extern s32 D_00222E40[];
extern s32 D_00222E50[];
extern s32 D_00222E90[];
extern s32 D_00222E60[];
extern s32 D_00222E70[];
extern s32 D_00222E80[];
extern s32 tie_instances;
extern s32 tie_instances_end;
extern s32 D_00222DE8;
extern s32 D_00222E10;
extern s32 D_00222E04;
extern s32 D_00222E08;
extern s32 D_00222E0C;
extern s32 D_00171D38[];
extern f32 D_002222CC;
extern f32 view_time_left[2];
extern void hero_update_part_visibility(void);
extern void func_L00_005AEA40(s32);
extern void func_L00_005AECE8(s32);
extern void func_004E7830(s32);
extern void func_004E7708(void);
extern void func_004E7688(void);
extern s32 level_frame_count;
extern void func_004494E8(s32, s32);

/* Draws one split-screen view: sets the player up, copies its frame registers in and out around the draw, and times it. */
void func_L00_00595F48(s32 view, s32 draw_arg, s32 keep_flag, s32 skip_flip)
{
    f32 start_time;
    s32 i;
    s32 j;

    current_view = view;
    hero_update_part_visibility();
    if (D_002221E8[view] != 0) {
        D_002221E8[view]();
    }
    func_L00_005AEA40(draw_arg);
    if (keep_flag == 0) {
        D_0022249C = 1;
    }
    i = current_view;
    tie_instances = D_00222E30[i];
    tie_instances_end = D_00222E40[i];
    D_00222DE8 = D_00222E50[i];
    D_00222E10 = D_00222E90[i];
    D_00222E04 = D_00222E60[i];
    D_00222E08 = D_00222E70[i];
    D_00222E0C = D_00222E80[i];
    start_time = (f32)*(volatile u32 *)0x10000800 / (D_00171D38[0] != 0 ? 11520.0f : 9600.0f);
    func_L00_005AECE8(view);
    view_time_left[view] = D_002222CC - start_time;
    j = current_view;
    D_00222E60[j] = D_00222E04;
    D_00222E70[j] = D_00222E08;
    D_00222E80[j] = D_00222E0C;
    if (j != 0) {
        tie_instances = D_00222E30[0];
        tie_instances_end = D_00222E40[0];
        D_00222DE8 = D_00222E50[0];
        D_00222E10 = D_00222E90[0];
        D_00222E04 = D_00222E60[0];
        D_00222E08 = D_00222E70[0];
        D_00222E0C = D_00222E80[0];
    }
    if (skip_flip == 0) {
        if (level_frame_count == 0) {
            func_004494E8(10, 0);
        }
        func_004E7830(1);
        func_004E7708();
        func_004E7688();
    }
    if (D_002221F8[view] != 0) {
        D_002221F8[view]();
    }
}
