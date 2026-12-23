#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 _p0[0x24];
    void (*f24)(VObj *, s32, s32);
    void (*f28)(VObj *, s32);
    u8 _p2C[0x44 - 0x2C];
    u32 (*f44)(VObj *);
    u8 _p48[0xE8 - 0x48];
    void (*fE8)(VObj *, s32);
    u8 _pEC[0x10C - 0xEC];
    void (*f10C)(VObj *, char *);
    u8 _p110[0x11C - 0x110];
    s32 (*f11C)(VObj *, s32);
    f32 (*f120)(VObj *);
} VT;
struct VObj {
    u8 _p0[0x58];
    VT *vt;
};

typedef struct Type1 {
    u8 _p0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
} Type1;

typedef struct Obj {
    u8 _p0[0xB0];
    VObj *items[10];
    u8 _pD8[0x230 - 0xD8];
    s32 f230;
    u8 _p234[0x240 - 0x234];
    s32 f240;
    u8 _p244[0x260 - 0x244];
    s32 f260;
    s32 f264;
    s32 f268;
    s32 f26C;
    u8 f270;
    u8 _p271[0x1210 - 0x271];
    char f1210[0x33];
    u8 _p1243[0x1260 - 0x1243];
    s32 f1260;
    Type1 f1264;
    char f129C[0x100];
    s32 f139C;
    s32 f13A0;
    s32 f13A4;
    u8 f13A8;
    s32 f13AC;
} Obj;

typedef struct Type0 Type0;
typedef struct Type2 Type2;
typedef struct Ctx {
    u8 _p0[0x118];
    s32 f118;
} Ctx;
typedef struct Cfg {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 _pC[0x1C4 - 0xC];
    s32 f1C4;
} Cfg;
typedef struct E_c8 {
    s32 f0;
    s32 f4;
    char f8[0x40];
    char f48[0x40];
    char f88[0x40];
} E_c8;
typedef struct L_c8 L_c8;

extern Ctx *D_00220D14;
extern char D_00221000[];
extern char D_00221008[];
extern char D_00221010[];
extern char D_00221018[];
extern char D_003F4400[];
extern char D_003F4C00[];
extern const s32 D_004BC490[];
extern const s32 D_004BC494[];
extern const s32 D_004BC498[];
extern const s32 D_004BC49C[];
extern const s32 D_004BC4A0[];
extern const s32 D_004BC4A4[];
extern const s32 D_004BC4A8[];
extern const s32 D_004BC4B0[];
extern const s32 D_004BC4B4[];
extern Cfg D_171948[];

extern void *func_0011A518(void *, s32, s32);
extern void func_0011A5D0(u8 *, u8 *);
extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(u8 *);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_00126E20(s32);
extern s32 func_005D6FC8(void);
extern E_c8 *func_01E9A2B0(L_c8 *list, s32 idx);
extern s32 func_01E9A360(char *name0, char *name1, s32 buf);
extern s32 func_01E9A618(s32 arg0);
extern s32 func_01E9A738(void);
extern s32 func_01E9A858(Type1 *arg0, s32 arg1, s32 arg2);
extern s32 func_1E9A178(char *, s32, char *);
extern void func_L00_005BCB30(char *, s32);
extern void func_L00_005C14E0(void *a0, void *a1);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0069D028(s32, s32);
extern s32 func_L00_0071B8E8(Type0 *arg0, s32 arg1, s32 arg2);
extern void func_L00_0071BA48(Type0 *arg0, u32 arg1);
extern s32 func_L00_00733B68(Obj *arg0);
extern s32 func_L00_00733BA8(Obj *arg0);
extern void func_L00_00733BE0();
extern s32 func_L00_00733C70();
extern s32 func_L00_007646F0(s32 arg0, s32 arg1, s32 arg2, f32 fparg0);
extern void func_L00_007647B0(s32);

s32 D_00220FFC[1] = {0};
u8 D_00220FF4 = 0;

