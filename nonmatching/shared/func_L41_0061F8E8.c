/* Not matching yet: BYTES 61/572 (tools/try_func.py func_L41_0061F8E8 --diff). Not part of the build. */
#include "common.h"
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} TowerDisplaySlot;
typedef struct {
    s32 slots[8];
} TowerIndices;
typedef struct {
    u8 pad0[0x20];
    TowerDisplaySlot displaySlots[3];
    u8 pad5C[0x594 - 0x5C];
    u8 group1[10];
    u8 group2[10];
    u8 group3[10];
    u8 pad5B2[2];
    s32 slotWords[10];
    u8 pad5DC[0x65C - 0x5DC];
    TowerIndices *indices;
} TowerSlots;
extern s32 D_00245C90[];
extern TowerSlots D_L41_0036D600;
extern s32 *D_0021DDA4;
extern s32 D_0021DEC4;
extern s32 D_002234B8;
extern s32 D_00398218[];
extern char (*D_0021DFE8)[16];
extern char D_00220738[];
extern void func_00454350(s32);
extern const char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_0011AB04(const char *);
extern void func_00457648(f32, f32, u64, const char *, s32, f32);


/* Draw the active display slots below the current lines and restore the previous font. */
s32 func_L41_0061F8E8(void)
{
    char buf[0x200];
    s32 old;
    s32 y;
    s32 step;
    f32 scale;
    s32 n;
    s32 k;
    s32 i;
    s32 a;
    s32 b;
    const char *str;
    f32 fy;
    s32 len;
    TowerDisplaySlot *slots;
    

    if (D_00245C90[0] != 0) {
        return 0;
    }
    y = 0x186;
    scale = 1.0f;
    step = 0xF;
    switch (*D_0021DDA4) {
    case 1:
        y = 0x168;
        break;
    case 2:
        y = 0x9C;
        step = 0xC;
        scale = 0.95f;
        break;
    case 3:
    case 4:
        return 0;
    }
    old = D_0021DEC4;
    if (*D_0021DDA4 >= 2) {
        func_00454350(0);
    }
    n = 2;
    if (*D_0021DDA4 <= n) {
        n = 3;
    }
    k = D_002234B8;
    if (k != 0) {
        y += k * step;
        n -= k;
        if (n < 0) {
            n = 0;
        }
    }
    slots = D_L41_0036D600.displaySlots;
    for (i = 0; i < n; i++) {
        if (slots[i].x10 > 0) {
            continue;
        }
        if (slots[i].xC == 0) {
            continue;
        }
        if ((b = (&D_L41_0036D600.displaySlots[0].x4)[i * 5]) >= 0 && (a = slots[i].x0) >= 0) {
            str = func_0045E038(D_00398218[slots[i].x8]);
            func_0011D920(buf, D_00220738, D_0021DFE8[a], str, D_0021DFE8[b]);
            fy = (f32)y;
            len = func_0011AB04(buf);
            func_00457648(13.0f, fy, (s32)0x90FFFFFF, buf, len, scale);
            y += step;
        }
    }
    func_00454350(old);
    return 0;
}
