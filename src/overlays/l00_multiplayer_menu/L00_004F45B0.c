/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B87B0 (src/levels/39_multiplayer_menu/L39_004B5950.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 func_00126BC0(s32);

typedef struct {
    u8 sin_len;
    u8 sin_family;
    u16 sin_port;
    u8 sin_addr[4];
    u8 sin_zero[8];
} S_004B87B0_sa;

typedef struct {
    char *h_name;
    char **h_aliases;
    s32 h_addrtype;
    u32 h_length;
    char **h_addr_list;
} S_004B87B0_he;

extern s32 D_00498D74;
extern s32 func_00498D80;
extern void func_00126BF0(s32);
extern u16 func_L00_00566370(u16);
extern s32 func_L00_00566318(char *, void *);
extern S_004B87B0_he *func_L00_005662F0(char *);
extern s32 *func_L00_00566250(void);
extern s32 func_L00_004F5440(s32);
extern s32 *func_L00_00566230(void);
extern s32 func_L00_004F53C0(s32);
extern s32 func_L00_00566440(s32, s32);
extern s32 func_L00_00566488(s32, s32, s32);
extern s32 func_L00_005663B0(s32, void *, s32);

static __inline__ void bzero_004B87B0(void *p, u32 n) {
    u8 *c = p;
    u32 k;
    for (k = 0; k < n; k++) {
        c[k] = 0;
    }
}

static __inline__ void bcopy_004B87B0(void *src, void *dst, u32 n) {
    u8 *s = src;
    u8 *d = dst;
    u32 k;
    for (k = 0; k < n; k++) {
        d[k] = s[k];
    }
}

s32 func_L00_004F45B0(char *host, u16 port) {
    S_004B87B0_sa sa;
    S_004B87B0_he *h;
    s32 numeric;
    s32 i;
    s32 ret;
    s32 giveup;

    h = 0;
    giveup = 0;
    bzero_004B87B0(&sa, 16);
    sa.sin_family = 2;
    sa.sin_port = func_L00_00566370(port);
    numeric = func_L00_00566318(host, sa.sin_addr);
    i = 0;
    if (!numeric) {
        func_00126BC0(func_00498D80);
        h = func_L00_005662F0(host);
        func_00126BF0(func_00498D80);
        if (h == 0) {
            ret = func_L00_004F5440(*func_L00_00566250());
            goto out;
        }
        if (h->h_length > 4) {
            ret = -0x267;
            goto out;
        }
        bcopy_004B87B0(h->h_addr_list[0], sa.sin_addr, 4);
        i = 0;
    }
    for (;;) {
        D_00498D74 = -1;
        D_00498D74 = func_L00_00566488(2, 1, 0);
        if (D_00498D74 < 0) {
            goto fail;
        }
        if (func_L00_005663B0(D_00498D74, &sa, 16) == 0) {
            break;
        }
        if (func_L00_004F53C0(*func_L00_00566230()) == -0x259 || numeric != 0 || h->h_addr_list[++i] == 0) {
            giveup = 1;
            break;
        }
        func_L00_00566440(D_00498D74, 0);
        bzero_004B87B0(&sa, 16);
        sa.sin_family = 2;
        sa.sin_port = func_L00_00566370(port);
        bcopy_004B87B0(h->h_addr_list[i], sa.sin_addr, 4);
    }
    if (giveup <= 0) {
        return 0;
    }
fail:
    ret = func_L00_004F53C0(*func_L00_00566230());
out:
    if (D_00498D74 >= 0) {
        func_L00_00566440(D_00498D74, 0);
        D_00498D74 = -1;
    }
    return ret;
}
