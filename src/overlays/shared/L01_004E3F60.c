#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_005E6560();
extern void func_L00_00764E68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_L01_004E4308(void *object);
extern u8 func_L01_004E4358(void *arg0);
extern s32 func_L01_00585BB0(u8 *object);
extern s32 func_L01_00585D40(void *arg0);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern s32 current_level;
extern u32 D_0021DA70;
extern s32 current_mission;
extern s32 moby_array_short;
extern s32 D_222D60;
extern s32 D_28BFE0[];

typedef struct Type1 {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x18];
    s32 f6C[1];
    s32 f70[1];
    u8 f74;
    u8 f75;
    u8 f76;
    u8 f77;
} Type1;

typedef struct Type2 {
    u16 f0;
    u32 f4;
    s32 f8;
} Type2;

typedef struct Type3 {
    u8 pad0[0x6180];
    Type2 f6180;
} Type3;

extern Type3 D_1F1400[];

/* Updates the linked object's counters, reports progress over its chain of linked records and advances its state. */
void func_L01_004E3F60(u8 *object) {
    Type1 *linked;
    Type1 *node;
    Type3 *base;
    Type2 *p;
    s32 count;
    s32 total;
    s32 idx;
    s32 i;
    s32 j;
    s16 *ent;
    s32 r;

    linked = *(Type1 **)(object + 0xAC);
    if (func_L01_00585D40(object) != 0) {
        return;
    }
    if (object[0x20] == 0) {
        func_L01_004E4308(object);
    }
    if (object[0x20] != 1) {
        return;
    }
    linked->f75 = func_L01_004E4358(object);
    if (linked->f74 != 0) {
        if (linked->f77 != 0) {
            func_L00_00764E68(0, func_L00_005C9F50(0x34B5), linked->f75, linked->f76);
        } else {
            r = func_L00_005C9F50(0x255C);
            func_L00_00764E68(0, r, linked->f76 - linked->f75, linked->f76);
        }
    } else if ((current_level == 0xE || current_level == 0x22) && current_mission == 3) {
        total = 0;
        count = 0;
        for (idx = linked->f50; idx >= 0; idx = node->f50) {
            node = *(Type1 **)(moby_array_short + (idx << 8) + 0xAC);
            for (i = 0; i < 1; i++) {
                if (node->f6C[i] != -1) {
                    total++;
                    if (func_L00_005E6560(moby_array_short + (node->f6C[i] << 8)) == 0) {
                        count++;
                    }
                }
            }

            for (j = 0; j < 1; j++) {
                if (node->f70[j] != -1) {
                    ent = (s16 *)D_28BFE0[node->f70[j]];
                    while ((node->f70[j] & 0xFF) != 0xFF && !(D_222D60 < node->f70[j]) && ent != 0) {
                        if (ent[-1] < 0 && ent != (s16 *)D_28BFE0[node->f70[j]]) {
                            break;
                        }
                        r = moby_array_short + ((*(u16 *)ent & 0x7FFF) << 8);
                        if (r == 0) {
                            break;
                        }
                        total++;
                        ent++;
                        if (func_L00_005E6560(r) == 0) {
                            count++;
                        }
                    }
                }
            }
        }
        if (count != 0) {
            func_L00_00764E68(0, func_L00_005C9F50(0x376F), count, total);
        } else {
            base = D_1F1400;
            if (base->f6180.f0 == 0) {
                p = &base->f6180;
                p->f0++;
                if (p->f4 < D_0021DA70) {
                    p->f4 = D_0021DA70;
                }
                p->f8 = p->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
            }
            func_L00_00764E68(0, func_L00_005C9F50(0x34B5), linked->f75, linked->f76);
        }
    }
    if (func_L01_00585BB0(object) != 0) {
        func_L01_00591BD8(object, 2, -1);
    }
}
