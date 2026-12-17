/* cflags: -O2 -G8 */
#include "common.h"
extern void *D_002233A4;

typedef struct Type1 PalMultiplayerMenu;

typedef struct PalMenuItem PalMenuItem;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(PalMenuItem *);
    u8 pad14[8];
    void (*f1C)(PalMenuItem *);
    void (*f20)(PalMenuItem *, s32, s32);
} PalMenuItemMethods;

struct PalMenuItem {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    PalMenuItemMethods *f58;
};

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x80 - 0x24];
    void (*setItems)(PalMenuItem *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(PalMenuItem *);
    u8 pad98[0xC];
    void (*setValue)(PalMenuItem *, s32);
    s32 (*getValue)(PalMenuItem *);
} PalMenuListMethods;

static inline PalMenuListMethods *palMenuListMethods(PalMenuItem *item)
{
    return (PalMenuListMethods *)item->f58;
}

struct Type1 {
    u8 pad00[0xC];
    PalMenuItem *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    PalMenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[4];
    u32 f238;
    s32 f23C;
    s32 f240;
};

typedef struct {
    s32 id;
    s32 field;
    s32 players;
    u8 pad0C[0x20];
} Slot;

typedef struct {
    s32 words[35];
} Record;

typedef struct {
    u8 pad00[0x1C];
    s32 id;
    char name[32];
    Record record;
} Entry;

typedef struct {
    s32 state, count;
    Entry **items;
} Page;

typedef struct {
    u8 pad00[0x15D];
    u8 busy;
    u8 pad15E[6];
    s32 revision;
    u8 pad168[8];
    s32 index, field;
    Page pages[1];
} Directory;

typedef struct {
    u8 pad00[0x60];
    Directory *directory;
} Session;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    u8 pending;
    u8 pad261[3];
    s32 state, revision, count;
    s32 ids[5];
    Record records[5];
} Screen;

typedef struct {
    PalMenuItemMethods base;
    void (*setState)(PalMenuItem *, s32, s32);
    u8 pad28[0xF4 - 0x28];
    char *(*text)(PalMenuItem *);
    u8 padF8[0x120 - 0xF8];
    f32 (*scale)(PalMenuItem *);
} Methods;

extern Slot D_003B1738[];
extern char D_L00_00221328[], D_L00_00221348[], D_L00_00221350[], D_L00_00221358[];
extern char D_L00_003D4030[224][64], D_L00_003D7830[224][64];

extern s32 func_L00_00777C50(Directory *);
extern s32 func_L00_0070C328(s32);
extern u32 func_0011AB04(const char *);
extern s32 func_0011D920(char *, const char *, ...);
extern const char *func_0045E038(s32);
extern void func_L00_005C17B0(char *, const char *, s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, const char *, s32, f32, f32, f32);

static inline s32 players(s32 id)
{
    s32 count = -1;
    s32 index = func_L00_0070C328(id);
    if (index != -1) count = D_003B1738[index].players;
    return count;
}

static inline u8 active(s32 id)
{
    s32 result;

    if (id == -1) {
        result = 0;
        if (D_003B1738[0].id != -1) result = 1;
    } else {
        result = 0;
        if (func_L00_0070C328(id) != -1) result = 1;
    }
    return result;
}

/* Place the host first, include second players and retain the current selection. */
void func_L00_0074EBE0(Screen *s)
{
    char *names[224];
    char duplicates[224][20];
    char *labels[224];
    Directory *dir = ((Session *)D_002233A4)->directory;
    Page *page = NULL;
    s32 current, selected, selection, host;
    s32 i, j, k, row;
    char *title;

    if (dir->index >= 0) page = &dir->pages[dir->index];
    if (s->pending == 1 && !dir->busy && !s->state) {
        func_L00_00777C50(dir);
        s->revision = dir->revision;
        s->pending = 0;
    }
    if (!page || dir->revision == s->revision) return;
    s->revision = dir->revision;
    s->count = 0;
    selected = -1;
    selection = 0;
    current = palMenuListMethods(s->base.fB0[8])->getValue(s->base.fB0[8]);
    if (current != -1) selected = s->ids[current];
    host = D_003B1738[0].id;
    names[0] = D_L00_00221328;
    s->ids[0] = host;
    if (players(host) == 2) {
        names[1] = D_L00_00221328;
        s->ids[1] = host;
    }
    s->count = 1;
    for (i = 0; i < page->count; i++) {
        Entry *entry = page->items[i];
        if (D_003B1738[0].id == entry->id) {
            names[0] = entry->name;
            s->ids[0] = entry->id;
            s->records[0] = entry->record;
            if (players(entry->id) == 2) {
                s->count++;
                if (func_0011AB04(entry->name) < 10)
                    func_0011D920(duplicates[s->count], D_L00_00221348, entry->name);
                else
                    func_0011D920(duplicates[s->count], D_L00_00221350, entry->name);
                names[1] = duplicates[s->count];
                s->ids[1] = entry->id;
                s->records[1] = entry->record;
            }
        }
    }
    for (j = 0; j < page->count; j++) {
        Entry *entry = page->items[j];
        if (active(entry->id) && entry->id != host) {
            names[s->count] = entry->name;
            s->ids[s->count] = entry->id;
            s->records[s->count] = entry->record;
            if (selected == entry->id) selection = s->count;
            if (players(entry->id) == 2) {
                s->count++;
                if (func_0011AB04(entry->name) < 10)
                    func_0011D920(duplicates[s->count], D_L00_00221348, entry->name);
                else
                    func_0011D920(duplicates[s->count], D_L00_00221350, entry->name);
                names[s->count] = duplicates[s->count];
                s->ids[s->count] = entry->id;
                s->records[s->count] = entry->record;
            }
            s->count++;
        }
    }
    if (s->count > 224) s->count = 224;
    title = ((Methods *)s->base.fB0[4]->f58)->text(s->base.fB0[4]);
    func_0011D920(title, D_L00_00221358, func_0045E038(0x1005), s->count);
    for (k = 223; k >= 0; k--) labels[k] = D_L00_003D7830[k];
    for (row = 0; row < s->count; row++) {
        f32 scale, width;

        func_L00_005C17B0(D_L00_003D4030[row], names[row], func_0011AB04(names[row]));
        scale = ((Methods *)s->base.fB0[8]->f58)->scale(s->base.fB0[8]);
        width = func_L00_0069C148(s->base.f240 | 0x38);
        func_L00_00764F88(D_L00_003D7830[row], D_L00_003D4030[row], 0, scale, width, 0.8f);
    }
    palMenuListMethods(s->base.fB0[8])->setItems(s->base.fB0[8], s->count, labels);
    palMenuListMethods(s->base.fB0[8])->setValue(s->base.fB0[8], selection);
    if (s->count > 0)
        ((Methods *)s->base.fB0[8]->f58)->setState(s->base.fB0[8], 4, 0);
    else
        ((Methods *)s->base.fB0[8]->f58)->setState(s->base.fB0[8], 3, 0);
}
