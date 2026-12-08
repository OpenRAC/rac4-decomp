#include "common.h"

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 pad4[6];
    s8 fA;
    s8 padB[0xE];
    s8 f19;
    s8 f1A;
    s8 f1B;
    s8 pad1C;
    s8 f1D;
    s8 f1E;
    s8 pad1F[3];
    s8 f22;
    s8 f23;
    s8 f24;
    s8 pad25;
    s8 f26;
    s8 pad27[2];
    s8 f29;
    s8 f2A;
    s8 pad2B;
    u8 f2C;
    s8 f2D;
    s8 f2E;
    s8 pad2F[4];
    s8 f33;
    s8 f34;
    s8 f35;
    s8 pad36;
    s8 f37;
    s8 pad38;
    s8 f39;
    s8 f3A;
} Settings;

typedef struct {
    s32 f0;
    char left[6][32];
    char right[6][32];
    s32 count;
} Menu;

extern u8 *D_L00_0021E070;
extern Settings D_00212738__pal;
extern Menu D_00355C00;
extern char D_00220FE0[];

char D_00222188__pal[8] = { 0 };
char D_00222190__pal[8] = { 0 };
char D_00222198__pal[8] = { 0 };
char D_002221A0__pal[8] = { 0 };
char D_002221A8__pal[8] = { 0 };
char D_002221B0__pal[8] = { 0 };
char D_002221B8__pal[8] = { 0 };
char D_002221C0__pal[8] = { 0 };
char D_002221C8__pal[8] = { 0 };

extern const char *func_0045E850(s32 id);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_0011D920(s8 *, s8 *, ...);

