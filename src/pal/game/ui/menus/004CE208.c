#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    u8 f10;
} Track;

typedef struct {
    u8 pad0[0x48];
    Track *f48[1];
} TrackSet;

typedef struct {
    u8 pad0[0x24];
    TrackSet *f24;
    u8 pad28[0x1C];
    f32 f44;
    u8 pad48[0x18];
    u32 f60;
    u8 pad64[0x94];
    f32 fF8;
} Model;

typedef struct {
    u8 pad0[0x20];
    Model *f20;
    Model *f24;
    Model *f28;
    u8 pad2C[0xC];
    s32 f38;
    u8 f3C;
    u8 pad3D[3];
    s32 f40[4];
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    u8 f60;
    u8 pad61[3];
} Record;

extern Record item_select_screens[];
extern u32 frame_counter;

extern s32 gui_context_current(void);
extern f32 math_sin(f32);
extern void func_00461E08(int);
extern s32 rand_below(s32);
extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void func_0046F008(void *);
extern void moby_update_pose(u8 *);
extern void moby_update_bounds(void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);

/* Pulses the colour and scale of the three models of the current record and steps the first one's animation. */
void func_004CE208(void) {
    Record *rec;
    Model *main;
    Model *first;
    Model *second;
    s32 shade;
    f32 scale;
    u32 packed;
    s32 track;

    rec = &item_select_screens[gui_context_current()];
    first = rec->f24;
    second = rec->f28;
    main = rec->f20;
    shade = (s32)(math_sin((f32)((s32)(frame_counter & 0x3F) - 0x20) * 0.09817477315664291f) * 32.0f + 96.0f);
    scale = math_sin((f32)((s32)(frame_counter & 0x1FF) - 0x100) * 0.012271846644580364f) * 0.5f;
    if (main != NULL) {
        main->fF8 = scale;
        main->f60 = (shade << 24) | (shade << 16) | (shade << 8) | 0x80;
        if (rec->f3C != 0) {
            func_00461E08(rec->f38);
            rec->f3C = 0;
        }
        if ((s32)main->f44 + 1 >= rec->f50 - rec->f5C) {
            track = rand_below(rec->f58);
            if (track == rec->f54) {
                if (rec->f60 == 0) {
                    rec->f60 = 1;
                } else {
                    do {
                        track = rand_below(rec->f58);
                    } while (track == rec->f54);
                    rec->f60 = 0;
                }
            }
            rec->f54 = track;
            rec->f50 = main->f24->f48[track]->f10;
            moby_start_anim_blend(main, main->f24->f48[rec->f40[track]], rec->f40[track], 0.0f, rec->f5C);
        }
        func_0046F008(main);
        moby_update_pose((u8 *)main);
        moby_update_bounds(main);
    }
    if (first != NULL && second != NULL) {
        packed = (shade << 24) | (shade << 16) | (shade << 8) | 0x80;
        first->fF8 = scale;
        first->f60 = packed;
        func_0046F008(first);
        moby_update_pose((u8 *)first);
        moby_update_bounds(first);
        second->f60 = packed;
        second->fF8 = scale;
        moby_attach_to_joint(first, second, 5, 0);
        func_0046F008(second);
        moby_update_pose((u8 *)second);
        moby_update_bounds(second);
    }
}
