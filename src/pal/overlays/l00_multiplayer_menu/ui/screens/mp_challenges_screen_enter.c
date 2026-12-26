#include "pal/multiplayer_menu_items.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuListMethods base;
    u8 padAC[0xE4 - 0xAC];
    void (*reset)(PalMenuItem *);
} ResetMethods;

typedef struct {
    s32 value;
    u8 active, flag;
    s32 count;
    u8 pad0C[0x140];
} Row;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x260 - 0x244];
    Row rows[3];
} Page;

typedef struct {
    u8 gap[60];
    u8 *data;
} Context;
typedef struct {
    u32 id;
    const char *text;
} Pair;
typedef struct {
    Pair p[5];
} List;
extern Context *D_L00_002234A4;
extern void mp_screen_setup_frame(s32, s32, u32);
extern void *libc_memset(void *, s32, u32);
extern const char *text_get(s32);
extern s32 gui_element_set_text_level(s32, u32);
extern s32 mp_clan_refresh(u8 *, s32);
static inline void clearCounters(s32 *count, s32 *value) {
    *count = 0;
    *value = 0;
}

/* Set the five menu labels and enable the three rows after refreshing the backing data. */
void mp_challenges_screen_enter(PalMultiplayerMenu *m) {
    Page *page = (Page *)m;
    List list, tmp;
    struct {
        const char *text;
    } a, b, c;
    u32 i;
    u8 *data;
    mp_screen_setup_frame((s32)m, 46, 0xffffffffu);
    mp_screen_set_image(m, 6, 1, 43, 42);
    mp_screen_set_image(m, 7, 2, 3, 0xffffffffu);

    libc_memset(&tmp.p[0], 0, sizeof(Pair));
    tmp.p[0].id = 51;
    tmp.p[0].text = text_get(4047);
    libc_memset(&tmp.p[1], 0, sizeof(Pair));
    tmp.p[1].id = 50;
    libc_memset(&tmp.p[2], 0, sizeof(Pair));
    tmp.p[2].id = 49;
    libc_memset(&tmp.p[3], 0, sizeof(Pair));
    tmp.p[3].id = 48;
    tmp.p[3].text = text_get(292);
    libc_memset(&tmp.p[4], 0, sizeof(Pair));
    tmp.p[4].id = 47;
    tmp.p[4].text = text_get(3285);
    list = tmp;
    for (i = 0; i < 5; i++)
        gui_element_set_text_level(m->f240 | list.p[i].id, (u32)list.p[i].text);
    mp_screen_start_widgets(m);

    a.text = text_get(4113);
    palMenuListMethods(m->fB0[1])->setItems(m->fB0[1], 1, &a);
    m->fB0[1]->f58->f20(m->fB0[1], 3, 0);
    b.text = text_get(4114);
    palMenuListMethods(m->fB0[3])->setItems(m->fB0[3], 1, &b);
    m->fB0[3]->f58->f20(m->fB0[3], 3, 0);
    c.text = text_get(4115);
    palMenuListMethods(m->fB0[5])->setItems(m->fB0[5], 1, &c);
    m->fB0[5]->f58->f20(m->fB0[5], 3, 0);
    ((ResetMethods *)m->fB0[6]->f58)->reset(m->fB0[6]);
    m->fB0[6]->f58->f20(m->fB0[6], 1, 0);
    m->fB0[7]->f58->f20(m->fB0[7], 1, 0);

    page->rows[0].active = 0;
    page->rows[0].flag = 0;
    clearCounters(&page->rows[0].count, &page->rows[0].value);
    page->rows[1].active = 0;
    page->rows[1].flag = 0;
    clearCounters(&page->rows[1].count, &page->rows[1].value);
    page->rows[2].active = 0;
    page->rows[2].flag = 0;
    clearCounters(&page->rows[2].count, &page->rows[2].value);

    data = D_L00_002234A4->data;
    mp_clan_refresh(data, 0);
    if (data[48]) {
        m->fB0[6]->f58->f20(m->fB0[6], 3, 0);
        m->fB0[7]->f58->f20(m->fB0[7], 3, 0);
    }
    page->rows[2].active = page->rows[1].active = page->rows[0].active = 1;
}
