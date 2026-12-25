#include "common.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Item { u8 pad0[8]; u8 f8; u8 pad9[3]; s32 fC; u8 pad10[0x2B0]; } Item;
typedef struct State {
    u8 pad0[0x3C];
    u8 *style;
    f32 age;
    u8 pad44[0xC];
    u8 ribbon[8];
    s32 f58;
    u8 pad5C[4];
    Item *items[3];
    u8 pad6C[0x88];
    Item first[3];
} State;

extern u8 draw_camera;
extern u8 D_003B1ED0[];
extern void func_00452A98(u8 *, void *, s32, s32, s32, s32, s32);
extern void ribbon_group_set_style(u8 *, void *, void *, s32);
extern void func_L01_00434A20(f32, void *);

/* Initializes an effect moby: three empty items and a ribbon with its colors and style, then
   runs its first step. */
void func_L01_00434B38(u8 *moby) {
    State *vars = *(State **)(moby + 0xAC);
    Item *item;
    Item **item_slot;
    s32 i;
    u8 *ribbon;
    vars->age = 0.1f;
    *(s32 *)((u8 *)vars + 0xF4) = 3;
    item = (Item *)((u8 *)vars + 0x110);
    item_slot = vars->items;
    for (i = 2; i >= 0; i--) {
        *item_slot = item;
        item->f8 = 0;
        item = (Item *)((u8 *)item + 0x2C0);
        (*item_slot)->fC = 0;
        item_slot++;
    }
    ribbon = vars->ribbon;
    func_00452A98(&draw_camera, ribbon, 0xB, 0x7F7F7F7F, 0x7F7F2000, 0x7F5F3F3F, 0x7F4F1000);
    vars->f58 = 0;
    vars->style = D_003B1ED0;
    ribbon_group_set_style(&draw_camera, ribbon, D_003B1ED0, 1);
    func_L01_00434A20(vars->age, moby);
}
