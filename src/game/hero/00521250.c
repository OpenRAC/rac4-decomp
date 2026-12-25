#include "common.h"

typedef struct Type1 {
    u8 pad000[0x370];
    s32 f370;
    u8 pad374[0x25CC - 0x374];
    s32 f25CC;
    s32 f25D0;
    s32 f25D4;
    s32 f25D8;
    s32 f25DC;
    s32 f25E0;
    s32 f25E4;
    s32 f25E8;
    s32 f25EC[8];
    s32 f260C[8];
    s32 f262C[8];
    s32 f264C;
} Type1;

/* pushes the current entry onto the three 8-deep history arrays and shifts the last-entry fields */
void func_00521250(Type1 *p) {
    s32 i;
    s32 n;
    s32 c;

    n = p->f264C;
    if (n >= 8) {
        n = 7;
    }
    for (i = n - 1; i >= 0; i--) {
        p->f25EC[i + 1] = p->f25EC[i];
        p->f260C[i + 1] = p->f260C[i];
        p->f262C[i + 1] = p->f262C[i];
    }
    c = p->f264C + 1;
    p->f264C = (c < 9) ? c : 8;
    p->f25EC[0] = p->f25CC;
    p->f260C[0] = p->f25D4;
    p->f262C[0] = p->f370;
    p->f25E4 = p->f25D8;
    p->f25E8 = p->f25DC;
    p->f25E0 = p->f370;
    p->f25D8 = p->f25CC;
    p->f25DC = p->f25D4;
}
