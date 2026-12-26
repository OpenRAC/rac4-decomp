#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct RibbonBurstItem { u8 pad0[8]; u8 f8; u8 pad9[3]; s32 fC; u8 pad10[0x2B0]; } RibbonBurstItem;
typedef struct RibbonBurstVars {
    u8 pad0[0x3C];
    u8 *style;
    f32 age;
    u8 pad44[0xC];
    u8 ribbon[8];
    s32 f58;
    u8 pad5C[4];
    RibbonBurstItem *items[3];
    u8 pad6C[0x88];
    RibbonBurstItem first[3];
} RibbonBurstVars;

extern u8 draw_camera;
extern u8 ribbon_burst_style[];
extern void ribbon_group_init(u8 *, void *, s32, s32, s32, s32, s32);
extern void ribbon_group_set_style(u8 *, void *, void *, s32);
extern void ribbon_burst_set_points(f32, void *);

/* Initializes an effect moby: three empty items and a ribbon with its colors and style, then
   runs its first step. */
void ribbon_burst_init(u8 *moby) {
    RibbonBurstVars *vars = *(RibbonBurstVars **)(moby + 0xAC);
    RibbonBurstItem *item;
    RibbonBurstItem **item_slot;
    s32 i;
    u8 *ribbon;
    vars->age = 0.1f;
    *(s32 *)((u8 *)vars + 0xF4) = 3;
    item = (RibbonBurstItem *)((u8 *)vars + 0x110);
    item_slot = vars->items;
    for (i = 2; i >= 0; i--) {
        *item_slot = item;
        item->f8 = 0;
        item = (RibbonBurstItem *)((u8 *)item + 0x2C0);
        (*item_slot)->fC = 0;
        item_slot++;
    }
    ribbon = vars->ribbon;
    ribbon_group_init(&draw_camera, ribbon, 0xB, 0x7F7F7F7F, 0x7F7F2000, 0x7F5F3F3F, 0x7F4F1000);
    vars->f58 = 0;
    vars->style = ribbon_burst_style;
    ribbon_group_set_style(&draw_camera, ribbon, ribbon_burst_style, 1);
    ribbon_burst_set_points(vars->age, moby);
}
