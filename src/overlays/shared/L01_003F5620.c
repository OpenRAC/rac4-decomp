#include "common.h"

extern char D_00220EC8[], D_00355220[];
extern s32 D_0021DD9C;
extern s32 func_005D7668(s32);
extern void func_L00_005BC348(void *, s32, s32, s32, f32, f32, f32);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern void func_L00_005DE048(void *, s32, void *);
extern f32 func_L00_005E61D0(void);
extern void func_L00_0067A870(void *, void *, void *, s32, s32, f32);
extern void func_L00_0067FD70(void *, void *, s32);
extern s32 func_L00_0067FF38(s32);
extern s32 func_L00_006A91A8(void *);
extern s32 func_L00_006CE468(void *player);
typedef struct {
    u8 b[8];
} Blk8;
typedef s32 (*VFn)(void *);
// Per-object effect update: when the object's player state qualifies, it refreshes its float field and emits the sprite records.
void func_L01_003F5620(void *arg0) {
    u8 *obj;
    u8 *s1;
    u8 *s2;
    u8 *s0;
    Blk8 buf;
    u8 sp10[16];
    s32 st;
    s32 t;
    s32 v;
    f32 zero;
    f32 q;
    f32 r;

    obj = (u8 *)arg0;
    s2 = *(u8 **)(obj + 0xAC);
    if (obj == NULL) {
        return;
    }
    if (*(s16 *)(obj + 0xBC) != 0x10A5) {
        return;
    }
    st = obj[0x20];
    if (st == 0xFE) {
        return;
    }
    if (st == 0xFD) {
        return;
    }
    if (s2 == NULL) {
        return;
    }
    s1 = *(u8 **)(s2 + 0x54);
    if (s1 == NULL || s1[0x266D] == 0) {
        return;
    }
    if (((VFn)(*(s32 *)(*(s32 *)(s1 + 0x14) + 0x4C)))(s1) != D_0021DD9C) {
        return;
    }
    buf = *(Blk8 *)D_00220EC8;
    if (*(s32 *)(s2 + 0x44) == 0 || s1[0x266D] == 0 || !(0.0f < *(f32 *)(s1 + 0x2E20))) {
        goto done;
    }
    t = *(s32 *)(s1 + 0x25CC);
    if (t == 0x17) {
        goto done;
    }
    if (t == 0x18) {
        goto done;
    }
    if (t == 0x19) {
        goto done;
    }
    if (t == 0x1A) {
        goto done;
    }
    if (func_005D7668(((VFn)(*(s32 *)(*(s32 *)(s1 + 0x14) + 0x4C)))(s1)) != 0) {
        goto done;
    }
    if (*(s32 *)(s2 + 0x48) != 0) {
        u8 *pos = s2 + 0x10;
        v = func_L00_006A91A8(s1);
        func_L00_0067A870(s2, pos, NULL, 1, v, 1.0f);
    } else {
        u8 *pos = s2 + 0x10;
        v = func_L00_006A91A8(s1);
        func_L00_0067A870(s2, pos, &buf, 1, v, 1.0f);
    }
done:
    if (func_L00_006CE468(s1) == 0) {
        return;
    }
    v = *(s32 *)(s1 + 0x2EF0);
    if (v == 0) {
        return;
    }
    if (((((u8 *)v)[0x34] ^ 1) & 1) == 0) {
        return;
    }
    if (*(s16 *)(s1 + 0x2E34) != 0) {
        return;
    }
    if (obj[0x23] == 0) {
        return;
    }
    s0 = sp10;
    func_L00_005DE048(obj, 0, s0);
    *(f32 *)(s2 + 0x58) = func_L00_005BCFE8(*(f32 *)(s2 + 0x58), 0.0174532924f);
    if (func_L00_0067FF38(0) != 0) {
        func_L00_0067FD70(s0, s0, 0);
    }
    zero = 0.0f;
    q = 0.25f;
    func_L00_005BC348(s0, 0x39, 0x50505050, 1, q, zero, func_L00_005BCFE8(*(f32 *)(s2 + 0x58) * 2.5f, 0.0f));
    func_L00_005BC348(s0, 0x2A, 0x307F2040, 1, q, zero, func_L00_005BCFE8(-*(f32 *)(s2 + 0x58) * 1.5f, 0.0f));
    func_L00_005BC348(s0, 0x2C, 0x307F2040, 1, q, zero, func_L00_005BCFE8(*(f32 *)(s2 + 0x58), 0.0f));
    r = 0.180000007f;
    func_L00_005BC348(s0, 0x31, 0x30FF7F00, 1, r, zero, *(f32 *)(s2 + 0x58) * 0.5f);
    func_L00_005BC348(s0, 0x31, 0x30FF7F, 1, r, zero, *(f32 *)(s2 + 0x58) * -0.5f);
    func_L00_005BC348(s0, 0x2F, 0x607F7F7F, 1, 0.0599999987f, zero, func_L00_005E61D0());
}
