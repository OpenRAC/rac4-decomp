#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad[8];
    s32 *f8;
    char pad2[0xC];
} Ent;

typedef struct {
    char pad[0x34];
    Ent *f34;
    char pad2[0x18];
    s32 f50;
    s32 f54;
} Cfg;

typedef struct {
    s32 mode;
    s32 flags;
    char pad8[0x1304];
    char context[0x6C];
    char pad1378[0x3A];
} State;

extern State shop_menu;
extern Cfg D_0031CCC4;
extern s32 D_002219F8;
extern const char D_0021FBB8[];
extern s32 ui_id_offset(s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_visible(s32, s32);
extern void func_004A13A0(void *, f32 *, f32 *, f32 *, f32 *);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern void *func_0046D820(s32);
extern void func_004D5BB0(void *, void *, u32);
extern void func_004D5BF0(s32, s32);
extern u32 func_0047D420(u32);
extern u32 func_0047D4B0(u32);
extern void func_0046E728(void *);
extern void moby_update_pose(void *);
extern void moby_update_bounds(void *);

/* Entry selected by D_0031CCC4.f54, or 0 when the index is negative. */
static inline Ent *func_004D61E8_current(void)
{
    Cfg *cfg = &D_0031CCC4;

    if (cfg->f54 < 0)
        return 0;
    return &cfg->f34[cfg->f54];
}

/* Shows the selected entry's texts and sets both objects by entry kind (else default texts), then clears flag bit 1. */
void func_004D52D0(void)
{
    s32 *entry;
    void *first;
    void *second;
    f32 x, y, w, h;

    if (D_0031CCC4.f50 != 0) {
        entry = func_004D61E8_current()->f8;
        gui_element_set_text(ui_id_offset(&D_002219F8, 0x17), text_get(entry[3]));
        gui_element_set_text(ui_id_offset(&D_002219F8, 0x12), text_get(entry[5]));
        func_004A13A0(&D_0031CCC4, &x, &y, &w, &h);
        func_0049BFC0(0, 0, 0, x, y, w, h);
        first = func_0046D820(0);
        second = func_0046D820(1);
        if (first != 0 && second != 0) {
            entry = func_004D61E8_current()->f8;
            switch (entry[0]) {
            case 11:
                func_004D5BB0(first, second, entry[1]);
                func_004D5BF0((s32)first, func_0047D420(0));
                break;
            case 10:
                func_004D5BB0(first, second, func_0047D4B0(0));
                func_004D5BF0((s32)first, entry[1]);
                break;
            default:
                func_004D5BB0(first, second, func_0047D4B0(0));
                func_004D5BF0((s32)first, func_0047D420(0));
                break;
            }
            func_0046E728(first);
            moby_update_pose(first);
            moby_update_bounds(first);
            func_0046E728(second);
            moby_update_pose(second);
            moby_update_bounds(second);
        }
    } else {
        gui_element_set_text(ui_id_offset(&D_002219F8, 0x12), text_get(0x2F29));
        gui_element_set_text(ui_id_offset(&D_002219F8, 0x17), D_0021FBB8);
        gui_element_set_visible(ui_id_offset(&D_002219F8, 0x17), 0);
    }
    shop_menu.flags &= ~2;
}
