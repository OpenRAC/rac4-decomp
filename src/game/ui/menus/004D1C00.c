#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type3 {
    char _p0[0x8];
    s32 f8;
    s32 fC;
} Type3;

typedef struct Type2 {
    char _p0[0x8];
    Type3 *f8;
    char _pC[0xC];
} Type2;

typedef struct Type1 {
    char _p0[0x34];
    Type2 *f34;
    char _p38[0x1C];
    s32 f54;
} Type1;

typedef struct Type4 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x4];
    s32 f10;
    char _p14[0xDC];
    Type1 fF0;
    char _p148[0x14];
} Type4;

typedef struct Type5 {
    s32 f0;
    s32 f4;
} Type5;

extern s32 text_get(s32);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_00499CE0(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);
extern s32 func_00506120(u32 id, u32 value);

extern Type5 D_001CDED8[];
extern s32 picture_list_gui;
extern Type4 picture_list_screens[];

static inline Type2 *func_004D1C00_get(Type1 *s)
{
    if (s->f54 < 0) {
        return 0;
    }
    return &s->f34[s->f54];
}

/* Shows the text and picture of the selected entry and clears dirty bit 2. */
void func_004D1C00(void)
{
    Type4 *e = &picture_list_screens[gui_context_current()];
    Type3 *t = func_004D1C00_get(&e->fF0)->f8;
    s32 label = ui_id_offset(&picture_list_gui, 0x10);
    Type5 *d;

    gui_element_set_text(label, (const char *)text_get(t->f8));
    d = &D_001CDED8[t->fC];
    if (e->f10 != 0) {
        func_00499CE0(e->f10);
        e->f10 = 0;
    }
    e->f10 = func_00499CA0(d, -1);
    func_00506120(ui_id_offset(&picture_list_gui, 0xB), e->f10);
    e->f8 &= ~2;
}
