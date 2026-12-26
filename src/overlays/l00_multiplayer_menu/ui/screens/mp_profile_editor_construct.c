#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemChoice {
    Item b;
    s32 msg2;
    u8 x44;
    u8 pad45[0x10C - 0x45];
    s32 n;
    u8 x110;
    u8 x111;
    u8 x112;
} ItemChoice;

typedef struct ItemList {
    Item b;
    s32 msg2;
    s32 count;
    const char **opts;
    s32 x4C;
} ItemList;

typedef struct ItemRange {
    Item b;
    s32 msg2;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 x50;
} ItemRange;

typedef struct ItemToggle {
    Item b;
    s32 msg2;
    char on[8];
    char off[8];
} ItemToggle;

typedef struct ItemSep {
    Item b;
    s32 msg2;
    s32 x44;
    u8 x48;
} ItemSep;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xC8];
} ItemText;

typedef struct ScreenDesc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} ScreenDesc;

typedef struct ProfileEditorScreen {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 element_id_base;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} ProfileEditorScreen;

extern void *mp_screen_new(ProfileEditorScreen *);
extern void mp_widget_desc_set(Item *, u32, s32, const char *);
extern void mp_text_row_desc_set(Item *, u32, s32, const char *, s32, const char *);
extern void mp_screen_create_widgets(ProfileEditorScreen *, ScreenDesc *);
extern const char *text_get(s32 id);
extern char *libc_strncpy(char *, const char *, s32);
extern u8 mp_profile_editor_vtable[];

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, text);
}

static inline void choice_init(ItemChoice *p, u32 id, s32 msg, const char *text, s32 msg2, s32 n, s32 f0, s32 f1, s32 f2)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 0xB;
    p->x44 = 0;
    p->n = n;
    p->x110 = f0;
    p->x111 = f1;
    p->x112 = f2;
}

static inline void list_init(ItemList *p, u32 id, s32 msg, const char *text, s32 msg2, s32 count, const char **opts)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 2;
    p->count = count;
    p->opts = opts;
    p->x4C = 0;
}

static inline void range_init(ItemRange *p, u32 id, s32 msg, const char *text, s32 msg2, s32 x44, s32 x48, s32 x4C, s32 x50)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 9;
    p->x44 = x44;
    p->x48 = x48;
    p->x4C = x4C;
    p->x50 = x50;
}

static inline void toggle_init(ItemToggle *p, u32 id, s32 msg, const char *text, s32 msg2, const char *on, const char *off)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 1;
    p->msg2 = msg2;
    if (on != NULL) {
        libc_strncpy(p->on, on, 7);
    } else {
        libc_strncpy(p->on, text_get(0x102C), 7);
    }
    if (off != NULL) {
        libc_strncpy(p->off, off, 7);
    } else {
        libc_strncpy(p->off, text_get(0x102B), 7);
    }
}

static inline void toggle2_init(ItemToggle *p, u32 id, s32 msg, const char *text, s32 msg2)
{
    item_init(&p->b, id, msg, text);
    p->b.type = 1;
    p->msg2 = msg2;
    libc_strncpy(p->on, text_get(0x102C), 7);
    libc_strncpy(p->off, text_get(0x102B), 7);
}

static inline void choice2_init(ItemChoice *p, u32 id, s32 msg, const char *text, s32 msg2, s32 n, s32 f0, s32 f1, s32 f2)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->x110 = f0;
    p->b.type = 0xB;
    p->x44 = 0;
    p->n = n;
    p->x111 = f1;
    p->x112 = f2;
}

static inline void sep_init(ItemSep *p, s32 msg2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->msg2 = msg2;
    p->b.type = 4;
    p->x44 = -1;
    p->x48 = 0;
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, 0xFFFFFFFF, 0, 0, msg2, text2);
}

/* Constructs the profile editor screen: sets its vtable and element id base and builds its 17
   items (name entry, option lists, toggles, sliders and labels). */
