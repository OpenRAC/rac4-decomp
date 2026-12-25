/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 _p0[0x54];
    u8 f54;
} Moby;

typedef struct Type1 {
    u8 _p0[0x218];
    f32 f218;
    u8 _p21C[0x228 - 0x21C];
    f32 f228;
    f32 f22C;
    s32 f230;
    u8 _p234[0x3B4 - 0x234];
    s32 f3B4;
    u8 _p3B8[0x3CA - 0x3B8];
    s16 f3CA;
    u8 _p3CC[0x934 - 0x3CC];
    f32 f934;
    f32 f938;
    u8 _p93C[0x974 - 0x93C];
    f32 f974;
    f32 f978;
    u8 _p97C[0xA94 - 0x97C];
    f32 fA94;
    f32 fA98;
    u8 _pA9C[0xAD4 - 0xA9C];
    f32 fAD4;
    f32 fAD8;
    u8 _pADC[0x1848 - 0xADC];
    s32 f1848;
    u8 _p184C[0x1864 - 0x184C];
    f32 f1864;
    f32 f1868;
    u8 _p186C[0x1870 - 0x186C];
    s32 f1870;
    f32 f1874;
    f32 f1878;
    u8 _p187C[0x2314 - 0x187C];
    s32 f2314;
    s32 f2318;
    u8 _p231C[0x25C4 - 0x231C];
    f32 f25C4;
    u8 _p25C8[0x25CC - 0x25C8];
    s32 f25CC;
    u8 _p25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 _p265B[0x2DEC - 0x265B];
    s32 f2DEC;
    u8 _p2DF0[0x2EF0 - 0x2DF0];
    Moby *f2EF0;
} Type1;

typedef struct Step {
    f32 v;
} Step;

extern Step D_0021DE74;

extern void func_00515B28(Type1 *);
extern s32 func_00472E70(s32, s32);
extern s32 func_00453CE8(s32 *);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00475FB0(f32, f32, f32);

static inline void neck_gains(Type1 *p, f32 stiffness, f32 damping)
{
    f32 x = D_0021DE74.v * stiffness * p->f25C4;
    f32 y = D_0021DE74.v * damping * p->f25C4;

    p->fAD4 = x;
    p->fAD8 = y;
}

static inline void waist_gains(Type1 *p, f32 stiffness, f32 damping)
{
    f32 x = D_0021DE74.v * stiffness * p->f25C4;
    f32 y = D_0021DE74.v * damping * p->f25C4;

    p->f974 = x;
    p->f978 = y;
}

static inline s32 item_in_hand(Type1 *p)
{
    s32 item = -1;

    if (p->f2314 == 2) {
        item = p->f2318;
    }
    return item;
}

static inline f32 radians(f32 degrees)
{
    return degrees * 0.0174532924f;
}

static inline f32 low_of(f32 a, f32 b)
{
    return a > b ? b : a;
}

static inline f32 high_of(f32 a, f32 b)
{
    return a < b ? b : a;
}

/* Turns the hero's head and waist on their springs after 17 frames: resets them while +0x265A or
 * +0x1848 is set, looks up at a wall close ahead, else glances at random targets and times. */
void func_L00_006B7EB0(Type1 *p)
{
    f32 pitch;
    f32 cap;
    f32 turn;
    f32 yaw;
    f32 up;
    f32 t;
    s32 turn_waist;
    s32 timer;

    if (p->f3B4 < 17) {
        return;
    }
    if (p->f265A != 0 || p->f1848 != 0) {
        func_00515B28(p);
        neck_gains(p, 0.03f, 0.2f);
        waist_gains(p, 0.03f, 0.2f);
        p->f1870 = func_00472E70(75, 100);
        p->f3CA = func_00472E70(75, 100);
        return;
    }
    if (p->f230 != 0 && p->f228 > 1.4f && p->f218 > 1.0f) {
        turn = radians(p->f228 * 1.5f);
        pitch = 0.191986218f;
        pitch += turn;
        pitch = low_of(pitch, 0.471238881f);
        cap = (1.0f - p->f22C) * 35.0f;
        cap *= 0.0174532924f;
        pitch = low_of(pitch, cap);
        neck_gains(p, 0.015f, 0.3f);
        p->fA94 = pitch;
        waist_gains(p, 0.008f, 0.3f);
        p->f934 = pitch * 0.699999988f;
        return;
    }
    turn_waist = 1;
    if (item_in_hand(p) == 2) {
        turn_waist = 0;
    }
    if (p->f25CC != 0) {
        return;
    }
    if (!(p->f2EF0->f54 < 3 || p->f2EF0->f54 == 0x18)) {
        return;
    }
    if (p->f2DEC != 0) {
        return;
    }
    if (p->f2EF0->f54 == 1 || p->f2EF0->f54 == 2) {
        p->f1870 = func_00472E70(33, 58);
    }
    if (func_00453CE8(&p->f1870)) {
        p->f1864 = -func_00472EB8(-0.157079637f, 0.436332315f);
        if (p->f218 < 1.5f) {
            p->f1868 = func_00472F10(0.872664630f, 1.22173047f);
        } else {
            p->f1868 = func_00472F10(0.349065840f, 0.994837642f);
        }
        t = func_00472EB8(0.0f, 1.0f);
        p->f1874 = func_00475FB0(0.015f, 0.007f, t);
        p->f1878 = func_00475FB0(0.29f, 0.3f, t);
        timer = func_00472E70(75, 167);
        t *= 67.0f;
        p->f1870 = timer + (s32)t;
    }
    if (p->f2EF0->f54 == 1 || p->f2EF0->f54 == 2) {
        yaw = low_of(p->f1868, 0.349065840f);
        up = low_of(p->f1864, 0.261799395f);
        yaw = high_of(yaw, -0.349065840f);
        up = high_of(up, 0.0f);
        p->f1868 = yaw;
        p->f1864 = up;
    }
    p->fAD4 = p->f1874;
    p->fAD8 = p->f1878;
    p->fA98 = p->f1868;
    p->fA94 = p->f1864;
    if (turn_waist) {
        waist_gains(p, 0.008f, 0.3f);
        p->f938 = p->f1868 * 0.519999981f;
        p->f934 = p->f1864 * 0.550000012f;
    }
}
