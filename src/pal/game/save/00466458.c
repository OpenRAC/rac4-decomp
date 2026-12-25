#include "common.h"
#include "names/pal/resident_data.h"

typedef struct State {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0x19C];
    s32 x1B0;
} State;

extern State D_001719C8;
extern s32 memcard_request_flags;
extern u8 D_002214E0__pal;
extern u8 D_002214E8__pal;
s32 D_0021F1D8 = 0;
s32 D_0021F1DC = 0;
s32 D_0021F1E0 = 0;
s32 D_0021F1E4 = 0;
s32 D_0021F1E8 = 0;
s32 D_0021F1EC = 0;

extern void func_00466760(void);
extern s32 func_004662F8(s32 a);

/* Posts a memory card request. Kinds 1 and 2 take slot `slot` and two callbacks (2 probably
   without asking first), 3 takes a slot, a value and a callback, 4 records a slot from 0 to 4
   and a callback, and 5 to 7 only set a request bit. Returns nonzero only for an accepted kind
   4. */
s32 func_00466458(s32 kind, s32 slot, s32 arg_b, s32 arg_c) {
    s32 r;
    s32 f;
    s32 m1;
    s32 m2;
    s32 m3;

    r = 0;
    switch (kind) {
    case 1:
    case 2:
        D_0021F1EC = slot;
        D_0021F1D8 = arg_b;
        D_0021F1DC = arg_c;
        D_001719C8.x1B0 = 0;
        D_0021F1E0 = 0;
        D_0021F1E4 = 0;
        D_0021F1E8 = 0;
        D_002214E8__pal = 0;
        D_002214E0__pal = 0;
        func_00466760();
        D_001719C8.x10 = 0;
        memcard_request_flags &= ~4;
        memcard_request_flags |= 2;
        memcard_request_flags &= ~0x10;
        memcard_request_flags &= ~0x4000;
        if (kind == 2) {
            memcard_request_flags |= 0x4000;
        }
        break;
    case 3:
        D_0021F1E4 = arg_c;
        D_001719C8.x1B0 = 0;
        D_001719C8.x10 = 0;
        D_0021F1E0 = arg_b;
        D_0021F1EC = slot;
        D_0021F1D8 = 0;
        D_0021F1DC = 0;
        D_0021F1E8 = 0;
        D_002214E8__pal = 0;
        func_00466760();
        D_002214E0__pal = 1;
        memcard_request_flags |= 4;
        memcard_request_flags &= ~2;
        memcard_request_flags &= ~0x10;
        memcard_request_flags &= ~0x4000;
        break;
    case 4:
        r = func_004662F8(slot);
        if (r != 0) {
            D_0021F1E8 = arg_c;
            memcard_request_flags |= 0x10;
            memcard_request_flags &= ~4;
            memcard_request_flags &= ~2;
            D_001719C8.x1B0 = 0;
            D_001719C8.x10 = 0;
            D_0021F1D8 = 0;
            D_0021F1DC = 0;
            D_0021F1E0 = 0;
            D_0021F1E4 = 0;
            D_002214E8__pal = 0;
            D_002214E0__pal = 0;
            func_00466760();
        }
        break;
    case 6:
        D_001719C8.x1B0 = 0;
        memcard_request_flags |= 0x800;
        break;
    case 5:
        memcard_request_flags |= 8;
        break;
    case 7:
        memcard_request_flags |= 0x200;
        break;
    }
    return r;
}
