#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8[10];
    s32 f30;
} Type1;

extern Type1 D_30D038[];

/* Initializes the five 0x34-byte table entries at D_30D038. */
void func_004C6070(void) {
    Type1 *p;
    s32 n;

    p = &D_30D038[0];
    n = 0;
    p->f0 = 0x30F3;
    p->f8[n++] = 8;
    p->f8[n++] = 0x25;
    p->f8[n++] = 0xA;
    p->f8[n++] = 0xB;
    p->f4 = n;
    p->f30 = 0x25;

    p = &D_30D038[1];
    n = 0;
    p->f0 = 0x30F4;
    p->f8[n++] = 0xD;
    p->f8[n++] = 0x9;
    p->f8[n++] = 0xF;
    p->f8[n++] = 0xC;
    p->f8[n++] = 0xE;
    p->f4 = n;
    p->f30 = 0xF;

    p = &D_30D038[2];
    n = 0;
    p->f0 = 0x30F5;
    p->f8[n++] = 0x11;
    p->f8[n++] = 0x12;
    p->f8[n++] = 0x17;
    p->f8[n++] = 0x10;
    p->f8[n++] = 0x13;
    p->f8[n++] = 0x14;
    p->f4 = n;
    p->f30 = 0x17;

    p = &D_30D038[3];
    n = 0;
    p->f0 = 0x30F6;
    p->f8[n++] = 0x15;
    p->f8[n++] = 0x19;
    p->f8[n++] = 0x26;
    p->f8[n++] = 0x16;
    p->f8[n++] = 0x18;
    p->f4 = n;
    p->f30 = 0x26;

    p = &D_30D038[4];
    n = 0;
    p->f0 = 0x30F7;
    p->f8[n++] = 0x1C;
    p->f8[n++] = 0x22;
    p->f8[n++] = 0x27;
    p->f8[n++] = 0x1A;
    p->f8[n++] = 0x24;
    p->f4 = n;
    p->f30 = 0x27;
}
