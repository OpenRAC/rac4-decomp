#include "common.h"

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

extern Record D_0030EAA0[];
extern u32 D_002212CC;

extern s32 func_00505B20(void);
extern f32 func_00454158(f32);
extern void func_00461E08(int);
extern s32 func_00472560(s32);
extern void func_0046FB90(void *, void *, s32, f32, s32);
extern void func_0046F008(void *);
extern void func_0046EDD8(u8 *);
extern void func_00470FD0(void *);
extern void func_0047A158(void *, void *, s32, s32);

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

    rec = &D_0030EAA0[func_00505B20()];
    first = rec->f24;
    second = rec->f28;
    main = rec->f20;
    shade = (s32)(func_00454158((f32)((s32)(D_002212CC & 0x3F) - 0x20) * 0.09817477315664291f) * 32.0f + 96.0f);
    scale = func_00454158((f32)((s32)(D_002212CC & 0x1FF) - 0x100) * 0.012271846644580364f) * 0.5f;
    if (main != NULL) {
        main->fF8 = scale;
        main->f60 = (shade << 24) | (shade << 16) | (shade << 8) | 0x80;
        if (rec->f3C != 0) {
            func_00461E08(rec->f38);
            rec->f3C = 0;
        }
        if ((s32)main->f44 + 1 >= rec->f50 - rec->f5C) {
            track = func_00472560(rec->f58);
            if (track == rec->f54) {
                if (rec->f60 == 0) {
                    rec->f60 = 1;
                } else {
                    do {
                        track = func_00472560(rec->f58);
                    } while (track == rec->f54);
                    rec->f60 = 0;
                }
            }
            rec->f54 = track;
            rec->f50 = main->f24->f48[track]->f10;
            func_0046FB90(main, main->f24->f48[rec->f40[track]], rec->f40[track], 0.0f, rec->f5C);
        }
        func_0046F008(main);
        func_0046EDD8((u8 *)main);
        func_00470FD0(main);
    }
    if (first != NULL && second != NULL) {
        packed = (shade << 24) | (shade << 16) | (shade << 8) | 0x80;
        first->fF8 = scale;
        first->f60 = packed;
        func_0046F008(first);
        func_0046EDD8((u8 *)first);
        func_00470FD0(first);
        second->f60 = packed;
        second->fF8 = scale;
        func_0047A158(first, second, 5, 0);
        func_0046F008(second);
        func_0046EDD8((u8 *)second);
        func_00470FD0(second);
    }
}
