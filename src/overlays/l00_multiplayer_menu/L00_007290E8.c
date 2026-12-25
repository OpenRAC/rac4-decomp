/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"

typedef struct { s32 words[35]; } Details;

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    char x20[32];
    Details details;
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 x4;
    Item **x8;
} Grp;

typedef struct Lst {
    u8 x0;
    u8 pad1[3];
    s32 x4;
    u8 pad8[0x28 - 8];
    Grp grp[1];
} Lst;

typedef struct Channels {
    u8 pad0[0x15D];
    u8 busy;
    u8 pad15E[0x164 - 0x15E];
    s32 revision;
    u8 pad168[8];
    s32 index;
    u8 pad174[4];
    Grp grp[1];
} Channels;

typedef struct Ctx {
    u8 pad0[0x38];
    Lst *x38;
    u8 pad3C[0x60 - 0x3C];
    Channels *x60;
} Ctx;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x24];
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x80 - 0x28];
    void (*x80)(VObj *, s32, char **);
    u8 pad84[0xA4 - 0x84];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0xF4 - 0xAC];
    char *(*xF4)(VObj *);
    u8 padF8[0x120 - 0xF8];
    f32 (*x120)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

extern void *D_002233A4;
extern char D_00220EF0[];
extern char D_003CB570[][64];
extern char D_003C7D70[][64];
extern char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_0011AB04(const char *);
extern void func_L00_005C17B0(char *, const char *, s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, const char *, s32, f32, f32, f32);
extern s32 func_L00_00777C50(Channels *);
extern void func_L00_007295D0(char **, char **);
extern void func_L00_007295E8(s32 *, s32 *);
extern void func_L00_00729600(Details *, Details *);


typedef struct {
    u8 pad00[0xC0];
    VObj *heading;
    u8 padC4[0xD0 - 0xC4];
    VObj *list;
    u8 padD4[0x240 - 0xD4];
    s32 mask;
    u8 pad244[0x1C];
    u8 pending;
    u8 pad261[3];
    s32 state;
    s32 revision;
    s32 count;
    s32 ids[64];
    Details details[64];
} Menu;

/* Returns the current group of l, or NULL when there is none. */
static inline Grp *current_group(Lst *l) {
    Grp *g = NULL;

    if (l->x0 && l->x4 >= 0) {
        g = &l->grp[l->x4];
    }
    return g;
}

/* Returns 1 when the current group of l holds the player id. */
static inline u8 has_id(Lst *l, s32 id) {
    s32 found = 0;
    Grp *g = current_group(l);
    s32 k;

    if (g != NULL) {
        for (k = 0; k < g->x4; k++) {
            if (g->x8[k]->x1C == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Refresh the player list: collect the group's names, move the friends to the front,
   keep the selected player selected and lay out the rows. */
void func_L00_007290E8(Menu *s) {
    char *names[224];
    char *labels[224];
    Grp *g = NULL;
    Channels *c = ((Ctx *)D_002233A4)->x60;
    Lst *l;
    s32 current;
    s32 selected;
    s32 i, j, k, row, other;
    char *title;

    if (c->index >= 0)
        g = &c->grp[c->index];
    l = ((Ctx *)D_002233A4)->x38;
    if (s->pending == 1 && !c->busy && !s->state) {
        func_L00_00777C50(c);
        s->revision = c->revision;
        s->pending = 0;
    }
    if (g == NULL || c->revision == s->revision)
        return;
    title = s->heading->x58->xF4(s->heading);
    func_0011D920(title, D_00220EF0, func_0045E038(0x1005), g->x4);
    s->revision = c->revision;
    s->count = g->x4;
    if (s->count > 224) s->count = 224;
    {
        s32 pick = s->list->x58->xA8(s->list);

        current = -1;
        if (pick != -1) current = s->ids[pick];
    }
    selected = 0;
    for (j = 0; j < s->count && j < 64; j++) {
        Item *it = g->x8[j];
        names[j] = it->x20;
        s->ids[j] = it->x1C;
        s->details[j] = it->details;
        if (current == it->x1C) selected = j;
    }
    other = 0;
    for (i = 0; i < s->count && i < 64; i++) {
        if (has_id(l, s->ids[i])) {
            func_L00_007295D0(&names[other], &names[i]);
            func_L00_007295E8(&s->ids[other], &s->ids[i]);
            func_L00_00729600(&s->details[other], &s->details[i]);
            other++;
        }
    }
    for (k = 223; k >= 0; k--) labels[k] = D_003CB570[k];
    for (row = 0; row < s->count; row++) {
        f32 scale, width;

        func_L00_005C17B0(D_003C7D70[row], names[row], func_0011AB04(names[row]));
        scale = s->list->x58->x120(s->list);
        width = func_L00_0069C148(s->mask | 0x18);
        func_L00_00764F88(D_003CB570[row], D_003C7D70[row], 0, scale, width, 0.95f);
    }
    s->list->x58->x80(s->list, s->count, labels);
    s->list->x58->xA4(s->list, selected);
    if (s->count > 0)
        s->list->x58->x24(s->list, 4, 0);
    else
        s->list->x58->x24(s->list, 3, 0);
}
