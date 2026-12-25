#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    void *f1C;
} Type2;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x18 - 8];
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x30 - 8];
} Type5;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    Type5 *f28;
    u8 pad2C[4];
} Type6;

typedef struct {
    u8 pad0[8];
    s32 f8;
    Type4 *fC;
    u8 pad10[0x34 - 0x10];
    s32 f34;
    Type6 *f38;
} Type7;

typedef struct {
    u8 pad0[0x170];
    Type3 *f170;
    Type7 *f174;
    s32 f178;
    u8 pad17C[0x1C8 - 0x17C];
    s32 f1C8;
} Type1;

extern Type2 *func_L00_005BD3C0(s16);
extern void func_L00_0066CCE8(void *, s32);
extern void func_L00_0066CD78(s32);
extern void moby_pool_release(void *);
extern void func_L01_00591BD8(void *a, s32 b, s32 c);
extern void func_L01_0059B8E0(void *, void *);

/* Lets go of the rider: stops its sound and effects, shows it again and either revives it in
   state 1 or removes it through state 3. */
void func_L01_0048AB58(void *moby, Type1 *vars, s32 keep_alive) {
    Type7 *rider_data;
    Type3 *rider;
    Type2 *v;
    Type4 *p;
    Type6 *q;
    Type5 *r;
    s32 i;
    s32 j;

    rider_data = vars->f174;
    rider = vars->f170;
    v = func_L00_005BD3C0(*(s16 *)&vars->f1C8);
    if (v != 0 && rider == v->f1C && v->f10 != 0) {
        func_L00_0066CD78(vars->f1C8);
        vars->f1C8 = -1;
    }
    func_L01_0059B8E0(vars->f170, (u8 *)vars + 0xCE0);
    if (rider_data->f8 != 0) {
        p = rider_data->fC;
        for (i = 0; i < rider_data->f8; i++) {
            func_L01_0059B8E0(vars->f170, (u8 *)vars + (p->f4 * 0x80 + 0x1E0));
            p++;
        }
    }
    if (rider_data->f34 != 0) {
        q = rider_data->f38;
        for (j = 0; j < rider_data->f34; j++) {
            if (q->f24 != 0) {
                r = q->f28;
                for (i = 0; i < q->f24; i++) {
                    func_L01_0059B8E0(vars->f170, (u8 *)vars + (r->f4 * 0x80 + 0x1E0));
                    r++;
                }
            }
            q++;
        }
    }
    vars->f170->f34 |= 0x41;
    vars->f170->f34 &= 0xEFFF;
    vars->f170->f98 = 0;
    func_L00_0066CCE8(vars->f170, 1);
    vars->f170->f98 = 0;
    if (keep_alive != 0) {
        func_L01_00591BD8(vars->f170, 1, -1);
        vars->f170->f34 |= 2;
        moby_pool_release(vars->f170);
    } else {
        vars->f170->f30 = 0xFF;
        func_L01_00591BD8(vars->f170, 3, -1);
    }
    vars->f174 = 0;
    vars->f170 = 0;
    vars->f178 = 0;
}
