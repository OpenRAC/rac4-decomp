#include "common.h"

typedef struct Record {
    u8 pad0[0x1C];
    s32 id;
    u8 pad20[0x40];
    char name[16];
} Record;

typedef struct Group {
    s32 x0;
    s32 count;
    Record **items;
} Group;

typedef struct Members {
    u8 active;
    s32 index;
    u8 pad8[0x28];
    Group groups[1];
} Members;

typedef struct GameList {
    u8 pad0[0x20];
    u8 pending;
    u8 pad21[7];
    s32 revision;
} GameList;

typedef struct Lobby {
    u8 pad0[0x44];
    GameList *games;
    u8 pad48[4];
    Members *blocked;
} Lobby;

typedef struct Widget Widget;
typedef struct Methods {
    u8 pad0[0x24];
    void (*set_state)(Widget *, s32, s32);
    u8 pad28[0x58];
    void (*set_rows)(Widget *, s32, char **);
    u8 pad84[0x20];
    void (*select)(Widget *, s32);
    s32 (*selected)(Widget *);
    u8 padAC[0x70];
    s32 (*width)(Widget *, s32);
    f32 (*scale)(Widget *);
} Methods;
struct Widget {
    u8 pad0[0x58];
    Methods *methods;
};

typedef struct Screen {
    u8 pad0[0xD8];
    Widget *names;
    Widget *numbers;
    u8 padE0[0x160];
    s32 column;
    u8 pad244[0x1C];
    u8 filters[0x466];
    u8 refresh;
    u8 pad6C7;
    s32 revision;
    s32 count;
    s32 ids[0xBE];
    s32 f9C8[0xBE];
    s32 fCC0[0xBE];
    s32 fFB8[0xBE];
    s32 f12B0[0xBE];
    u8 f15A8[0xBE];
} Screen;

typedef struct Settings {
    u8 data[0x470];
} Settings;

extern Lobby *D_002233A4;
extern u8 D_003CEDB0[][16];
extern u8 D_003CF990[][8];
extern char D_003CFF80[][0x50];
extern char D_00221090[];
extern char D_00221098[];
extern char D_002210A0[];

extern Group *func_L00_00770CA8(GameList *);
extern s32 func_L00_00770BE8(GameList *);
extern s32 func_L00_0070D038(void *, Record *);
extern void func_L00_0070C368(Settings *);
extern void func_L00_0070C928(Settings *, Record *);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(Settings *, s32);
extern void func_L00_0070C3E0(Settings *, s32);
extern char *func_0011AFC8(char *, char *, s32);
extern s32 func_0011D920(u8 *, char *, ...);
extern s32 func_0011AB04(char *);
extern void func_L00_005C17B0(char *, char *, s32);
extern void *func_0011A518(void *, s32, s32);
extern s32 func_L00_007646F0(char *, f32, s32, char *);
extern char *func_0011A5D0(char *, char *);
extern char *func_0011A9EC(char *, char *);

static inline s32 setting(Settings *s, s32 key)
{
    return func_L00_0070C538(s, func_L00_0070C410(key));
}

