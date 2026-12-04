#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 x250;
    u8 pad251[0x258 - 0x251];
    s32 x258;
} Profile;

typedef struct {
    s32 x0;
    void *x4;
} Link;

typedef struct {
    u8 pad0[0x2F28];
    Link *x2F28;
} Player;

typedef struct {
    u8 b[0xC0];
} Rec;

extern Profile D_001721E0;
extern s32 *D_0021DE2C;
extern u8 *D_L00_0021E070;
extern s32 D_0021E7B4;
extern u8 D_00171DB8[];
extern Rec D_00212220[];
extern u8 D_00212570[];

extern void func_00453F30(void *, const void *, s32);
extern Player *func_00511CC0(s32);
extern void func_0015C760(s32);
extern void func_0015B380(void);
extern void func_01E9E798(void);
extern void func_0015C770(void);

s32 func_L00_00707320(s32 a0, s32 a1, s32 a2, void *src) {
    u8 buf[16];
    u8 t;
    s32 team;
    s32 i;
    s32 j;
    Player *p;
    Link *l;

    func_00453F30(buf, src, 1);
    t = buf[0];
    if (t == 0xFF) {
        team = -1;
    } else {
        team = t & 0xF;
    }
    if (team == D_001721E0.f10) {
        D_0021E7B4 = 1;
        D_00171DB8[5] = 0;
        for (j = 0; j < *D_0021DE2C; j++) {
            p = func_00511CC0(j);
            if (p != 0 && (l = p->x2F28) != 0 && l->x4 != 0) {
                func_00453F30(&D_00212220[j], l->x4, 0xC0);
            }
        }
        func_00453F30(D_00212570, D_L00_0021E070, 0x1C4);
        D_L00_0021E070 = D_00212570;
        func_0015C760(D_001721E0.f10);
        func_0015B380();
        func_01E9E798();
        func_0015C770();
        D_001721E0.x250 = D_001721E0.x258 = 1;
        for (i = 0; i < *D_0021DE2C; i++) {
            p = func_00511CC0(i);
            if (p != 0 && (l = p->x2F28) != 0) {
                l->x4 = &D_00212220[i];
            }
        }
    }
    return 1;
}
