/* PAL version of func_L00_0071C830: the label of the fifth record is empty. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 w[7];
} Ids;

typedef struct {
    s32 type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 element_id;
    s32 image_index;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 color;
} Rec0;

typedef struct {
    s32 type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 element_id;
    s32 line_count;
    void *line_elements;
    s32 line_colors;
    s32 text;
    s32 f54;
    s32 f58;
} Rec2;

typedef struct {
    s32 type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 element_id;
    s32 f44;
    u8 f48;
    u8 pad49[7];
} Rec3;

typedef struct {
    s32 type;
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
    s32 type;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 widget_count;
    void *widgets[98];
} Lists;

typedef struct {
    char pad0[0x58];
    void *vtable;
    char pad5C[0x238 - 0x5C];
    u32 hint;
    s32 f23C;
    s32 widget_id_base;
    char pad244[0x24C - 0x244];
    void *widget_memory;
} MpScreen;

extern s32 text_get(s32);
extern s32 rand_int_pal(s32, s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *mp_screen_new(void *);
extern void mp_screen_create_widgets_ntsc(void *, void *);
extern s32 func_L00_00764E60(void);
extern u8 D_L00_004BA420[];

static inline void init_r0(Rec0 *p, u32 id, s32 a, s32 b, s32 c, f32 d, s32 e, f32 f, s32 g) {
    p->type = -1;
    mp_widget_desc_set(p, id, 0, 0);
    p->type = 3;
    p->element_id = a;
    p->image_index = b;
    p->f48 = c;
    p->f4C = d;
    p->f50 = e;
    p->f54 = f;
    p->color = g;
}

static inline void init_rec(Rec *p, s32 a, void *b) {
    p->type = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(p, 0xFFFFFFFF, 0, 0, a, b);
}

static inline void init_r2(Rec2 *p, s32 a, s32 b, void *c, s32 d, s32 e) {
    p->type = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->type = 0xC;
    p->element_id = a;
    p->line_count = b;
    p->line_elements = c;
    p->line_colors = d;
    p->text = e;
}

static inline void init_r3(Rec3 *p, s32 a, s32 b, u8 c) {
    p->type = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->type = 4;
    p->element_id = a;
    p->f44 = b;
    p->f48 = c;
}

/* Constructs a screen with a header, a seven-entry selector, a type 4 widget with a random value
   from 27 to 32 and five text rows. */
void *mp_news_screen_construct(MpScreen *screen) {
    Rec0 r0;
    Rec r1;
    s32 q;

    mp_screen_new(screen);
    screen->vtable = D_L00_004BA420;
    screen->hint = 0xFFFFFFFFU;
    screen->f23C = 3;
    screen->widget_id_base = 0x33000000;
    screen->widget_memory = (u8 *)screen + 0x728;
    init_r0(&r0, 0x13, 0x33000012, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_rec(&r1, screen->widget_id_base | 0x20, (void *)"");
    q = screen->widget_id_base;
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
        { s32 s2 = text_get(0x1020); init_r2(&r2, q | 6, 7, &ids, 0, s2); }
        init_r3(&r3, screen->widget_id_base | 3, rand_int_pal(0x1B, 0x20), 0);
        init_rec(&r4, screen->widget_id_base | 0x18, (void *)text_get(0xFFE));
        init_rec(&r5, screen->widget_id_base | 0x17, (void *)"");
        init_rec(&r6, screen->widget_id_base | 0x16, (void *)text_get(0x218));
        init_rec(&r7, screen->widget_id_base | 0x15, (void *)text_get(0xCD5));
        lp = &lists;
        lists.type = -1;
        mp_widget_desc_set(lp, 0xFFFFFFFF, 0, 0);
        lp->f40 = -1;
        lists.widget_count = 8;
        lists.widgets[0] = &r1;
        lists.widgets[1] = &r0;
        lists.widgets[2] = &r2;
        lists.widgets[3] = &r3;
        lists.widgets[4] = &r4;
        lists.widgets[5] = &r5;
        lists.widgets[6] = &r6;
        lists.widgets[7] = &r7;
        mp_screen_create_widgets_ntsc(screen, lp);
    }
    return screen;
}
