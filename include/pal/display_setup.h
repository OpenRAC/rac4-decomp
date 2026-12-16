#ifndef PAL_DISPLAY_SETUP_H
#define PAL_DISPLAY_SETUP_H

#include "common.h"

typedef struct {
    u8 pad0[0x150];
    s16 width, height;
    s16 pad154[2];
    s16 bufferWidth, bufferHeight;
} Video;

typedef struct {
    u8 pad0[0x240];
    s32 left, right, top, bottom;
} Clip;

extern s32 D_00171DB8[];
extern s32 D_0021DEF4;
extern s32 D_001DFD70[];
extern s32 D_001D3FC0[];
extern Video D_00206AC0;
extern Clip D_L01_0023FF40;
extern u64 D_00171570[];
extern u64 D_00171600[];
extern u64 D_001717E0[];
extern u64 D_00171770[];
extern s32 D_0021DAB4;
extern s32 D_0021DAB0;
extern u64 D_L01_00243900[];

extern void func_00126E20(s32);
extern void func_004590E8(s32, s32, s32, s32, s32, s32);
extern void func_00447FC8(void);
extern s32 func_00131A08(s32, s32);
extern void func_00459C48(void);
extern void func_00459CE0(s32);
extern void func_00459C20(void);
extern void func_00453E20(void *, s32, s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern int func_00139130(u64 *, u64 *);
extern void func_L00_00726378(void);

#endif
