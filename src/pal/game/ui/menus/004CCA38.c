#include "common.h"
#include "names/pal/game_data.h"

typedef struct State {
    u8 prefix[0x38];
    s32 resource;
    u8 rest[0x28];
} State;
typedef struct Resource {
    s32 type, id;
    u32 value;
    u32 rest[3];
} Resource;
typedef struct Player {
    u8 prefix[0x26E4];
    void *settings;
} Player;
typedef struct Item {
    u8 prefix[0x36];
    u16 value;
} Item;
extern u8 item_select_screens[];
extern s32 item_select_gui;
typedef struct Widgets {
    u8 prefix[0x20];
    s32 first, second, third, fourth;
} Widgets;
extern Widgets D_003D27A8;
extern void func_004999D0(Resource *);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_005063C0(s32, u32);
extern s32 func_00506590(s32, u32);
extern s32 func_00506000(s32, s32);
extern s32 func_004CD818(void);
extern Player *func_00511CC0(s32);
extern s32 func_0054A308(void *, s32);
extern Item *func_0054A290(s32, s32);

/* Updates the icons of the extra entries of the item screen: the chosen resource, the level
   icon, and the two entries the player's settings bits 17 and 18 enable. */
void func_004CCA38(s32 context)
{
    Resource descriptor;
    State *state = (State *)((u32)item_select_screens + (u32)context * 100);
    Widgets *items = &D_003D27A8;
    Player *player;
    descriptor.type = 5;
    descriptor.id = state->resource;
    func_004999D0(&descriptor);
    func_005063C0(func_004A2798(&item_select_gui, items->first), 0x80808080);
    func_00506590(func_004A2798(&item_select_gui, items->first), descriptor.value);
    func_00506000(func_004A2798(&item_select_gui, items->first), 1);
    func_005063C0(func_004A2798(&item_select_gui, items->second), 0x80808080);
    {
        s32 handle = func_004A2798(&item_select_gui, items->second);
        func_00506590(handle, func_004CD818());
    }
    func_00506000(func_004A2798(&item_select_gui, items->second), 1);
    player = func_00511CC0(context);
    if (func_0054A308(player->settings, 17)) {
        s32 handle;
        func_005063C0(func_004A2798(&item_select_gui, items->third), 0x80808080);
        handle = func_004A2798(&item_select_gui, items->third);
        func_00506590(handle, func_0054A290(17, 0)->value);
        func_00506000(func_004A2798(&item_select_gui, items->third), 1);
    } else {
        func_00506000(func_004A2798(&item_select_gui, items->third), 0);
    }
    if (func_0054A308(player->settings, 18)) {
        s32 handle;
        func_005063C0(func_004A2798(&item_select_gui, 51), 0x80808080);
        handle = func_004A2798(&item_select_gui, 51);
        func_00506590(handle, func_0054A290(18, 0)->value);
        func_00506000(func_004A2798(&item_select_gui, 51), 1);
    } else {
        func_00506000(func_004A2798(&item_select_gui, D_003D27A8.fourth), 0);
    }
}