// Runs one step of the menu state machine at f260, then refreshes the widgets for the new state.
s32 func_L00_00732CF8(Obj *s, s32 msg) {
    Ctx *ctx;
    char *name;
    u8 buf[0x200];

    D_00220FFC[0]++;
    ctx = D_00220D14;
    name = D_00221000;

    switch (s->f260) {
    case 1:
        s->f260 = 2;
        break;
    case 2: {
        s32 now = func_L00_00733C70(s);

        if (D_171948->f8 != 2) {
            s->f139C = 0;
            func_0011D920((s8 *)s->f129C, (s8 *)func_L00_005C9F50(D_004BC494[0]), 1);
            s->f260 = 0xB;
            s->f264 = 2;
            s->f268 = 0;
            s->f26C = 0xD;
        } else if (D_171948->f1C4 != 0 && func_005D6FC8() != 6) {
            s32 r;

            if (s->f139C != 0 && now - s->f139C <= 1000) {
                break;
            }
            s->f139C = now;
            r = func_1E9A178(name, 6, D_003F4400);
            s->f13AC = r;
            if (r > 0) {
                s->f260 = 3;
                break;
            }
            if (r == -0xF) {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(D_004BC498[0]));
                s->f260 = 0xB;
                s->f264 = 2;
                s->f268 = 0;
                s->f26C = 0xD;
            } else if (r == 0) {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(D_004BC490[0]));
                s->f260 = 0xB;
                s->f264 = 2;
                s->f268 = 0;
                s->f26C = 0xD;
            } else {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(D_004BC49C[0]));
                s->f260 = 0xB;
                s->f264 = 2;
                s->f268 = 0;
                s->f26C = 0xD;
            }
        }
        break;
    }
    case 3:
        if (D_171948->f8 == 2) {
            s32 i;

            s->f1260 = -1;
            for (i = 1; i < 5; i++) {
                if (func_01E9A2B0((L_c8 *)D_003F4400, i)->f0 >= 0) {
                    s->f1260 = i;
                    break;
                }
            }
            if (s->f1260 > 0) {
                s->f260 = 4;
            } else {
                func_0011D920((s8 *)s->f129C, (s8 *)func_L00_005C9F50(D_004BC490[0]));
                s->f260 = 0xB;
                s->f264 = 0;
                s->f268 = 3;
                s->f26C = 0xD;
            }
        } else {
            func_0011D920((s8 *)s->f129C, (s8 *)func_L00_005C9F50(D_004BC4B0[0]));
            s->f260 = 0xB;
            s->f264 = 2;
            s->f268 = 0;
            s->f26C = 0xD;
        }
        break;
    case 4:
        if (D_171948->f8 != 2) {
            s->f260 = 2;
            break;
        }
        if (msg == 2) {
            s32 found = 0;
            s32 i;

            func_L00_007647B0(0);
            for (i = 1; i < 5; i++) {
                s32 k = s->f1260 + i;

                if (k >= 5) {
                    k -= 4;
                }
                if (func_01E9A2B0((L_c8 *)D_003F4400, k)->f0 >= 0) {
                    s->f1260 = k;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(D_004BC490[0]));
                s->f260 = 0xB;
                s->f264 = 0;
                s->f268 = 3;
                s->f26C = 0xD;
            }
        } else if (msg == 1) {
            s32 found = 0;
            s32 i;

            func_L00_007647B0(0);
            for (i = 1; i < 5; i++) {
                s32 k = s->f1260 - i;

                if (k <= 0) {
                    k += 4;
                }
                if (func_01E9A2B0((L_c8 *)D_003F4400, k)->f0 >= 0) {
                    s->f1260 = k;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(D_004BC490[0]));
                s->f260 = 0xB;
                s->f264 = 0;
                s->f268 = 3;
                s->f26C = 0xD;
            }
        } else if (D_00220FF4 != 0 || msg == 7) {
            s->f129C[0] = 0;
            s->f270 = 0;
            func_L00_007647B0(0x64);
            s->f260 = 5;
        } else if (msg == 5) {
            func_L00_007647B0(0x16);
            s->f260 = 0xD;
            ctx->f118 = 0x2A;
        } else if (msg == 8) {
            func_L00_007647B0(0x65);
            func_L00_00733BE0(s);
        }
        break;
    case 5: {
        E_c8 *e = func_01E9A2B0((L_c8 *)D_003F4400, s->f1260);

        if (e != 0) {
            func_0011AFC8(s->f1210, e->f88, 0x31);
            s->f1210[0x32] = 0;
        }
        if (func_01E9A360(name, e->f8, (s32)D_003F4C00) < 0) {
            func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(D_004BC4A0[0]));
            s->f260 = 0xB;
            s->f264 = 0;
            s->f268 = 5;
            s->f26C = 0xD;
        } else {
            func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(0x1193));
            s->f260 = 6;
        }
        break;
    }
    case 6:
        s->f260 = 7;
        break;
    case 7: {
        s32 now = func_L00_00733C70(s);
        s32 elapsed = (s->f13A0 < 0) ? 0xBB8 : now - s->f13A0;

        if (elapsed >= 0xBB8) {
            s->f13A4 = now;
            func_00126E20(0);
            if (func_01E9A618((s32)D_003F4C00) == -1) {
                func_0011D920((s8 *)s->f129C, (s8 *)func_L00_005C9F50(D_004BC4A4[0]), s->f1210);
                s->f260 = 0xB;
                s->f264 = 1;
                s->f268 = 0;
                s->f26C = 0xD;
            } else {
                func_01E9A738();
                s->f260 = 8;
            }
        }
        break;
    }
    case 8: {
        s32 elapsed;
        s32 n;
        s32 len;
        s32 i;
        s32 j;

        s->items[9]->vt->fE8(s->items[9], func_L00_005C9F50(0x2EB1));
        elapsed = func_L00_00733C70(s) - s->f13A4;
        func_01E9A858(&s->f1264, (s32)s->f129C, 0x100);
        len = func_0011AB04((u8 *)s->f129C);
        n = len;
        if (len > 0x100) {
            n = 0x100;
        }
        j = 0;
        for (i = 0; i < n; i++) {
            buf[j++] = 0;
            buf[j++] = s->f129C[i];
        }
        func_L00_005BCB30(s->f129C, 0x100);
        func_L00_005C14E0(buf, s->f129C);
        if (s->f1264.f28 == 4) {
            if (s->f1264.f2C == 0) {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(0x1285));
            } else if (s->f1264.f2C == -0x12E) {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(0x1281));
            } else {
                func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(0x1281));
            }
        }
        if (s->f1264.f30 == 3) {
            s->f260 = 0xC;
        } else if (s->f1264.f30 == 5) {
            s->f260 = 9;
            s->f264 = 0;
            s->f268 = 7;
            s->f26C = 0xD;
            s->f13A8 = 0;
        } else if (elapsed > 0xEA60) {
            func_0011A9EC(s->f129C, (char *)func_L00_005C9F50(D_004BC4A8[0]));
            s->f260 = 9;
            s->f264 = 0;
            s->f268 = 7;
            s->f26C = 0xD;
            s->f13A8 = 1;
        }
        if (msg == 5) {
            func_L00_007647B0(0x66);
            s->f260 = 9;
            s->f264 = 0xD;
        }
        break;
    }
    case 9:
        func_L00_00733B68(s);
        s->f260 = 0xA;
        break;
    case 10: {
        func_01E9A858(&s->f1264, (s32)buf, 0x100);
        if (s->f264 == 0xD) {
            s->f260 = 0xD;
        } else if (s->f1264.f30 == 5 || func_L00_00733BA8(s) > 0xEA60) {
            s->f260 = 0xB;
        }
        break;
    }
    case 11:
        if ((s->f264 != 0 || s->f268 != 0) && msg == 7) {
            if (s->f264 != 0) {
                s->f260 = s->f264;
                s->f264 = 0;
                s->f268 = 0;
                s->f26C = 0;
                s->f129C[0] = 0;
            } else if (s->f268 != 0) {
                s->f260 = s->f268;
                s->f264 = 0;
                s->f268 = 0;
                s->f26C = 0;
                s->f129C[0] = 0;
            }
        } else if (s->f26C != 0 && msg == 5) {
            func_L00_007647B0(0x67);
            s->f260 = s->f26C;
            s->f264 = 0;
            s->f268 = 0;
            s->f26C = 0;
            s->f129C[0] = 0;
        } else if (msg == 8) {
            func_L00_00733BE0(s);
        }
        break;
    case 12:
    case 13:
        break;
    }

    func_L00_0069D028(s->f240 | 0x2D, 1);
    func_L00_0069D028(s->f240 | 0x2C, 0);
    s->items[9]->vt->fE8(s->items[9], func_L00_005C9F50(0x23C1));
    s->items[9]->vt->f24(s->items[9], 1, 0);
    s->items[8]->vt->fE8(s->items[8], func_L00_005C9F50(0x23C6));
    s->items[8]->vt->f24(s->items[8], 1, 0);
    s->items[7]->vt->fE8(s->items[7], func_L00_005C9F50(0x12C1));
    s->items[7]->vt->f24(s->items[7], 1, 0);

    switch (s->f260) {
    case 1:
    case 2:
        s->items[0]->vt->fE8(s->items[0], func_L00_005C9F50(0x12C0));
        break;
    case 3:
        s->items[0]->vt->fE8(s->items[0], func_L00_005C9F50(0x1193));
        break;
    case 4: {
        s32 i;

        s->items[0]->vt->fE8(s->items[0], func_L00_005C9F50(0x1194));
        s->items[9]->vt->f24(s->items[9], 2, 0);
        s->items[8]->vt->f24(s->items[8], 2, 0);
        s->items[7]->vt->f24(s->items[7], 2, 0);
        for (i = 0; i < 4; i++) {
            s32 k = i + 1;
            E_c8 *e;

            e = func_01E9A2B0((L_c8 *)D_003F4400, k);
            if (e->f0 >= 0) {
                s32 len;
                s32 cut;
                f32 width;

                func_0011A518(buf, 0, 0x50);
                len = func_0011AB04((u8 *)e->f48);
                width = s->items[k]->vt->f120(s->items[k]);
                cut = func_L00_007646F0((s32)e->f48, s->items[k]->vt->f11C(s->items[k], s->f240), (s32)D_00221008, width);
                func_0011AFC8((char *)buf, e->f48, cut);
                if (cut < len) {
                    func_0011A5D0(buf, (u8 *)D_00221010);
                }
                s->items[k]->vt->f28(s->items[k], (s32)buf);
                s->items[k]->vt->f24(s->items[k], 4, 0);
            } else {
                s->items[k]->vt->f28(s->items[k], func_L00_005C9F50(0x2EB0));
                s->items[k]->vt->f24(s->items[k], 3, 0);
            }
        }
        break;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        s->items[0]->vt->fE8(s->items[0], (s32)s->f129C);
        if (s->f260 == 8) {
            s->items[9]->vt->fE8(s->items[9], func_L00_005C9F50(0xCD5));
            s->items[9]->vt->f24(s->items[9], 2, 0);
        }
        break;
    case 11:
        func_L00_0069D028(s->f240 | 0x2C, 1);
        s->items[0]->vt->fE8(s->items[0], func_L00_005C9F50(D_004BC4B4[0]));
        s->items[0]->vt->f10C(s->items[0], D_00221018);
        s->items[0]->vt->f10C(s->items[0], s->f129C);
        s->items[9]->vt->fE8(s->items[9], func_L00_005C9F50(0x2EB1));
        s->items[9]->vt->f24(s->items[9], 2, 0);
        s->items[8]->vt->fE8(s->items[8], func_L00_005C9F50(0x125D));
        s->items[8]->vt->f24(s->items[8], 2, 0);
        s->items[7]->vt->f24(s->items[7], 2, 0);
        s->items[1]->vt->f28(s->items[1], func_L00_005C9F50(0x2EB0));
        s->items[1]->vt->f24(s->items[1], 3, 0);
        s->items[2]->vt->f28(s->items[2], func_L00_005C9F50(0x2EB0));
        s->items[2]->vt->f24(s->items[2], 3, 0);
        s->items[3]->vt->f28(s->items[3], func_L00_005C9F50(0x2EB0));
        s->items[3]->vt->f24(s->items[3], 3, 0);
        s->items[4]->vt->f28(s->items[4], func_L00_005C9F50(0x2EB0));
        s->items[4]->vt->f24(s->items[4], 3, 0);
        break;
    case 12:
    case 13:
        break;
    }

    if (s->f260 == 0xD) {
        s->f260 = 1;
        ctx->f118 = 0x2A;
    } else if (s->f260 == 0xC) {
        func_L00_007647B0(0x17);
        ctx->f118 = 0xD;
    }
    if (s->f1260 > 0) {
        E_c8 *e;

        func_L00_0071B8E8((Type0 *)s, s->f1260, 0);
        e = func_01E9A2B0((L_c8 *)D_003F4400, s->f1260);
        if (e != 0) {
            s->items[5]->vt->fE8(s->items[5], (s32)e->f88);
        }
    } else {
        func_L00_0071B8E8((Type0 *)s, -1, 0);
    }
    if (s->f230 != -1) {
        func_L00_0071BA48((Type0 *)s, s->items[s->f230]->vt->f44(s->items[s->f230]));
    } else {
        func_L00_0071BA48((Type0 *)s, -1);
    }
    return 1;
}
