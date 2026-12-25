/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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

extern void *mp_session;
extern char D_00220EF0[];
extern char D_003CB570[][64];
extern char D_003C7D70[][64];
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 libc_strlen(const char *);
extern void text_from_utf8_n_mp(char *, const char *, s32);
extern f32 func_L00_0069C148(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern s32 mp_channel_request_players(Channels *);
extern void func_L00_007295D0(char **, char **);
extern void func_L00_007295E8(s32 *, s32 *);
extern void mp_city_swap_players(Details *, Details *);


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

/* When the channel data changes, rebuilds the player list with friends moved to the front and
   the selected player kept, and updates the heading with the player count. */
void func_L00_007290E8(Menu *screen) {
    char *names[224];
    char *labels[224];
    Grp *g = NULL;
    Channels *channel = ((Ctx *)mp_session)->x60;
    Lst *friends;
    s32 current;
    s32 selected;
    s32 i, j, k, row, other;
    char *title;

    if (channel->index >= 0)
        g = &channel->grp[channel->index];
    friends = ((Ctx *)mp_session)->x38;
    if (screen->pending == 1 && !channel->busy && !screen->state) {
        mp_channel_request_players(channel);
        screen->revision = channel->revision;
        screen->pending = 0;
    }
    if (g == NULL || channel->revision == screen->revision)
        return;
    title = screen->heading->x58->xF4(screen->heading);
    libc_sprintf(title, D_00220EF0, text_get(0x1005), g->x4);
    screen->revision = channel->revision;
    screen->count = g->x4;
    if (screen->count > 224) screen->count = 224;
    {
        s32 pick = screen->list->x58->xA8(screen->list);

        current = -1;
        if (pick != -1) current = screen->ids[pick];
    }
    selected = 0;
    for (j = 0; j < screen->count && j < 64; j++) {
        Item *it = g->x8[j];
        names[j] = it->x20;
        screen->ids[j] = it->x1C;
        screen->details[j] = it->details;
        if (current == it->x1C) selected = j;
    }
    other = 0;
    for (i = 0; i < screen->count && i < 64; i++) {
        if (has_id(friends, screen->ids[i])) {
            func_L00_007295D0(&names[other], &names[i]);
            func_L00_007295E8(&screen->ids[other], &screen->ids[i]);
            mp_city_swap_players(&screen->details[other], &screen->details[i]);
            other++;
        }
    }
    for (k = 223; k >= 0; k--) labels[k] = D_003CB570[k];
    for (row = 0; row < screen->count; row++) {
        f32 scale, width;

        text_from_utf8_n_mp(D_003C7D70[row], names[row], libc_strlen(names[row]));
        scale = screen->list->x58->x120(screen->list);
        width = func_L00_0069C148(screen->mask | 0x18);
        text_copy_truncated(D_003CB570[row], D_003C7D70[row], 0, scale, width, 0.95f);
    }
    screen->list->x58->x80(screen->list, screen->count, labels);
    screen->list->x58->xA4(screen->list, selected);
    if (screen->count > 0)
        screen->list->x58->x24(screen->list, 4, 0);
    else
        screen->list->x58->x24(screen->list, 3, 0);
}
