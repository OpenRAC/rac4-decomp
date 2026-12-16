/* PAL SCES_532.85 near miss. BYTES 5/736 (2 words differ).
 * First differing words at +0xA8, +0xAC.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00728FE0 nonmatching/pal/l00_multiplayer_menu/func_L00_00728FE0.c --diff
 */
#include "common.h"
typedef struct Item Item;
typedef struct {
    u8 p[0x24];
    int (*mode)(Item *, int, int);
    u8 p28[0x58];
    int (*set)(Item *, int, char **);
    u8 p84[0x20];
    int (*select)(Item *, int);
    int (*get)(Item *);
    u8 pac[0x74];
    f32 (*scale)(Item *);
} Ops;
struct Item {
    u8 pad[0x58];
    Ops *ops;
};
typedef struct {
    u8 p[0xbc];
    Item *item;
    u8 pc0[0x180];
    s32 base;
    u8 p244[0x1c];
    u8 active;
    s32 version, count, ids[66];
    char *names[66];
} Menu;
typedef struct {
    u8 p[0x1c];
    int id;
    char name[80];
} Entry;
typedef struct {
    int pad, count;
    Entry **entries;
} Group;
typedef struct {
    u8 p[0x34];
    int id;
    u8 p38[0x398];
    u8 ready;
    int index;
    u8 busy;
    u8 p3d9[7];
    int version, pad;
    Group groups[1];
} Data;
typedef struct {
    u8 pad[0x3c];
    Data *data;
} State;
extern State *D_L00_002234A4;
extern char D_L00_003C3460[][80], D_L00_00220F58[];
extern void func_L00_0076E900(Data *);
extern s32 func_0011AB04(const char *);
extern void func_L00_005C2988(s32, s32, s32);
extern f32 func_L00_0069F928(s32);
extern void func_L00_00769F98(char *, const char *, s32, f32, f32, f32);
extern char *func_0045E850(int);
void func_L00_00728FE0(Menu *m) {
    Data *d = D_L00_002234A4->data;
    Group *g = NULL;
    int i, j, n, selected, old, index;
    Entry *e;
    if (d->ready && d->index >= 0)
        g = &d->groups[d->index];
    if (m->active && !d->busy) {
        m->version = d->version;
        func_L00_0076E900(d);
        m->active = 0;
    }
    if (!g || d->version == m->version)
        return;
    m->version = d->version;
    old = -1;
    {
        int count = 64;
        if (g->count < 65)
            count = g->count;
        m->count = count;
    }
    index = m->item->ops->get(m->item);
    if (index != -1)
        old = m->ids[index];
    m->ids[0] = d->id;
    n = 1;
    selected = 0;
    for (i = 0; i < m->count; i++) {
        e = g->entries[i];
        if (e->id == m->ids[0])
            m->names[0] = e->name;
        else {
            m->names[n] = e->name;
            m->ids[n++] = e->id;
        }
        if (old == e->id)
            selected = n;
    }
    if (m->count > 0) {
        for (j = 0; j < m->count; j++) {
            if (m->names[j]) {
                func_L00_005C2988((s32)D_L00_003C3460[j], (s32)m->names[j], func_0011AB04(m->names[j]));
                func_L00_00769F98(m->names[j], D_L00_003C3460[j], 0, m->item->ops->scale(m->item),
                                  func_L00_0069F928(m->base | 0x31), 0.95f);
            }
        }
        m->item->ops->mode(m->item, 4, 0);
        m->item->ops->set(m->item, m->count, m->names);
        m->item->ops->select(m->item, selected);
    } else {
        char *empty[] = {D_L00_00220F58, func_0045E850(0x101b)};
        m->item->ops->mode(m->item, 3, 0);
        m->item->ops->set(m->item, 2, empty);
        m->item->ops->select(m->item, selected);
    }
}
