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

extern Profile D_00172160;
extern s32 *D_0021DDA4;
extern u8 *D_0021DFE8;
extern s32 D_0021E734;
extern u8 D_00171D38[];
extern Rec D_002121A0[];
extern u8 D_002124F0[];

extern void func_00453718(void *, const void *, s32);
extern Player *func_00510BE8(s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void func_01E9E798(void);
extern void func_0015C760(void);

s32 func_L00_00703588(s32 a0, s32 a1, s32 a2, void *src) {
    u8 buf[16];
    u8 t;
    s32 team;
    s32 i;
    s32 j;
    Player *p;
    Link *l;

    func_00453718(buf, src, 1);
    t = buf[0];
    if (t == 0xFF) {
        team = -1;
    } else {
        team = t & 0xF;
    }
    if (team == D_00172160.f10) {
        D_0021E734 = 1;
        D_00171D38[5] = 0;
        for (j = 0; j < *D_0021DDA4; j++) {
            p = func_00510BE8(j);
            if (p != 0 && (l = p->x2F28) != 0 && l->x4 != 0) {
                func_00453718(&D_002121A0[j], l->x4, 0xC0);
            }
        }
        func_00453718(D_002124F0, D_0021DFE8, 0x1C4);
        D_0021DFE8 = D_002124F0;
        func_0015C750(D_00172160.f10);
        func_0015B370();
        func_01E9E798();
        func_0015C760();
        D_00172160.x250 = D_00172160.x258 = 1;
        for (i = 0; i < *D_0021DDA4; i++) {
            p = func_00510BE8(i);
            if (p != 0 && (l = p->x2F28) != 0) {
                l->x4 = &D_002121A0[i];
            }
        }
    }
    return 1;
}
