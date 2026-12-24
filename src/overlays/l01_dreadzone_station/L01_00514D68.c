#include "common.h"

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 x9;
    u8 padA[2];
    s32 xC;
    s32 x10;
} Ent;

typedef struct {
    u16 f0;
    u8 pad2[10];
} Entry_1F1480;

typedef struct {
    u8 pad0[9];
    u8 x9;
    u8 padA[2];
} Slot;

extern Ent D_003AC108[];
extern Entry_1F1480 D_001F1400[];
extern u8 D_001F87F0[];

extern s32 func_0054AB98(s32 id, s32 *out);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_0045D7B0(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 func_0045DA70(s16 arg0, s16 arg1, u32 arg2, s32 arg3);

#define SLOT(idx, o) ((Slot *)&D_001F87F0[((o) - 1) % 20 * 0x304 + (idx) * 12])

/* Picks and queues the next eligible message entry, by priority, or a random one of the last kind. */
void func_L01_00514D68(void *object)
{
    s32 list[8];
    s32 list2[8];
    s32 o0;
    s32 o1;
    s32 o2;
    s32 o3;
    s32 i;
    s32 j;
    s32 k;
    s32 cnt;
    s32 n;
    s32 m;
    s32 ok;
    s32 found;
    s32 idx;
    s32 type;

    cnt = 0;
    for (i = 0; i < 6; i++) {
        if (D_003AC108[i].x0 == -1) continue;
        ok = 1;
        switch (D_003AC108[i].x8) {
        case 0:
            if (D_001F1400[D_003AC108[i].x4].f0 != 0) ok = 0;
            if (D_003AC108[i].xC == -1) {
                ok = 0;
            } else if (D_003AC108[i].xC != 0) {
                idx = func_0054AB98(D_003AC108[i].xC, &o0);
                if (SLOT(idx, o0)->x9 == 0) ok = 0;
            }
            if (D_003AC108[i].x10 != 0) {
                idx = func_0054AB98(D_003AC108[i].x10, &o1);
                if (SLOT(idx, o1)->x9 != 0) ok = 0;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            type = D_003AC108[i].x8;
            if (type != 4) {
                if (D_001F1400[D_003AC108[i].x4].f0 != 0) ok = 0;
            }
            if (type == 3) {
                if (func_004725D8(0.0f, 1.0f) > 0.95f) ok = 0;
            }
            if (D_003AC108[i].xC != 0) {
                idx = func_0054AB98(D_003AC108[i].xC, &o2);
                if (SLOT(idx, o2)->x9 == 0) ok = 0;
            }
            if (D_003AC108[i].x10 != 0) {
                idx = func_0054AB98(D_003AC108[i].x10, &o3);
                if (SLOT(idx, o3)->x9 != 0) ok = 0;
            }
            break;
        }
        if (ok) {
            list[cnt++] = i;
        }
    }

    found = 0;
    for (k = 0; k < 4; k++) {
        for (j = 0; j < cnt; j++) {
            if (D_003AC108[list[j]].x8 == k) {
                func_0045D7B0(D_003AC108[list[j]].x0, D_003AC108[list[j]].x4, 3, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                found = 1;
                break;
            }
        }
    }
    if (found) return;

    n = 0;
    for (m = 0; m < cnt; m++) {
        if (D_003AC108[list[m]].x8 == 4) {
            list2[n++] = list[m];
        }
    }
    if (n != 0) {
        k = func_00472560(n);
        func_0045DA70(D_003AC108[list2[k]].x0, D_003AC108[list[k]].x4, 3, 2);
    }
}
