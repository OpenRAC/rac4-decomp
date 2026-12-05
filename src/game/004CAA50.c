#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_0045E038(s32);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_00499CE0(s32 arg0);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_004CAF30(s32 arg0);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505238(s32 handle, u32 value);
extern s32 func_00506120(u32 id, u32 value);
extern void *func_0054A980(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);

typedef struct { u8 b[8]; } Q8;
typedef struct {
    s32 f0, f4, f8, fC;
    Q8 f10;
    s32 f18, f1C;
} Rec;
typedef struct {
    u8 pad[0x34];
    Rec r[4];
} T171948;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Rec2;
typedef struct {
    s8 s[4][0x40];
    s32 h;
} Slot;
typedef struct { u8 b[8]; } Desc;

extern T171948 D_00171948;
extern s8 D_0021FA48[];
extern s8 D_0021FA50[];
extern s8 D_0021FA60[];
extern s8 D_0021FA70[];
extern Rec2 D_003D2618[];
extern Desc D_1CDF50[];
extern Desc D_1CDFD0[];
extern s32 D_2218F8;
extern Slot D_30E5C8[];

// Updates the on-screen widgets of one player slot.
void func_004CAA50(s32 arg0) {
    if (func_004CAF30(arg0) != 0) {
        s32 t, sec, tl, h, m;
        Q8 q;
        Q8 *pq;
        void *e;
        func_0011D920(D_30E5C8[arg0].s[0], D_0021FA48, D_00171948.r[arg0].f4, func_0045E038(0x2F1F));
        t = D_00171948.r[arg0].fC / 60;
        sec = t % 60;
        tl = t / 60;
        h = tl / 60;
        m = tl % 60;
        if (h >= 0x3E8) {
            h = 0x3E7;
            m = 0x3B;
            sec = 0x3B;
        }
        func_0011D920(D_30E5C8[arg0].s[1], D_0021FA50, h, m, sec);
        pq = &D_00171948.r[arg0].f10;
        q = *pq;
        func_0011D920(D_30E5C8[arg0].s[2], D_0021FA60, q.b[6], q.b[5], q.b[7]);
        e = func_0054A980(func_0054AAD8(D_00171948.r[arg0].f0));
        func_0011D920(D_30E5C8[arg0].s[3], D_0021FA70, func_0045E038(*(s32 *)((u8 *)e + 4)));
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f0), 1);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f4), 1);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f8), 1);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].fC), 1);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f1C), 0);
        if (D_00171948.r[arg0].f8 > 0) {
            func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f18), 1);
        } else {
            func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f18), 0);
        }
        if (D_30E5C8[arg0].h != 0) {
            func_00499CE0(D_30E5C8[arg0].h);
            D_30E5C8[arg0].h = 0;
        }
        D_30E5C8[arg0].h = func_00499CA0(&D_1CDF50[D_00171948.r[arg0].f0 % 20], -1);
        func_00506120(func_004A1A60(&D_2218F8, D_003D2618[arg0].f10), D_30E5C8[arg0].h);
    } else {
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f0), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f4), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f8), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].fC), 0);
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f1C), 1);
        func_00505238(func_004A1A60(&D_2218F8, D_003D2618[arg0].f1C), func_0045E038(0x238));
        func_00504F68(func_004A1A60(&D_2218F8, D_003D2618[arg0].f18), 0);
        if (D_30E5C8[arg0].h != 0) {
            func_00499CE0(D_30E5C8[arg0].h);
            D_30E5C8[arg0].h = 0;
        }
        D_30E5C8[arg0].h = func_00499CA0(&D_1CDFD0[arg0], -1);
        func_00506120(func_004A1A60(&D_2218F8, D_003D2618[arg0].f10), D_30E5C8[arg0].h);
    }
}
