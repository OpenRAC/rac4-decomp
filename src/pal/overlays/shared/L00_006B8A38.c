/* cflags: -ffast-math */
#include "common.h"

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

typedef struct Part {
    u8 pad0[0x23];
    u8 x23;
    u8 pad24[0x74 - 0x24];
    u16 x74;
} Part;

typedef struct Cfg {
    u8 pad0[0x32];
    u8 x32;
    u8 pad33;
    s8 x34;
} Cfg;

extern s32 D_0021E734;
extern Cfg *D_0021E078;
extern s32 D_0021DE98;
extern u32 D_0021DAF0;
extern E_001F1480 D_001F1480[];

extern s32 func_0054A308(s32, s32);
extern void func_0047F5F8(Part *);
extern void func_L00_005CABB0(s32, s32, s32, s32);
extern s32 func_00516810(u8 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern void func_00524CF8(u8 *, s32, s32, s32, s32, f32, f32);
extern void func_005153A0(u8 *, s32, s32, s32);
extern void func_0046D258(u8 *, s32, void *);
extern f32 func_00472EB8(f32, f32);
extern void func_00493228(void *, u8 *, f32);

static inline void record(s32 idx) {
    E_001F1480 *e = &D_001F1480[idx];
    u32 v;

    if (e->count <= 0xFFFE) {
        e->count++;
    }
    v = D_0021DAF0;
    if (e->unk4 < v) {
        e->unk4 = v;
    }
    e->unk8 = e->unk8 | (1 << ((D_0021DE98 - 1) % 20)) | 0x80000000;
}

void func_L00_006B8A38(u8 *p) {
    u8 buf[16];
    s32 hit;
    s32 i;
    u8 *src;
    f32 k;
    f32 m;
    f32 a;
    f32 b;
    f32 lim;
    u32 v;
    s32 hit2;

    if (F(p, Part *, 0x2340) != 0) {
        if (D_0021E734 == 1) {
            hit = 0;
            if (F(p, u8 *, 0x2EF4) != 0 && F(F(p, u8 *, 0x2EF4), s16, 0x2DC) == 6) {
                hit = 1;
            }
            if (F(p, s16, 0x2F8) != 0) {
                F(p, Part *, 0x2340)->x74 = 1;
                F(p, Part *, 0x2344)->x74 = 1;
            } else if (F(p, s32, 0x2368) == 0x11 && func_0054A308(F(p, s32, 0x26E4), 0x11) != 0 && !hit) {
                F(p, Part *, 0x2340)->x74 = 2;
                F(p, Part *, 0x2344)->x74 = 2;
            } else {
                F(p, Part *, 0x2340)->x74 = 0;
                F(p, Part *, 0x2344)->x74 = 0;
            }
            if (hit) {
                F(p, Part *, 0x2340)->x74 = 0;
                F(p, Part *, 0x2344)->x74 = 0;
            }
            if (D_0021E078->x32 != 0 && D_0021E078->x34 != 0 && F(p, s32, 0x2F14) == 1) {
                F(p, Part *, 0x2340)->x23 = F(p, u8 *, 0x2EF0)[0x23];
                F(p, Part *, 0x2344)->x23 = F(p, u8 *, 0x2EF0)[0x23];
            } else if (D_0021DE98 == 0x36 || D_0021DE98 == 0x4A) {
                func_0047F5F8(F(p, Part *, 0x2340));
                func_0047F5F8(F(p, Part *, 0x2344));
            }
        } else {
            if (F(p, s32, 0x25CC) == 0x7D) {
                record(0x76A);
                F(p, Part *, 0x2340)->x74 = 2;
                F(p, Part *, 0x2344)->x74 = 2;
            } else if (F(p, s16, 0x2F8) != 0) {
                F(p, Part *, 0x2340)->x74 = 1;
                F(p, Part *, 0x2344)->x74 = 1;
            } else if (F(p, s32, 0x25D4) == 0xF) {
                F(p, Part *, 0x2340)->x74 = 4;
                F(p, Part *, 0x2344)->x74 = 4;
            } else if (F(p, Part *, 0x2340)->x74 == 4) {
                F(p, Part *, 0x2340)->x74 = 0;
                F(p, Part *, 0x2344)->x74 = 0;
            }
            if ((u32)(D_0021DE98 - 6) < 14 || (u32)(D_0021DE98 - 0x1A) < 14) {
                if (D_001F1480[0x76A].count < 2) {
                    func_L00_005CABB0(0x331F, 0x76A, 0xAFC8, 2);
                }
            }
            hit2 = 0;
            if (F(p, u8 *, 0x2EF4) != 0) {
                hit2 = F(F(p, u8 *, 0x2EF4), s16, 0x2DC) == 6;
            }
            if (hit2) {
                F(p, Part *, 0x2340)->x74 = 0;
                F(p, Part *, 0x2344)->x74 = 0;
            }
        }
        if (F(p, Part *, 0x2340) != 0 && F(p, Part *, 0x2340)->x74 != 0) {
            F(p, f32, 0xB8C) = 0.01f;
            F(p, f32, 0xC3C) = 0.01f;
        }
    }
    if (func_00516810(p) != 0) {
        return;
    }
    lim = 0.015f;
    if (lim < __builtin_fabsf(F(p, f32, 0x2B0)) || lim < __builtin_fabsf(F(p, f32, 0x2B4)) ||
        (lim = 0.017453292f, lim < __builtin_fabsf(F(p, f32, 0x2B8))) ||
        lim < __builtin_fabsf(F(p, f32, 0x2BC)) || lim < __builtin_fabsf(F(p, f32, 0x2C0)) ||
        lim < __builtin_fabsf(F(p, f32, 0x2C4))) {
        if (F(p, s16, 0x2F8) != 1) {
            k = 0.2f;
            m = 1.2f;
            F(p, f32, 0xB44) = -F(p, f32, 0x2B8);
            F(p, f32, 0xBF4) = -F(p, f32, 0x2BC);
            a = func_00454208(k, F(p, f32, 0x2B0)) * m;
            b = -func_00454208(k, F(p, f32, 0x2B4)) * m;
            a = MAX(MIN(a, 0.7853982f), -0.17453292f);
            b = MAX(MIN(b, 0.17453292f), -0.7853982f);
            F(p, f32, 0xCA0) = a;
            F(p, f32, 0xD50) = b;
            F(p, f32, 0xB40) = -func_00454370(F(p, f32, 0x2C0), -a);
            F(p, f32, 0xBF0) = -func_00454370(F(p, f32, 0x2C4), -b);
        }
    }
    if (!(F(p, u16, 0x1F8E) & 0x80)) {
        if (F(p, s32, 0x25CC) == 3) {
            func_00524CF8(p, 1, 2, 1, 0, 0.021f, 0.002f);
        }
        if (F(p, s32, 0x25D4) == 4) {
            v = F(p, u8, 0x1D0C);
            if (v != 0) {
                if (v < 10 && F(p, u8, 0x434) == 0) {
                    func_00524CF8(p, 1, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        }
        if (F(p, s32, 0x25D4) == 4) {
            v = F(p, u8, 0x1D0C);
            if (v != 0) {
                if (v < 2 && F(p, u8, 0x434) != 0) {
                    func_005153A0(p, 3, 0x10, 1);
                }
            }
        }
        if (F(p, s32, 0x1F88) <= 0 || F(p, s16, 0x1F8C) == 0 || F(p, u8, 0x434) != 0) {
            return;
        }
        src = 0;
        if (F(p, u16, 0x1F8E) & 1) {
            src = F(p, u8 *, 0x2EF0) + 0xC0;
        }
        F(p, s32, 0x1F88) = F(p, s32, 0x1F88) - 1;
        func_0046D258(F(p, u8 *, 0x2EF0), 0xF, buf);
        for (i = 0; i < F(p, s16, 0x1F8C); i++) {
            func_00493228(buf, src, F(p, f32, 0x1F80) + func_00472EB8(-F(p, f32, 0x1F84), F(p, f32, 0x1F84)));
        }
        func_0046D258(F(p, u8 *, 0x2EF0), 0x10, buf);
        for (i = 0; i < F(p, s16, 0x1F8C); i++) {
            func_00493228(buf, src, F(p, f32, 0x1F80) + func_00472EB8(-F(p, f32, 0x1F84), F(p, f32, 0x1F84)));
        }
    } else {
        F(p, s32, 0x1F88) = 0;
    }
}
