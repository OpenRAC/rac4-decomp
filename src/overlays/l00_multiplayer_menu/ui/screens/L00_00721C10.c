#include "common.h"
#include "names/game.h"
#include "names/levels.h"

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

extern s32 text_get(s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *mp_screen_new(void *);
extern void mp_screen_create_widgets(void *, void *);
extern s32 func_L00_00764E60(void);
extern u8 D_004BAC90[];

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

/* Constructs the clan message screen: sets its table and widget id base, builds its menu items
   on the stack and installs them. */
void *func_L00_00721C10(Type5 *screen) {
    Rec0 r0;
    Rec r1;
    Ids ids;
    Ids t;
    Rec2 r2;
    Rec r3;
    Rec r4;
    Rec r5;
    Rec r6;
    Lists lists;
    Lists *lp;

    mp_screen_new(screen);
    screen->f23C = 3;
    screen->f240 = 0x39000000;
    screen->f24C = (u8 *)screen + 0x278;
    screen->f58 = D_004BAC90;
    init_r0(&r0, 0x13, 0x39000012, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_rec(&r1, screen->f240 | 0x20, "");
    {
        s32 q = screen->f240;
        t.w[0] = q | 0x1F;
        t.w[1] = q | 0x1E;
        t.w[2] = q | 0x1D;
        t.w[3] = q | 0x1C;
        t.w[4] = q | 0x1B;
        t.w[5] = q | 0x1A;
        t.w[6] = q | 0x19;
        ids = t;
    }
    init_r2(&r2, screen->f240 | 6, 7, &ids, 0, text_get(0x1010));
    init_rec(&r3, screen->f240 | 0x18, (void *)text_get(0xFCE));
    init_rec(&r4, screen->f240 | 0x17, "");
    init_rec(&r5, screen->f240 | 0x16, "");
    init_rec(&r6, screen->f240 | 0x15, (void *)text_get(0xCD5));
    lp = &lists;
    lists.f0 = -1;
    mp_widget_desc_set(lp, 0xFFFFFFFF, 0, 0);
    lp->f40 = -1;
    lists.f44 = 7;
    lists.f48[0] = &r0;
    lists.f48[1] = &r1;
    lists.f48[2] = &r2;
    lists.f48[3] = &r3;
    lists.f48[4] = &r4;
    lists.f48[5] = &r5;
    lists.f48[6] = &r6;
    mp_screen_create_widgets(screen, lp);
    return screen;
}
