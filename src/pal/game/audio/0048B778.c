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

/* Looks up where a sound file of the given kind and index starts and, for some kinds, a second
   location; both stay 0 when there is no entry. Some kinds are offset by the byte at
   D_00171DB8+0xBD, probably the language. */
void func_0048B778(s32 a0, s32 index, s32 kind, s32 *start, s32 *end, s32 unused) {
    *start = 0;
    *end = 0;
    switch (kind) {
    case 2: {
        s32 language;
        s32 v;
        language = D_00171DB8[0xBD];
        if (language != 0) {
            language--;
        }
        v = *(s32 *)((u8 *)D_001C20C0.tbl1030 + language * 0x20D0 + index * 4);
        if (v != 0) {
            *start = v + D_001C20C0.baseBD4;
        }
        break;
    }
    case 0: {
        s32 language;
        s32 v;
        language = D_00171DB8[0xBD];
        if (language != 0) {
            language--;
        }
        v = D_001C20C0.tblD820[index + language][0];
        if (v != 0) {
            *start = D_001C20C0.baseD81C + v;
        }
        break;
    }
    case 3: {
        s32 v;
        s32 w;
        v = *(s32 *)((u8 *)D_001CFB80 + index * 0x14C + D_00171DB8[0xBD] * 8);
        if (v != 0) {
            *start = D_001C20C0.baseDABC + v;
            w = D_001CFB84[index].e[D_00171DB8[0xBD]][0];
            if (w != 0) {
                *end = D_001C20C0.baseDABC + w;
            }
        }
        break;
    }
    case 4: {
        s32 v;
        v = D_001C20C0.tblD820[index][0];
        if (v != 0) {
            *start = D_001C20C0.baseD81C + v;
        }
        break;
    }
    case 1: {
        s32 language;
        s32 v;
        language = D_00171DB8[0xBD];
        if (language != 0) {
            language--;
        }
        v = D_001C20C0.tblBD8[index + language];
        if (v != 0) {
            *start = D_001C20C0.baseBD4 + v;
        }
        break;
    }
    case 5:
        break;
    case 6: {
        s32 v;
        s32 w;
        v = D_001C20C0.tblFD0[index][0];
        if (v != 0) {
            *start = D_001C20C0.baseBD4 + v;
        }
        w = D_001C20C0.tblFD0[index + 1][0];
        if (w != 0) {
            *end = D_001C20C0.baseBD4 + w;
        }
        break;
    }
    }
}
