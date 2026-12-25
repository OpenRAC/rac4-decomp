/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad0[0x24];
    void *f24;
} Obj;

typedef struct {
    char pad[0x13B0];
    u8 f13B0;
    u8 f13B1;
    u8 pad2[2];
} State;

typedef struct {
    char pad[0x68];
    void *f68;
} Cls;

extern State shop_menu;
s32 D_0021FBB4 = 0;
s32 D_0021FBB0 = 0;
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern void *func_004D4710(void);
extern void func_00501498(void *);
extern void func_00505C90(void *);
extern void func_00497980(s32);
extern void func_0046D668(void);
extern void func_0046D6A8(s32, s32, s32, s32);
extern Obj *func_0046D708(s32, s32, const vu0_q *);
extern void moby_attach_to_joint(Obj *, Obj *, s32, s32);
extern void moby_start_anim_blend(Obj *, void *, s32, f32, s32);
extern s32 func_0047D4B0(s32);
extern s32 func_0047D420(s32);
extern void func_004D5BB0(Obj *, Obj *, s32);
extern void func_004D5BF0(Obj *, s32);
extern void func_0046E728(Obj *);
extern void moby_update_pose(Obj *);
extern void moby_update_bounds(Obj *);

/* Sets up the two preview objects of the menu and shows the current selection on them. */
void func_004D4798(void) {
    s32 saved;
    Obj *a;
    Obj *b;

    saved = gui_context_current();
    gui_context_select(0);
    func_00501498(func_004D4710());
    func_00505C90(func_004D4710());
    gui_context_select(saved);
    shop_menu.f13B1 = 1;
    shop_menu.f13B0 = 0;
    func_00497980(5);
    func_0046D668();
    func_0046D6A8(0x19, 0xC5, 0x32, 0x16B);
    {
        vu0_q pos = vu0_pack(vu0_pair_const(0xC0000000, 0), vu0_pair_const(0xBF4CCCCD, 0));
        a = func_0046D708(0, 0x268B, &pos);
    }
    {
        u64 zero = vu0_pair_const(0, 0);
        vu0_q pos = vu0_pack(zero, zero);
        b = func_0046D708(1, 0x271D, &pos);
    }
    moby_attach_to_joint(a, b, 5, 0);
    moby_start_anim_blend(a, ((Cls *)a->f24)->f68, 8, 0.0f, 0);
    D_0021FBB4 = func_0047D4B0(0);
    D_0021FBB0 = func_0047D420(0);
    func_004D5BB0(a, b, D_0021FBB4);
    func_004D5BF0(a, D_0021FBB0);
    func_0046E728(a);
    moby_update_pose(a);
    moby_update_bounds(b);
    func_0046E728(b);
    moby_update_pose(b);
    moby_update_bounds(b);
}
