#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x23];
    u8 f23;
} Obj;

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 id;
    Obj *obj;
    s32 fC;
    s32 f10, f14, f18, f1C, f20;
} MenuEntry;

extern MenuEntry D_00323130[];
extern s32 func_0045E038(s32);
extern Obj *func_0046D708(s32, s32, const vu0_q *);
extern s32 func_004FCE78(s32, s32 *, s32 *);

/* Fills in the six template entries (texts and ids), creates their objects and marks which are available. */
void func_004DC2C8(void)
{
    vu0_q place;
    s32 known;
    s32 waiting;
    s32 i;
    s32 count = 2;

    D_00323130[0].id = 0x26FA;
    D_00323130[0].f10 = func_0045E038(0x3247);
    D_00323130[0].f1C = func_0045E038(0x3259);
    D_00323130[0].f20 = func_0045E038(0x325F);
    D_00323130[0].f14 = func_0045E038(0x324D);
    D_00323130[0].f18 = func_0045E038(0x3253);
    D_00323130[0].fC = 4;
    D_00323130[1].id = 0x26FB;
    D_00323130[1].f10 = func_0045E038(0x3246);
    D_00323130[1].f1C = func_0045E038(0x3258);
    D_00323130[1].f20 = func_0045E038(0x325E);
    D_00323130[1].f14 = func_0045E038(0x324C);
    D_00323130[1].f18 = func_0045E038(0x3252);
    D_00323130[1].fC = 3;
    D_00323130[2].id = 0x26FC;
    D_00323130[2].f10 = func_0045E038(0x3245);
    D_00323130[2].f1C = func_0045E038(0x3257);
    D_00323130[2].f20 = func_0045E038(0x325D);
    D_00323130[2].f14 = func_0045E038(0x324B);
    D_00323130[2].f18 = func_0045E038(0x3251);
    D_00323130[2].fC = count;
    count = 5;
    D_00323130[3].id = 0x26FD;
    D_00323130[3].f10 = func_0045E038(0x3244);
    D_00323130[3].f1C = func_0045E038(0x3256);
    D_00323130[3].f20 = func_0045E038(0x325C);
    D_00323130[3].f14 = func_0045E038(0x324A);
    D_00323130[3].f18 = func_0045E038(0x3250);
    D_00323130[3].fC = 1;
    D_00323130[4].id = 0x26FE;
    D_00323130[4].f10 = func_0045E038(0x3249);
    D_00323130[4].f1C = func_0045E038(0x325B);
    D_00323130[4].f20 = func_0045E038(0x3261);
    D_00323130[4].f14 = func_0045E038(0x324F);
    D_00323130[4].f18 = func_0045E038(0x3255);
    D_00323130[4].fC = 6;
    D_00323130[5].id = 0x2716;
    D_00323130[5].f10 = func_0045E038(0x3248);
    D_00323130[5].f1C = func_0045E038(0x325A);
    D_00323130[5].f20 = func_0045E038(0x3260);
    D_00323130[5].f14 = func_0045E038(0x324E);
    D_00323130[5].f18 = func_0045E038(0x3254);
    D_00323130[5].fC = count;

    place = vu0_pack(vu0_pair_const(0xBF933333, 0x3CCCCCCD), vu0_pair_const(0x3C23D70A, 0));
    for (i = 0; i <= count; i++) {
        s32 id = D_00323130[i].id;
        Obj *obj = func_0046D708(i, id, &place);

        if (obj != 0) {
            D_00323130[i].obj = obj;
            obj->f23 = 0;
        }
        waiting = 0;
        known = D_00323130[i].enabled;
        D_00323130[i].enabled = func_004FCE78(id, &known, &waiting);
    }
}
