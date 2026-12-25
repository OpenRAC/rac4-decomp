#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x10];
    u8 f10;
} Clip;

typedef struct {
    u8 pad0[0x48];
    Clip *f48[1];
} Info;

typedef struct {
    u8 pad0[0x23];
    u8 f23;
    Info *f24;
    u8 pad28[0x4C];
    u16 f74;
} Model;

typedef struct {
    u8 pad0[0x20];
    Model *f20;
    Model *f24;
    Model *f28;
    u8 pad2C[0x14];
    s32 f40[4];
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    u8 f60;
    u8 pad61[3];
} Record;

extern Record item_select_screens[];
extern u8 moby_class_slot[];
extern u8 D_00171DEB[];
extern s32 is_online_game;
extern s32 D_0021EDD8;

extern s32 gui_context_current(void);
extern void func_0046D668(void);
extern void func_0046D6A8(s32, s32, s32, s32);
extern Model *func_0046D708(s32, s32, const vu0_q *);
extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void func_0047EB60(Model *, s32);
extern void func_0046E728(Model *);
extern void moby_update_pose(Model *);
extern void moby_update_bounds(Model *);
extern s32 func_0047D420(s32);
extern s32 func_0047D4B0(s32);
extern void func_004CD700(Model *, s32);
extern void func_004CD6B0(Model *, Model *, s32);
extern void moby_attach_to_joint(Model *, Model *, s32, s32);

/* Sets up the three models of the current record, in the places for a normal or a wide screen, and draws them. */
void func_004CD048(void) {
    Record *rec = &item_select_screens[gui_context_current()];

    rec->f40[0] = 0;
    rec->f40[1] = 1;
    rec->f40[2] = 2;
    rec->f54 = 0;
    rec->f58 = 3;
    rec->f5C = 10;
    rec->f60 = 0;
    func_0046D668();
    func_0046D6A8(0x1B, 0xB2, 0x32, 0x16B);
    rec->f20 = NULL;
    rec->f24 = NULL;
    rec->f28 = NULL;
    if (moby_class_slot[0x23F7] != 0xFF) {
        vu0_q place, xy, zw;
        s32 track;

        xy = vu0_pair_const_q(0xC0000000, 0);
        zw = vu0_pair_const_q(0xBF19999A, 0);
        place = vu0_join(xy, zw);
        if (D_00171DEB[0] != 0) {
            xy = vu0_pair_const_q(0xC0400000, 0);
            place = vu0_join(xy, zw);
        }
        rec->f20 = func_0046D708(0, 0x23F7, &place);
        track = rec->f40[rec->f54];
        moby_start_anim_blend(rec->f20, rec->f20->f24->f48[track], track, 0.0f, 0);
        rec->f50 = rec->f20->f24->f48[track]->f10;
        rec->f20->f74 |= 0x1003;
        func_0047EB60(rec->f20, 1);
        func_0046E728(rec->f20);
        moby_update_pose(rec->f20);
        moby_update_bounds(rec->f20);
    }
    if (moby_class_slot[0x268B] != 0xFF) {
        vu0_q place, xy, zw;
        vu0_q *at;

        xy = vu0_pair_const_q(0xC0400000, 0);
        zw = vu0_pair_const_q(0xBF4CCCCD, 0);
        place = vu0_join(xy, zw);
        at = &place;
        if (D_00171DEB[0] != 0) {
            xy = vu0_pair_const_q(0xC0500000, 0);
            place = vu0_join(xy, zw);
        }
        rec->f24 = func_0046D708(1, 0x268B, at);
        moby_start_anim_blend(rec->f24, rec->f24->f24->f48[8], 8, 0.0f, 0);
        func_004CD700(rec->f24, func_0047D420(0));
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            rec->f24->f23 = 0;
        } else {
            rec->f24->f23 = 0x80;
        }
        if (moby_class_slot[0x271D] != 0xFF) {
            vu0_q origin;

            origin = pcpyld_asm(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
            rec->f28 = func_0046D708(2, 0x271D, &origin);
            moby_attach_to_joint(rec->f24, rec->f28, 5, 0);
            if (is_online_game == 0 && D_0021EDD8 == 1) {
                rec->f28->f23 = 0;
            } else {
                rec->f28->f23 = 0x80;
            }
        } else {
            if (rec->f20 != NULL) {
                rec->f20->f23 = 0x80;
            }
            rec->f24->f23 = 0;
        }
        func_004CD6B0(rec->f24, rec->f28, func_0047D4B0(0));
        func_0046E728(rec->f24);
        moby_update_pose(rec->f24);
        moby_update_bounds(rec->f24);
    }
}
