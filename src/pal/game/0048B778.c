#include "common.h"

typedef struct {
    s32 e[41][2];
    s32 x;
} Row14C;

typedef struct {
    u8 pad0[0xBD4];
    s32 baseBD4;            /* 0xBD4 */
    s32 tblBD8[254];        /* 0xBD8 */
    s32 tblFD0[12][2];      /* 0xFD0 */
    s32 tbl1030[6][0x834];  /* 0x1030 */
    u8 padD510[0x30C];
    s32 baseD81C;           /* 0xD81C */
    s32 tblD820[83][2];     /* 0xD820 */
    s32 padDAB8;
    s32 baseDABC;           /* 0xDABC */
} BigC20C0;

extern u8 D_00171DB8[];
extern BigC20C0 D_001C20C0;
extern Row14C D_001CFB80[];
extern Row14C D_001CFB84[];

void func_0048B778(s32 a0, s32 idx, s32 type, s32 *out1, s32 *out2, s32 unused) {
    *out1 = 0;
    *out2 = 0;
    switch (type) {
    case 2: {
        s32 k;
        s32 v;
        k = D_00171DB8[0xBD];
        if (k != 0) {
            k--;
        }
        v = *(s32 *)((u8 *)D_001C20C0.tbl1030 + k * 0x20D0 + idx * 4);
        if (v != 0) {
            *out1 = v + D_001C20C0.baseBD4;
        }
        break;
    }
    case 0: {
        s32 k;
        s32 v;
        k = D_00171DB8[0xBD];
        if (k != 0) {
            k--;
        }
        v = D_001C20C0.tblD820[idx + k][0];
        if (v != 0) {
            *out1 = D_001C20C0.baseD81C + v;
        }
        break;
    }
    case 3: {
        s32 v;
        s32 w;
        v = *(s32 *)((u8 *)D_001CFB80 + idx * 0x14C + D_00171DB8[0xBD] * 8);
        if (v != 0) {
            *out1 = D_001C20C0.baseDABC + v;
            w = D_001CFB84[idx].e[D_00171DB8[0xBD]][0];
            if (w != 0) {
                *out2 = D_001C20C0.baseDABC + w;
            }
        }
        break;
    }
    case 4: {
        s32 v;
        v = D_001C20C0.tblD820[idx][0];
        if (v != 0) {
            *out1 = D_001C20C0.baseD81C + v;
        }
        break;
    }
    case 1: {
        s32 k;
        s32 v;
        k = D_00171DB8[0xBD];
        if (k != 0) {
            k--;
        }
        v = D_001C20C0.tblBD8[idx + k];
        if (v != 0) {
            *out1 = D_001C20C0.baseBD4 + v;
        }
        break;
    }
    case 5:
        break;
    case 6: {
        s32 v;
        s32 w;
        v = D_001C20C0.tblFD0[idx][0];
        if (v != 0) {
            *out1 = D_001C20C0.baseBD4 + v;
        }
        w = D_001C20C0.tblFD0[idx + 1][0];
        if (w != 0) {
            *out2 = D_001C20C0.baseBD4 + w;
        }
        break;
    }
    }
}
