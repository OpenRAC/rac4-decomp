#ifndef DISPLAY_SETUP_H
#define DISPLAY_SETUP_H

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

extern s32 D_00171D38[];
extern s32 D_0021DE6C;
extern s32 D_001DFCF0[];
extern s32 D_001D3F40[];
extern Video D_00206A40;
extern u64 D_001714F0[];
extern u64 D_00171580[];
extern u64 D_00171760[];
extern u64 D_001716F0[];
extern s32 D_0021DA34;
extern s32 D_0021DA30;

extern void func_00126E20(s32);
extern void func_004588D0(s32, s32, s32, s32, s32, s32);
extern void func_00447988(void);
extern s32 func_00131A08(s32, s32);
extern void func_00459430(void);
extern void func_004594C8(s32);
extern void func_00459408(void);
extern void func_00453608(void *, s32, s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern int func_00139130(u64 *, u64 *);
extern void func_L00_00726378(void);

#endif
