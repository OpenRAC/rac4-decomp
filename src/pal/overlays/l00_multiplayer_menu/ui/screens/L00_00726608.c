#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Ids;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
} Rec0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    char f54[0xBC];
} Rec;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    void *f48[98];
} Lists;

typedef struct {
    char pad0[0x58];
    void *f58;
    char pad5C[0x23C - 0x5C];
    s32 f23C;
    s32 f240;
    char pad244[0x24C - 0x244];
    void *f24C;
} Type5;

extern s32 func_0045E850(s32);
extern void func_L00_0071EC58(void *, u32, s32, void *);
extern void func_L00_0071ECA0(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *func_L00_0071ED58(void *);
extern void func_L00_0071EE50(void *, void *);
extern s32 func_L00_00769E70(void);
extern u8 D_004BAFD8[];

static inline void init_header(Rec0 *p, u32 id, s32 a, s32 b, s32 c, f32 d, s32 e, f32 f, s32 g) {
    p->f0 = -1;
    func_L00_0071EC58(p, id, 0, 0);
    p->f0 = 3;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
    p->f50 = e;
    p->f4C = d;
    p->f54 = f;
    p->f58 = g;
}

static inline void init_rec(Rec *p, s32 a, void *b) {
    p->f0 = -1;
    func_L00_0071EC58(p, 0xFFFFFFFF, 0, 0);
    func_L00_0071ECA0(p, 0xFFFFFFFF, 0, 0, a, b);
}

typedef struct {
    s32 f0;
    char pad4[0x3C];
    Ids *f40;
    Ids *f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68[2];
} RecList;

static inline void init_list(RecList *p, Ids *a, Ids *b, s32 n, s32 str) {
    p->f0 = -1;
    func_L00_0071EC58(p, 0xFFFFFFFF, 0, 0);
    p->f0 = 7;
    p->f40 = a;
    p->f44 = b;
    p->f48 = n;
    p->f4C = 0;
    p->f50 = 0;
    p->f54 = str;
    p->f58 = 0;
    p->f5C = 0;
    p->f60 = -1;
    p->f64 = 0;
}

typedef struct {
    u8 pad00[0xBD];
    u8 language;
} Options;

extern Options D_00171DB8;

/* Sets up the menu screen: nine records (a header, two labels, a list of two id tables and five more labels) and the table that holds them. */
void *func_L00_00726608(Type5 *screen) {
    Rec0 header;
    Rec title;
    Rec label;
    Ids ids;
    func_L00_0071ED58(screen);
    screen->f240 = 0x3A000000;
    screen->f23C = 9;
    screen->f24C = (u8 *)screen + 0x380;
    screen->f58 = D_004BAFD8;
    init_header(&header, 0x1B, 0x3A00001A, func_L00_00769E70(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_rec(&title, screen->f240 | 0x2C, "");
    init_rec(&label, screen->f240 | 0x2B, (void *)func_0045E850(0xFC8));
    ids = (Ids){
        screen->f240 | 0x2A, screen->f240 | 0x28, screen->f240 | 0x27, screen->f240 | 0x26,
        screen->f240 | 0x25, screen->f240 | 0x24, screen->f240 | 0x23, screen->f240 | 0x22,
    };
    {
        Ids other_ids = (Ids){
            screen->f240 | 0x15, screen->f240 | 0x14, screen->f240 | 0x13, screen->f240 | 0x12,
            screen->f240 | 0x11, screen->f240 | 0x10, screen->f240 | 0xF, screen->f240 | 0xE,
        };
        RecList list;
        Rec label2;
        Rec label3;
        Rec label4;
        Rec label5;
        Rec label6;
        Lists lists;
        Lists *lp;

        init_list(&list, &ids, &other_ids, 8, func_0045E850(0x101D));
        init_rec(&label2, screen->f240 | 0x21, (void *)func_0045E850(0xFC8));
        init_rec(&label3, screen->f240 | 0x20, (void *)func_0045E850(0x3527));
        init_rec(&label4, screen->f240 | 0x1F, (void *)func_0045E850(0xFCB));
        init_rec(&label5, screen->f240 | 0x1E, (void *)func_0045E850(0x23C6));
        init_rec(&label6, screen->f240 | 0x1D, (void *)(D_00171DB8.language == 5 ? func_0045E850(0x177) : func_0045E850(0xCD5)));
        lp = &lists;
        lists.f0 = -1;
        func_L00_0071EC58(lp, 0xFFFFFFFF, 0, 0);
        lp->f40 = -1;
        lists.f44 = 9;
        lists.f48[0] = &header;
        lists.f48[1] = &title;
        lists.f48[2] = &label;
        lists.f48[3] = &list;
        lists.f48[4] = &label2;
        lists.f48[5] = &label3;
        lists.f48[6] = &label4;
        lists.f48[7] = &label5;
        lists.f48[8] = &label6;
        func_L00_0071EE50(screen, lp);
    }
    return screen;
}
