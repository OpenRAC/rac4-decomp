/* PAL near miss. BYTES 72/1068 (27 words differ).
 * Check: python3 tools/check_func.py --version pal func_L00_007669C0 nonmatching/pal/l00_multiplayer_menu/func_L00_007669C0.c --diff */
#include "common.h"
#include "pal/multiplayer_menu_items.h"

typedef struct {
    s32 values[10];
} RowTable;

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[4];
    void (*setLabel)(PalMenuItem *, const char *);
    u8 pad2C[0xBC];
    void (*setDetail)(PalMenuItem *, const char *);
} Methods;

extern const RowTable D_L00_004C0040;
extern const RowTable D_L00_004C0068;
extern const RowTable D_L00_004C0090;
extern const RowTable D_L00_004C00B8;
extern char D_00221760[];
extern const char *func_0045E850(s32);
extern void func_L00_00764E68(s32, s32, s32, PalMenuItem *, f32);

static inline void setRow(PalMultiplayerMenu *s, s32 *indices, s32 i, s32 title, const char **details, s32 entry, s32 id, s32 first)
{
    s32 message = s->f240 | id;
    f32 scale = first ? 1.0f : 0.8f;

    func_L00_00764E68(title, 0, message, s->fB0[indices[i]], scale);
    if (details) {
        ((Methods *)s->fB0[indices[i]]->f58)->setDetail(s->fB0[indices[i]], details[entry]);
    } else {
        ((Methods *)s->fB0[indices[i]]->f58)->setDetail(s->fB0[indices[i]], D_00221760);
    }
}

void func_L00_007669C0(PalMultiplayerMenu *s, s32 first, s32 start, s32 *titles, const char **details, s32 count)
{
    RowTable left = D_L00_004C0040;
    RowTable right = D_L00_004C0068;
    RowTable leftIds = D_L00_004C0090;
    RowTable rightIds = D_L00_004C00B8;
    s32 *indices = first ? left.values : right.values;
    s32 *ids = first ? leftIds.values : rightIds.values;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (i + start < count) {
            if (titles) {
                setRow(s, indices, i, (s32)func_0045E850(titles[i + start]), details, i + start, ids[i], first);
                s->fB0[indices[i]]->f58->f20(s->fB0[indices[i]], 4, 0);
            } else {
                ((Methods *)s->fB0[indices[i]]->f58)->setLabel(s->fB0[indices[i]], D_00221760);
                ((Methods *)s->fB0[indices[i]]->f58)->setDetail(s->fB0[indices[i]], D_00221760);
                s->fB0[indices[i]]->f58->f20(s->fB0[indices[i]], 1, 0);
            }
        } else {
            ((Methods *)s->fB0[indices[i]]->f58)->setLabel(s->fB0[indices[i]], D_00221760);
            ((Methods *)s->fB0[indices[i]]->f58)->setDetail(s->fB0[indices[i]], D_00221760);
            s->fB0[indices[i]]->f58->f20(s->fB0[indices[i]], 1, 0);
        }
    }
}
