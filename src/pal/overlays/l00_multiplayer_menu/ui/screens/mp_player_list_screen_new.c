#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemBar {
    Item b;
    s32 msg2;
    s32 value;
    s32 x48;
    f32 x4C;
    s32 x50;
    f32 x54;
    s32 color;
} ItemBar;

typedef struct ItemPick {
    Item b;
    s32 *msgs;
    s32 *ids;
    s32 count;
    s32 x4C;
    s32 x50;
    const char *text2;
    s32 x58;
    s32 x5C;
    s32 x60;
    s32 x64;
    s32 x68;
} ItemPick;

typedef struct ItemText {
    Item b;
    s32 msg2;
    char text2[0xC8];
} ItemText;

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct Menu {
    u8 pad0[0x58];
    void *x58;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
} Menu;

extern void *mp_screen_new(void *);
extern void mp_widget_desc_set(Item *, u32, s32, char *);
extern void mp_text_row_desc_set(Item *, u32, s32, s32, s32, s32);
extern void mp_screen_create_widgets(Menu *, Desc *);
extern const char *text_get(s32 id);
extern s32 func_L00_00764E60(void);
extern u8 mp_player_list_screen_vtable_l00[];
char mp_player_list_blank_text[8] = "";

static inline void item_init(Item *it, u32 id, s32 msg, const char *text)
{
    it->type = -1;
    mp_widget_desc_set(it, id, msg, (char *)text);
}

static inline void plain_init(Item *p, u32 id, s32 msg, const char *text)
{
    item_init(p, id, msg, text);
    p->type = 0;
}

static inline void bar_init(ItemBar *p, u32 id, s32 msg2, s32 value)
{
    item_init(&p->b, id, 0, 0);
    p->b.type = 3;
    p->msg2 = msg2;
    p->value = value;
    p->x48 = 0;
    p->x50 = 0;
    p->x4C = 1.0f;
    p->x54 = 1.0f;
    p->color = 0x70B6AB9E;
}

static inline void pick_init(ItemPick *p, s32 *msgs, s32 *ids, s32 count, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    p->b.type = 7;
    p->msgs = msgs;
    p->ids = ids;
    p->count = count;
    p->text2 = text2;
    p->x4C = 0;
    p->x50 = 0;
    p->x58 = 0;
    p->x5C = 0;
    p->x60 = -1;
    p->x64 = 0;
}

static inline void entry_init(ItemText *p, u32 id, s32 msg, const char *text, s32 msg2, const char *text2)
{
    item_init(&p->b, 0xFFFFFFFF, 0, 0);
    mp_text_row_desc_set(&p->b, id, msg, (s32)text, msg2, (s32)text2);
}

static inline void text_init(ItemText *p, s32 msg2, const char *text2)
{
    entry_init(p, 0xFFFFFFFF, 0, 0, msg2, text2);
}

// Build the menu (vtable `mp_player_list_screen_vtable_l00`, message base 0x34000000): two bars, a text, a picker over 8 ids,
// plain and text items, then pass the 25 items to `mp_screen_create_widgets`.
Menu *mp_player_list_screen_new(Menu *self)
{
    ItemBar A;
    ItemText B;
    ItemBar C;
    ItemText D;

    mp_screen_new(self);
    self->x58 = mp_player_list_screen_vtable_l00;
    self->x23C = 4;
    self->x240 = 0x34000000;
    self->x24C = (u8 *)self + 0x2778;

    bar_init(&A, 0x35, self->x240 | 0x34, func_L00_00764E60());
    text_init(&B, self->x240 | 0x5F, mp_player_list_blank_text);
    bar_init(&C, 0x42, self->x240 | 0x42, 0x7571);
    text_init(&D, self->x240 | 0x5E, text_get(0xFC1));
    {
        s32 msgs[8] = {
            self->x240 | 0x5C, self->x240 | 0x5B, self->x240 | 0x5A, self->x240 | 0x59,
            self->x240 | 0x58, self->x240 | 0x57, self->x240 | 0x56, self->x240 | 0x55,
        };
        {
            s32 ids[8] = { 0x2F, 0x2E, 0x2D, 0x2C, 0x2B, 0x2A, 0x28, 0x27 };
            ItemPick E;
            Item F, G, H;
            ItemText I, J, K, M, N, O, P, Q, R, S, T, U, V, W, Y, Z;

            pick_init(&E, msgs, ids, 8, text_get(0x101A));
            plain_init(&F, 0x1B, self->x240 | 0x54, text_get(0xF8E));
            plain_init(&G, 0x17, self->x240 | 0x53, text_get(0xFC2));
            plain_init(&H, 0x13, self->x240 | 0x51, text_get(0x10ED));
            text_init(&I, self->x240 | 0x5D, text_get(0xF68));
            entry_init(&J, 0x11, self->x240 | 0x50, text_get(0xF8A), self->x240 | 0x46, 0);
            entry_init(&K, 0x10, self->x240 | 0x4F, text_get(0x10FC), self->x240 | 0x45, 0);
            entry_init(&M, 0xF, self->x240 | 0x4E, text_get(0x1322), self->x240 | 0x44, 0);
            entry_init(&N, 0xE, self->x240 | 0x4D, text_get(0x1101), self->x240 | 0x43, 0);
            entry_init(&O, 0xD, self->x240 | 0x4C, text_get(0x160B), self->x240 | 0x41, 0);
            entry_init(&P, 0xC, self->x240 | 0x4B, text_get(0x12A4), self->x240 | 0x40, 0);
            entry_init(&Q, 0xB, self->x240 | 0x4A, text_get(0x1334), self->x240 | 0x3F, 0);
            entry_init(&R, 0xA, self->x240 | 0x49, text_get(0x1335), self->x240 | 0x3E, 0);
            entry_init(&S, 9, self->x240 | 0x48, text_get(0x1336), self->x240 | 0x3D, 0);
            entry_init(&T, 8, self->x240 | 0x47, text_get(0x1337), self->x240 | 0x3C, 0);
            entry_init(&U, 0xFFFFFFFF, 0, text_get(0x133E), 0, 0);
            text_init(&V, self->x240 | 0x3B, mp_player_list_blank_text);
            text_init(&W, self->x240 | 0x3A, text_get(0x3124));
            text_init(&Y, self->x240 | 0x39, mp_player_list_blank_text);
            text_init(&Z, self->x240 | 0x38, text_get(0x124));
            {
                ItemText AA;
                Desc d;
                Desc *dp;

                text_init(&AA, self->x240 | 0x37, text_get(0xCD5));
                dp = &d;
                item_init(&dp->b, 0xFFFFFFFF, 0, 0);
                dp->x40 = -1;
                d.count = 0x19;
                d.items[0] = &A.b;
                d.items[1] = &B.b;
                d.items[2] = &C.b;
                d.items[3] = &D.b;
                d.items[4] = &E.b;
                d.items[5] = &F;
                d.items[6] = &G;
                d.items[7] = &H;
                d.items[8] = &I.b;
                d.items[9] = &J.b;
                d.items[10] = &K.b;
                d.items[11] = &M.b;
                d.items[12] = &N.b;
                d.items[13] = &O.b;
                d.items[14] = &P.b;
                d.items[15] = &Q.b;
                d.items[16] = &R.b;
                d.items[17] = &S.b;
                d.items[18] = &T.b;
                d.items[19] = &U.b;
                d.items[20] = &V.b;
                d.items[21] = &W.b;
                d.items[22] = &Y.b;
                d.items[23] = &Z.b;
                d.items[24] = &AA.b;
                mp_screen_create_widgets(self, dp);
            }
        }
    }
    return self;
}
