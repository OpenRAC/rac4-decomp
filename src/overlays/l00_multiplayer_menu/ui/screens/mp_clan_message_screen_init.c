#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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
    char pad5C[0x23C - 0x5C];
    s32 f23C;
    s32 widget_id_base;
    char pad244[0x24C - 0x244];
    void *widget_memory;
} MpScreen;

extern s32 text_get(s32);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void mp_text_row_desc_set(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, void *text_b);
extern void *mp_screen_new(void *);
extern void mp_screen_create_widgets(void *, void *);
extern s32 func_L00_00764E60(void);
extern u8 mp_clan_message_screen_vtable[];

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

/* Constructs the clan message screen: sets its table and widget id base, builds its menu items
   on the stack and installs them. */
void *mp_clan_message_screen_init(MpScreen *screen) {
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
    screen->widget_id_base = 0x39000000;
    screen->widget_memory = (u8 *)screen + 0x278;
    screen->vtable = mp_clan_message_screen_vtable;
    init_r0(&r0, 0x13, 0x39000012, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_rec(&r1, screen->widget_id_base | 0x20, "");
    {
        s32 q = screen->widget_id_base;
        t.w[0] = q | 0x1F;
        t.w[1] = q | 0x1E;
        t.w[2] = q | 0x1D;
        t.w[3] = q | 0x1C;
        t.w[4] = q | 0x1B;
        t.w[5] = q | 0x1A;
        t.w[6] = q | 0x19;
        ids = t;
    }
    init_r2(&r2, screen->widget_id_base | 6, 7, &ids, 0, text_get(0x1010));
    init_rec(&r3, screen->widget_id_base | 0x18, (void *)text_get(0xFCE));
    init_rec(&r4, screen->widget_id_base | 0x17, "");
    init_rec(&r5, screen->widget_id_base | 0x16, "");
    init_rec(&r6, screen->widget_id_base | 0x15, (void *)text_get(0xCD5));
    lp = &lists;
    lists.type = -1;
    mp_widget_desc_set(lp, 0xFFFFFFFF, 0, 0);
    lp->f40 = -1;
    lists.widget_count = 7;
    lists.widgets[0] = &r0;
    lists.widgets[1] = &r1;
    lists.widgets[2] = &r2;
    lists.widgets[3] = &r3;
    lists.widgets[4] = &r4;
    lists.widgets[5] = &r5;
    lists.widgets[6] = &r6;
    mp_screen_create_widgets(screen, lp);
    return screen;
}