ProfileEditorScreen *mp_profile_editor_construct(ProfileEditorScreen *screen)
{
    ItemChoice A;

    mp_screen_new(screen);
    screen->vtable = mp_profile_editor_vtable;
    screen->x23C = 0x1F;
    screen->element_id_base = 0x4E000000;
    screen->x24C = (u8 *)screen + 0x288;

    choice_init(&A, 0x12, screen->element_id_base | 0x36, text_get(0xF5C), screen->element_id_base | 0x28, 0xE, 0, 1, 0);
    {
        const char *o1[3] = { text_get(0xF2A), text_get(0xF2B), text_get(0xF29) };
        ItemList B;

        list_init(&B, 0x11, screen->element_id_base | 0x35, text_get(0x112), screen->element_id_base | 0x27, 3, o1);
    {
        const char *o2[2] = { text_get(0xF2D), text_get(0xF2C) };
        ItemList C;

        list_init(&C, 0x10, screen->element_id_base | 0x34, text_get(0x242C), screen->element_id_base | 0x26, 2, o2);
    {
        const char *o3[2] = { text_get(0xF2D), text_get(0xF2C) };
        ItemList D;
        ItemRange E;
        ItemToggle F;

        list_init(&D, 0xF, screen->element_id_base | 0x33, text_get(0x242D), screen->element_id_base | 0x25, 2, o3);
        range_init(&E, 0xE, screen->element_id_base | 0x32, text_get(0x2EB2), screen->element_id_base | 0x24, 1, 0, 0x40, 4);
        toggle_init(&F, 0xD, screen->element_id_base | 0x31, text_get(0x149), screen->element_id_base | 0x23, text_get(0xF3F), text_get(0xF3E));
    {
        ItemToggle G;
        ItemChoice H;

        toggle_init(&G, 0xC, screen->element_id_base | 0x30, text_get(0x10CD), screen->element_id_base | 0x22, NULL, NULL);
        choice2_init(&H, 0xB, screen->element_id_base | 0x2F, text_get(0xF5D), screen->element_id_base | 0x21, 0x10, 1, 1, 0);
    {
        const char *o4[3] = { text_get(0x2EDF), text_get(0x10C2), text_get(0x10CC) };
        ItemList I;
        ItemToggle J;
        ItemList K;
        ItemRange L;
        ItemSep N;
        ItemText O, P, Q, R;
        ScreenDesc d;
        ScreenDesc *dp;

        list_init(&I, 0xA, screen->element_id_base | 0x2E, text_get(0x10CB), screen->element_id_base | 0x20, 3, o4);
        toggle2_init(&J, 9, screen->element_id_base | 0x2D, text_get(0x10CE), screen->element_id_base | 0x1F);
        list_init(&K, 8, screen->element_id_base | 0x2C, text_get(0x1632), screen->element_id_base | 0x1E, 0, NULL);
        range_init(&L, 7, screen->element_id_base | 0x2B, text_get(0x2437), screen->element_id_base | 0x1D, 0x400, 0, 0x400, 0x40);
        sep_init(&N, screen->element_id_base | 0x3);
        text_init(&O, screen->element_id_base | 0x1B, text_get(0x1923));
        text_init(&P, screen->element_id_base | 0x1A, text_get(0x1256));
        text_init(&Q, screen->element_id_base | 0x19, text_get(0x124));
        text_init(&R, screen->element_id_base | 0x18, text_get(0x100));

        dp = &d;
        item_init(&dp->b, 0xFFFFFFFF, 0, 0);
        dp->x40 = -1;
        d.count = 0x11;
        d.items[0] = &A.b;
        d.items[1] = &B.b;
        d.items[2] = &C.b;
        d.items[3] = &D.b;
        d.items[4] = &E.b;
        d.items[5] = &F.b;
        d.items[6] = &G.b;
        d.items[7] = &H.b;
        d.items[8] = &I.b;
        d.items[9] = &J.b;
        d.items[10] = &K.b;
        d.items[11] = &L.b;
        d.items[12] = &N.b;
        d.items[13] = &O.b;
        d.items[14] = &P.b;
        d.items[15] = &Q.b;
        d.items[16] = &R.b;
        mp_screen_create_widgets(screen, dp);
    }
    }
    }
    }
    }
    return screen;
}
