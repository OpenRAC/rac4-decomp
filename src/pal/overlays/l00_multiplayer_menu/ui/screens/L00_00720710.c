/* PAL version of func_L00_0071C830: the label of the fifth record is empty. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 w[7];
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
    void *f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
} Rec2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    u8 f48;
    u8 pad49[7];
} Rec3;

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
    char pad5C[0x238 - 0x5C];
    u32 f238;
    s32 f23C;
    s32 f240;
    char pad244[0x24C - 0x244];
    void *f24C;
} Type5;

extern s32 func_0045E850(s32);
extern s32 func_00472E70(s32, s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *mp_screen_new(void *);
extern void mp_screen_create_widgets(void *, void *);
extern s32 func_L00_00764E60(void);
extern u8 D_L00_004BA420[];

static inline void init_r0(Rec0 *p, u32 id, s32 a, s32 b, s32 c, f32 d, s32 e, f32 f, s32 g) {
    p->f0 = -1;
    mp_widget_desc_set(p, id, 0, 0);
    p->f0 = 3;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
    p->f4C = d;
    p->f50 = e;
    p->f54 = f;
    p->f58 = g;
}

static inline void init_rec(Rec *p, s32 a, void *b) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(p, 0xFFFFFFFF, 0, 0, a, b);
}

static inline void init_r2(Rec2 *p, s32 a, s32 b, void *c, s32 d, s32 e) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->f0 = 0xC;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
    p->f4C = d;
    p->f50 = e;
}

static inline void init_r3(Rec3 *p, s32 a, s32 b, u8 c) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->f0 = 4;
    p->f40 = a;
    p->f44 = b;
    p->f48 = c;
}

/* Constructs a screen with a header, a seven-entry selector, a type 4 widget with a random value
   from 27 to 32 and five text rows. */
void *func_L00_00720710(Type5 *screen) {
    Rec0 r0;
    Rec r1;
    s32 q;

    mp_screen_new(screen);
    screen->f58 = D_L00_004BA420;
    screen->f238 = 0xFFFFFFFFU;
    screen->f23C = 3;
    screen->f240 = 0x33000000;
    screen->f24C = (u8 *)screen + 0x728;
    init_r0(&r0, 0x13, 0x33000012, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_rec(&r1, screen->f240 | 0x20, (void *)"");
    q = screen->f240;
    {
        Ids ids;
        Ids tmp = { { q | 0x1F, q | 0x1E, q | 0x1D, q | 0x1C, q | 0x1B, q | 0x1A, q | 0x19 } };
        Rec2 r2;
        Rec3 r3;
        Rec r4;
        Rec r5;
        Rec r6;
        Rec r7;
        Lists lists;
        Lists *lp;

        ids = tmp;
        { s32 s2 = func_0045E850(0x1020); init_r2(&r2, q | 6, 7, &ids, 0, s2); }
        init_r3(&r3, screen->f240 | 3, func_00472E70(0x1B, 0x20), 0);
        init_rec(&r4, screen->f240 | 0x18, (void *)func_0045E850(0xFFE));
        init_rec(&r5, screen->f240 | 0x17, (void *)"");
        init_rec(&r6, screen->f240 | 0x16, (void *)func_0045E850(0x218));
        init_rec(&r7, screen->f240 | 0x15, (void *)func_0045E850(0xCD5));
        lp = &lists;
        lists.f0 = -1;
        mp_widget_desc_set(lp, 0xFFFFFFFF, 0, 0);
        lp->f40 = -1;
        lists.f44 = 8;
        lists.f48[0] = &r1;
        lists.f48[1] = &r0;
        lists.f48[2] = &r2;
        lists.f48[3] = &r3;
        lists.f48[4] = &r4;
        lists.f48[5] = &r5;
        lists.f48[6] = &r6;
        lists.f48[7] = &r7;
        mp_screen_create_widgets(screen, lp);
    }
    return screen;
}
