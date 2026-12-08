#include "common.h"

typedef struct Type1 {
    char f0[2][32];
    char f40[14][32];
    s32 f200;
} Type1;

typedef struct Type2 {
    u8 _p0[0x1A6];
    u8 f1A6;
    u8 _p1A7[2];
    u8 f1A9;
} Type2;

typedef struct Type3 {
    u8 _p0[0x18];
    s8 f18;
    u8 _p19[6];
    s8 f1F;
    s8 f20;
    s8 f21;
    u8 _p22[0xD];
    s8 f2F;
    s8 f30;
} Type3;

extern Type1 D_00355A00;
extern char D_00355B20[][32];
extern Type2 *D_L00_0021E070;
extern Type3 D_00212738;
extern char D_00220FE0[];
extern char D_00220FE8[];
char D_00222178[8] = { 0 };
char D_00222180[8] = { 0 };

extern const char *func_0045E850(s32 id);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_0054D5A8(u32 index);

/* Copy a string into line i of the settings value table. */
static inline void set_value(s32 i, const char *str) {
    func_0011A9EC(D_00355B20[i], str);
}

/* Fill the two text tables with the localised strings of the current settings. */
void func_0054CB30(void) {
    const char *off;
    const char *on;
    const char *str;
    s32 n = 2;

    func_0011A9EC(D_00355A00.f0[0], func_0045E850(0x116D));
    func_0011A9EC(D_00355A00.f0[1], func_0045E850(0xF41));
    func_0011A9EC(D_00355A00.f40[0], func_0045E850(0x2EA3));
    func_0011A9EC(D_00355A00.f40[1], func_0045E850(0x1005));
    if (D_L00_0021E070->f1A9 != 0) {
        func_0011A9EC(D_00355A00.f40[n++], func_0045E850(0xF51));
    }
    func_0011A9EC(D_00355A00.f40[n++], func_0045E850(0x2EC5));
    func_0011A9EC(D_00355A00.f40[n++], func_0045E850(0x3486));
    func_0011A9EC(D_00355A00.f40[n++], func_0045E850(0x341F));
    func_0011A9EC(D_00355A00.f40[n++], func_0045E850(0x3420));
    D_00355A00.f200 = n;

    n = 0;
    off = func_0045E850(0xF3F);
    on = func_0045E850(0xF3E);
    switch (D_L00_0021E070->f1A9) {
    case 0:
        str = func_0045E850(0x2EA1);
        break;
    case 1:
        str = func_0045E850(0x23F3);
        break;
    case 2:
        str = func_0045E850(0xF31);
        break;
    case 3:
        str = func_0045E850(0x2EC7);
        break;
    case 4:
        str = func_0045E850(0x2EC8);
        break;
    default:
        str = off;
        break;
    }
    func_0011A9EC(D_00355B20[n++], str);
    func_0011D920((s8 *)D_00222178, (s8 *)D_00220FE0, D_L00_0021E070->f1A6);
    func_0011A9EC(D_00355B20[n++], D_00222178);
    if (D_L00_0021E070->f1A9 != 0) {
        if (D_00212738.f18 != 0) {
            func_0011D920((s8 *)D_00222180, (s8 *)D_00220FE8, D_00212738.f18);
            func_0011A9EC(D_00355B20[n++], D_00222180);
        } else {
            func_0011A9EC(D_00355B20[n++], func_0045E850(0x1328));
        }
    }
    if (D_00212738.f30 != 0) {
        str = func_0045E850(0x311A);
    } else {
        str = D_00212738.f2F > 0 ? on : off;
    }
    func_0011A9EC(D_00355B20[n++], str);
    set_value(n, D_00212738.f1F != 0 ? func_0045E850(0x3487)
               : func_0054D5A8(0x11) ? func_0045E850(0xF2C)
               : func_0045E850(0x3488));
    n++;
    func_0011A9EC(D_00355B20[n++], D_00212738.f21 <= 0 ? off : on);
    func_0011A9EC(D_00355B20[n], D_00212738.f20 <= 0 ? off : on);
}