/* Fill the two text columns of the settings menu for the current mode. */
void func_0054CEA0(void)
{
    s32 n = 0;
    s32 on;
    const char *text;
    const char *name;
    char buf[16];

    switch (D_L00_0021E070[0x1A9]) {
    case 0:
        if (D_00212738__pal.fA == 0) {
            func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x3421));
        }
        if (D_00212738__pal.f23 == 0 && D_00212738__pal.fA == 0) {
            func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EE2));
        }
        if (D_00212738__pal.fA == 0) {
            func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EA4));
        }
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EA5));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x311D));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x3120));
        n = 0;
        if (D_00212738__pal.fA == 0) {
            func_0011D920(D_00222188__pal, D_00220FE0, D_00212738__pal.f29);
            func_0011A9EC(D_00355C00.right[n++], D_00222188__pal);
        }
        if (D_00212738__pal.f23 == 0 && D_00212738__pal.fA == 0) {
            func_0011D920(D_00222190__pal, D_00220FE0, D_00212738__pal.f1B * 10);
            func_0011A9EC(D_00355C00.right[n++], D_00222190__pal);
        }
        if (D_00212738__pal.fA == 0) {
            func_0011D920(D_00222198__pal, D_00220FE0, D_00212738__pal.f26);
            func_0011A9EC(D_00355C00.right[n++], D_00222198__pal);
        }
        func_0011D920(D_002221A0__pal, D_00220FE0, D_00212738__pal.f24);
        func_0011A9EC(D_00355C00.right[n++], D_002221A0__pal);
        text = func_0045E850(D_00212738__pal.f2A > 0 ? 0x311B : 0x311C);
        func_0011A9EC(D_00355C00.right[n++], text);
        if (D_00212738__pal.f23 != 0) {
            text = func_0045E850(0x311E);
        } else if (D_00212738__pal.fA != 0) {
            text = func_0045E850(0x311F);
        } else {
            text = func_0045E850(0x1328);
        }
        func_0011A9EC(D_00355C00.right[n++], text);
        D_00355C00.count = n;
        break;
    case 1:
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC1));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC2));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC3));
        on = 0;
        if (D_00212738__pal.f2 > 0 || D_00212738__pal.f0 > 0 || D_00212738__pal.f1 > 0 || D_00212738__pal.f3 > 0) {
            on = 1;
        }
        if (on) {
            func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x3121));
        }
        n = 0;
        if (D_00212738__pal.f1A > 0) {
            func_0011D920(D_002221A8__pal, D_00220FE0, D_00212738__pal.f1A);
            func_0011A9EC(D_00355C00.right[n++], D_002221A8__pal);
        } else {
            func_0011A9EC(D_00355C00.right[n++], func_0045E850(0x1328));
        }
        text = func_0045E850(D_00212738__pal.f37 > 0 ? 0xF3F : 0xF3E);
        func_0011A9EC(D_00355C00.right[n++], text);
        text = func_0045E850(D_00212738__pal.f39 > 0 ? 0xF3E : 0xF3F);
        func_0011A9EC(D_00355C00.right[n++], text);
        if (on) {
            text = func_0045E850(D_00212738__pal.f3A != 0 ? 0xF3E : 0xF3F);
            func_0011A9EC(D_00355C00.right[n++], text);
        }
        D_00355C00.count = n;
        break;
    case 2:
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC4));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x3512));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC6));
        n = 0;
        if (D_00212738__pal.f19 > 0 && D_00212738__pal.f1E == 0) {
            func_0011D920(D_002221B0__pal, D_00220FE0, D_00212738__pal.f19);
            func_0011A9EC(D_00355C00.right[n++], D_002221B0__pal);
        } else {
            func_0011A9EC(D_00355C00.right[n++], func_0045E850(0x1328));
        }
        func_0011A9EC(D_00355C00.right[n++], func_0045E850(D_00212738__pal.f1E != 0 ? 0xF3E : 0xF3F));
        func_0011A9EC(D_00355C00.right[n++], func_0045E850(D_00212738__pal.f22 != 0 ? 0xF3E : 0xF3F));
        D_00355C00.count = n;
        break;
    case 3:
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC9));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2ECA));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC6));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x3122));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x3123));
        n = 0;
        if (D_00212738__pal.f1D > 0) {
            func_0011D920(D_002221B8__pal, D_00220FE0, D_00212738__pal.f1D * 30);
            func_0011A9EC(D_00355C00.right[n++], D_002221B8__pal);
        } else {
            func_0011A9EC(D_00355C00.right[n++], func_0045E850(0x1328));
        }
        func_0011D920(D_002221C0__pal, D_00220FE0, D_00212738__pal.f2C);
        func_0011A9EC(D_00355C00.right[n++], D_002221C0__pal);
        text = func_0045E850(D_00212738__pal.f22 > 0 ? 0xF3E : 0xF3F);
        func_0011A9EC(D_00355C00.right[n++], text);
        text = func_0045E850(D_00212738__pal.f2D > 0 ? 0xF3E : 0xF3F);
        func_0011A9EC(D_00355C00.right[n++], text);
        if (D_00212738__pal.f2E > 0) {
            func_0011D920(buf, D_00220FE0, D_00212738__pal.f2E);
            func_0011A9EC(D_00355C00.right[n++], buf);
        } else {
            func_0011A9EC(D_00355C00.right[n++], func_0045E850(0xF3F));
        }
        D_00355C00.count = n;
        break;
    case 4:
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2EC4));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x2ECB));
        func_0011A9EC(D_00355C00.left[n++], func_0045E850(0x3519));
        n = 0;
        if (D_00212738__pal.f19 > 0) {
            func_0011D920(D_002221C8__pal, D_00220FE0, D_00212738__pal.f19);
            func_0011A9EC(D_00355C00.right[n++], D_002221C8__pal);
        } else {
            func_0011A9EC(D_00355C00.right[n++], func_0045E850(0x1328));
        }
        if (D_00212738__pal.f34 != 0) {
            if (D_00212738__pal.f35 != 0) {
                name = func_0045E850(0x3517);
            } else {
                name = func_0045E850(0x3518);
            }
        } else {
            name = func_0045E850(0x3487);
        }
        func_0011A9EC(D_00355C00.right[n++], name);
        switch (D_00212738__pal.f33) {
        case 0:
            text = func_0045E850(0xF3F);
            break;
        case 2:
            text = func_0045E850(0x3513);
            break;
        case 4:
            text = func_0045E850(0xF2C);
            break;
        case 6:
            text = func_0045E850(0x3514);
            break;
        default:
            text = func_0045E850(0xF3F);
            break;
        }
        func_0011A9EC(D_00355C00.right[n++], text);
        D_00355C00.count = n;
        break;
    default:
        D_00355C00.count = n;
        break;
    }
}
