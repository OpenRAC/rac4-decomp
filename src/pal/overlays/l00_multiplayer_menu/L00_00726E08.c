#include "common.h"
#include "pal/dialog_71d890.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x44];
    s32 (*x44)(VObj *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(VObj *);
    s32 (*x90)(VObj *);
    s32 (*x94)(VObj *);
    u8 pad98[0xA8 - 0x98];
    s32 (*xA8)(VObj *);
    u8 padAC[0xB4 - 0xAC];
    s32 (*xB4)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0[3];
    VObj *xBC;
    u8 padC0[0x230 - 0xC0];
    s32 x230;
    u8 pad234[0x240 - 0x234];
    s32 x240;
    u8 pad244[0x264 - 0x244];
    u8 x264;
    u8 pad265[0x26C - 0x265];
    char x26C[0x10];
    s32 x27C;
    s32 x280[64];
} Menu;

typedef struct {
    u8 pad0[0x14];
    s32 x14;
    u8 pad18[0x3C - 0x18];
    u8 *x3C;
    u8 pad40[0x68 - 0x40];
    u8 *x68;
} Glob;

typedef struct {
    u8 pad0[0x100];
    void *x100;
} Ctx;

extern Glob *D_002234A4;
extern Ctx *D_00220DD4;
extern char D_00220F48[];

extern void func_L00_00726D70(u8 *);
extern s32 func_L00_00727320(Menu *);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_007273B0(Menu *);
extern s32 func_L00_0071B550(void *, s32);
extern s32 func_L00_007697C0(s32);
extern s32 func_L00_0071AC10(void *);
extern void func_L00_0071EA40(void *, s32);
extern const char *func_0045E850(s32);
extern u32 func_0011AB04(const char *);
extern s32 func_L00_0077BB60(u8 *, u8 *, s32);
extern s32 func_L00_0076CEB0(u8 *, char *);
extern s32 func_L00_0076CA60(u8 *, s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_L00_0076E450(u8 *, s32, s32, char *);
extern void func_L00_0071F8B0(void *, u32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);

/* Action 6 reads a text entry and passes it to func_L00_0077BB60 and func_L00_0076CEB0, 7 and 8 confirm and call func_L00_0076E450 with mode 1 or 2. */
s32 func_L00_00726E08(Menu *p, s32 action) {
    char text[0x50];
    u8 *server;
    u8 *profile;
    s32 id;
    s32 r;

    func_L00_00726D70((u8 *)p);
    profile = D_002234A4->x3C;
    server = D_002234A4->x68;
    if (func_L00_00727320(p)) {
        return 1;
    }
    {
        s32 a = p->xBC->x58->x90(p->xBC);
        s32 b = p->xBC->x58->x8C(p->xBC);
        s32 c = p->xBC->x58->x94(p->xBC);

        func_L00_00769968(a, b, c, p->x240 | 0xA, p->x240 | 0xB, p->x240 | 9, p->x240 | 8, p->x240 | 6);
    }
    func_L00_007273B0(p);
    if (func_L00_0071B550(p, action)) {
        return 1;
    }
    if (action == 6) {
        void *field;
        s32 saved;
        s32 result;

        func_L00_007697C0(0x9E);
        p->x26C[0] = 0;
        field = D_00220DD4->x100;
        saved = func_L00_0071AC10(field);
        {
            Ctx *context = D_00220DD4;
            result = func_L00_0071D9E8((struct Context *)context, func_0045E850(0x3113), p->x26C, 0, 0x10, 1, 0, 0, 0);
        }
        func_L00_0071EA40(field, saved);
        if (result != 2 && func_0011AB04(p->x26C) != 0) {
            func_L00_007697C0(0xA0);
            if (func_L00_0077BB60(server, (u8 *)p->x26C, 0)) {
                if (!func_L00_0076CEB0(profile, p->x26C)) {
                    Glob *g = D_002234A4;
                    s32 err = g->x14;

                    g->x14 = 0;
                    if (err == 0x18) {
                        Ctx *context = D_00220DD4;
                        char *title = D_00220F48;

                        func_L00_00719A28(context, (s32)title, (s32)func_0045E850(0x12DE), 4, 0, 0, 0, 0.6f);
                    } else {
                        Ctx *context = D_00220DD4;
                        char *title = D_00220F48;

                        func_L00_00719A28(context, (s32)title, (s32)func_0045E850(0x12DB), 4, 0, 0, 0, 0.6f);
                    }
                }
                func_L00_0076CA60(profile, 0);
            } else {
                Ctx *context = D_00220DD4;
                const char *label = func_0045E850(0x3114);

                func_L00_00719A28(context, (s32)label, (s32)func_0045E850(0x3115), 4, 0, 0, 0, 0.6f);
            }
        } else {
            func_L00_007697C0(0x9F);
        }
        return 1;
    }
    if (action == 7) {
        if (p->x230 == 3) {
            r = p->xBC->x58->xA8(p->xBC);
            if (r >= 0 && (id = p->x280[r]) >= 0) {
                const char *fmt = func_0045E850(0x149E);
                Ctx *context;

                func_0011D920(text, fmt, p->xBC->x58->xB4(p->xBC));
                context = D_00220DD4;
                if (func_L00_00719A28(context, (s32)func_0045E850(0x1031), (s32)text, 3, 0, 0, 0, 0.6f) == 1) {
                    func_L00_0076E450(profile, id, 1, D_00220F48);
                }
                func_L00_0076CA60(D_002234A4->x3C, 0);
                p->x264 = 1;
            }
            return 1;
        }
    } else if (action == 8) {
        if (p->x230 == 3) {
            r = p->xBC->x58->xA8(p->xBC);
            if (r >= 0 && (id = p->x280[r]) >= 0) {
                const char *fmt = func_0045E850(0x1039);
                Ctx *context;
                s32 result;

                func_0011D920(text, fmt, p->xBC->x58->xB4(p->xBC));
                context = D_00220DD4;
                result = func_L00_00719A28(context, (s32)func_0045E850(0x1031), (s32)text, 3, 0, 0, 0, 0.6f);
                if (result == 1) {
                    func_L00_0076E450(D_002234A4->x3C, id, 2, D_00220F48);
                    p->x264 = result;
                }
            }
            return 1;
        }
    }
    if (p->x230 != -1) {
        func_L00_0071F8B0(p, p->xB0[p->x230]->x58->x44(p->xB0[p->x230]));
    } else {
        func_L00_0071F8B0(p, 0xFFFFFFFF);
    }
    return 0;
}
