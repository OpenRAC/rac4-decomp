/* cflags: -G16 */
#include "common.h"

typedef struct {
    s32 w[13];
} Blk34;

typedef struct {
    u8 b[0x90];
} Blk90;

typedef struct {
    s32 f0;
    u8 a[11];
    u8 b[11];
    u8 pad1A[2];
    Blk90 c;
} PostBuf;

extern char *func_0011AFC8(char *, char *, s32);
extern void func_0015BC70(void *, s32);
extern s32 func_L00_00765BF0(u8 *, char *, char *);
extern s32 func_L00_00765DA8(u8 *, s32);
extern s32 func_L00_0077A178(void *);
extern s32 func_L00_00779E38(void *, void *, s32);
extern u8 *func_L00_007766E8(void *, s32);
extern void func_L00_0077C368(void *);
extern void func_L00_0077B620(void);
extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern s32 func_L00_0077A8F8(s32);
extern s32 func_L00_0076CE28(s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_007650B8(void);

extern u8 *D_002233A4;
typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u8 pad38[0xFE - 0x38];
    char fFE[0xF];
    char f10D[0x10];
    u8 f11D;
    u8 pad11E[0x12C - 0x11E];
    u8 f12C;
    u8 pad12D[0x144 - 0x12D];
    u8 f144;
    u8 pad145[0x160 - 0x145];
    Blk34 f160;
} Profile;
extern Profile D_00172160;
extern Blk90 D_001720D0;
extern s32 D_0022183C;
extern s32 D_00221840;
static u8 s_b[11] = { 0x00, 0x00, 0x32, 0x00, 0x01, 0x05, 0x02, 0x03, 0x04, 0x02, 0x02 };
static u8 s_a[11] = { 0x80, 0x80, 0x80, 0xC0, 0x40, 0xC0, 0x80, 0x80, 0x80, 0x40, 0xC0 };
extern PostBuf D_003DC338;
extern u8 D_003DC347[];
extern Blk90 D_003DC354;
extern char D_004C0D90[];

static inline void copy90(Blk90 *src, Blk90 *dst) { *dst = *src; }

s32 func_L00_00765628(u8 *arg0, char *arg1, char *arg2) {
    char name[0x20];
    s32 stats[0x64];
    u8 *s1;
    void *s3;
    u8 *v0;
    s32 i;
    s32 a3;

    s1 = D_002233A4;
    s3 = *(void **)(s1 + 0x64);
    func_0011AFC8(name, arg1, 0x20);
    name[0x1F] = 0;
    if (func_L00_00765BF0(arg0, name, arg2) == 0) {
        if (*(s32 *)(arg0 + 0x68) == -0x3DF) {
            func_L00_00765DA8(arg0, 0);
            *(s32 *)(s1 + 0x10) = 1;
            if (*(s32 *)(s1 + 0x14) == 0) {
                *(s32 *)(s1 + 0x14) = 1;
            }
            return 0;
        }
        if (*(s32 *)(arg0 + 0x68) != -0x3E5) {
            return 0;
        }
        if (func_L00_00765DA8(arg0, 0) != 0) {
            if (func_L00_00765BF0(arg0, name, arg2) == 0) {
                return 0;
            }
        } else {
            *(s32 *)(s1 + 0x10) = 1;
            if (*(s32 *)(s1 + 0x14) == 0) {
                *(s32 *)(s1 + 0x14) = 1;
            }
            return 0;
        }
    }
    if (func_L00_0077A178(s3) == 0) {
        return 0;
    }
    if (func_L00_00779E38(s3, (arg0[0x2C] == 0 && arg0[0x2D] == 0) ? (void *)(arg0 + 0x78) : NULL, 0) == 0) {
        return 0;
    }
    func_0011AFC8((char *)(arg0 + 4), name, 0x20);
    arg0[0x23] = 0;
    func_0011AFC8(D_00172160.fFE, name, 0x20);
    D_00172160.f11D = 0;
    func_0011AFC8(D_00172160.f10D, arg2, 0x20);
    D_00172160.f12C = 0;
    D_00172160.f144 = 0;
    v0 = func_L00_007766E8(*(void **)(s1 + 0x5C), D_00172160.f34);
    if (v0 != NULL) {
        *(Blk34 *)((u8 *)&D_00172160 + 0x160) = *(Blk34 *)(v0 + 0x48);
    }
    *(s32 *)(s1 + 0x10) = 0;
    *(s32 *)(s1 + 0x14) = 0;
    func_L00_0077C368(*(void **)(D_002233A4 + 0x68));
    D_0022183C = -1;
    D_00221840 = -1;
    func_L00_0077B620();
    if (func_L00_00772630(*(void **)(s1 + 0x50), D_00172160.f34, 0, stats) != 0) {
        for (i = 0; i < 5; i++) {
            D_00172160.f160.w[i + 1] = stats[func_L00_0077A8F8(i)];
        }
        D_00172160.f160.w[6] = stats[2];
        func_0015BC70(&D_00172160.f160, 1);
    }
    a3 = *(s32 *)(D_002233A4 + 0x40);
    D_003DC338.f0 = -1;
    {
        u8 *dst = D_003DC338.a;
        u8 *src = s_a;
        s32 n = 10;
        do {
            *dst++ = *src++;
        } while (--n != -1);
    }
    {
        u8 *dst = D_003DC347;
        u8 *src = s_b;
        s32 n = 10;
        do {
            *dst++ = *src++;
        } while (--n != -1);
    }
    copy90(&D_001720D0, &D_003DC354);
    func_L00_0076CE28(a3, (s32)D_004C0D90, -1, (s32)&D_003DC338, 0x1000, (s32)func_L00_007650B8, 0);
    return 1;
}