static inline u8 is_member(Members *m, s32 id)
{
    s32 found = 0;
    Group *g = 0;
    s32 i;

    if (m->active != 0 && m->index >= 0) {
        g = &m->groups[m->index];
    }
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->items[i]->id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Take over a new list of games: keep the open ones whose owner is not blocked, with their settings and
 * names, and give both columns their rows again with the old game selected. */
void func_L00_007356C0(Screen *screen)
{
    char *rows[0xBE];
    char *numbers[0xBE];
    Lobby *lobby = D_002233A4;
    GameList *games = lobby->games;
    Group *group = func_L00_00770CA8(games);
    Members *blocked = lobby->blocked;
    s32 n;
    s32 i;
    s32 chosen;
    s32 found;
    s32 row;
    s32 total;
    s32 limit;
    s32 k;
    s32 m;
    s32 r;
    s32 t;
    s32 z;

    if (screen->refresh != 0 && games->pending == 0) {
        func_L00_00770BE8(games);
        screen->revision = games->revision;
        screen->refresh = 0;
    }
    if (group == 0 || games->revision == screen->revision) {
        return;
    }
    n = 0;
    screen->revision = games->revision;
    limit = 0xBE;
    total = group->count;
    screen->count = total;
    if (limit < total) {
        screen->count = limit;
    }
    for (k = 0; k < 0xBE; k++) {
        rows[k] = D_003CEDB0[k];
        numbers[k] = D_003CF990[k];
    }
    chosen = -1;
    row = screen->names->methods->selected(screen->names);
    if (row != chosen) {
        chosen = screen->ids[row];
    }
    found = 0;
    for (i = 0; i < screen->count; i++) {
        Record *record = group->items[i];

        if (func_L00_0070D038(screen->filters, record)) {
            Settings settings;
            s32 closed;
            s32 owner;

            func_L00_0070C368(&settings);
            func_L00_0070C928(&settings, record);
            closed = setting(&settings, 0x3A) != 0;
            owner = setting(&settings, 0x45);
            if (closed || is_member(blocked, owner)) {
                func_L00_0070C3E0(&settings, 2);
            } else {
                s32 len;
                u8 *number;
                u8 *name;

                screen->ids[n] = record->id;
                screen->f9C8[n] = setting(&settings, 7);
                screen->fCC0[n] = setting(&settings, 3);
                screen->fFB8[n] = setting(&settings, 5);
                screen->f12B0[n] = setting(&settings, 4);
                screen->f15A8[n] = setting(&settings, 0x44) != 0;
                func_0011AFC8(D_003CEDB0[n], record->name, 16);
                D_003CEDB0[n][15] = 0;
                name = D_003CEDB0[n];
                number = D_003CF990[n];
                func_0011D920(number, D_00221090, setting(&settings, 0), setting(&settings, 2));
                len = func_0011AB04((char *)name) - 1;
                while (len > 0 && name[len] == ' ') {
                    len--;
                }
                name[len + 1] = 0;
                if (chosen == record->id) {
                    found = n;
                }
                n++;
                func_L00_0070C3E0(&settings, 2);
            }
        }
    }
    screen->count = n;
    for (m = n; m < 0xBE; m++) {
        screen->ids[m] = -1;
        screen->f9C8[m] = -1;
        screen->fCC0[m] = -1;
        screen->fFB8[m] = -1;
        screen->f12B0[m] = -1;
    }
    for (r = 0; r < screen->count; r++) {
        func_L00_005C17B0(D_003CFF80[r], rows[r], func_0011AB04(rows[r]));
        rows[r] = D_003CFF80[r];
    }
    for (t = 0; t < screen->count; t++) {
        char text[0x50];
        s32 len;
        s32 width;
        s32 fit;

        func_0011A518(text, 0, 0x50);
        len = func_0011AB04(rows[t]);
        width = screen->names->methods->width(screen->names, screen->column);
        fit = func_L00_007646F0(rows[t], screen->names->methods->scale(screen->names), width * 0.8f, D_00221098);
        func_0011AFC8(text, rows[t], fit);
        if (fit < len) {
            func_0011A5D0(text, D_002210A0);
        }
        func_0011A9EC(rows[t], text);
    }
    for (z = 0; z < screen->count; z++) {
        /* The disc has this empty loop. */
    }
    screen->names->methods->set_rows(screen->names, screen->count, rows);
    screen->names->methods->select(screen->names, found);
    screen->numbers->methods->set_rows(screen->numbers, screen->count, numbers);
    screen->numbers->methods->select(screen->numbers, found);
    if (screen->count > 0) {
        screen->names->methods->set_state(screen->names, 4, 0);
        screen->numbers->methods->set_state(screen->numbers, 2, 0);
    } else {
        screen->names->methods->set_state(screen->names, 3, 0);
        screen->numbers->methods->set_state(screen->numbers, 3, 0);
    }
}
