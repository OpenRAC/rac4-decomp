#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Rec24;

typedef struct {
    s32 unk0;
    s32 unk4;
} Obj;

typedef struct {
    s32 unk0;
    s32 unk4;
    Obj *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Slot;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} Info;

typedef struct {
    u8 pad0[0x34];
    Slot *unk34;
    u8 pad38[0x18];
    s32 unk50;
    s32 unk54;
} Sub;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x4C0];
    Sub unk4C8;
    u8 pad[0x534 - 0x4C8 - 0x58];
} Player;

extern const char *func_0045E850(s32);
extern s32 func_0046BBF0(s32, s32);
extern s32 func_0046B3B8(s32, s32);
extern void text_format_signed_number(char *, s32, s32);
extern void func_004999D0(void *);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_004FD040(Rec24 *dst, s32 a, s32 b, s32 force);
extern s32 func_00506000(s32, s32);
extern s32 func_005062D0(u32, const char *);
extern s32 func_005063C0(s32, u32);
extern s32 func_00506590(s32, u32);
extern s32 func_00506BB8(void);
extern Info *func_0054BF00(s32 arg0);
extern s32 func_0054C070(s32 arg0, s32 arg1);
extern s32 func_0054C0E0(s32 group);

extern s32 D_0021F9C0[2];
extern s32 challenge_menu_level;
extern s32 D_00221920;
extern char D_0030A690[];
extern char D_0030A6C0[];
extern Player D_0030A6F0[];

static inline Slot *current_slot(Sub *sub)
{
    if (sub->unk54 < 0) {
        return NULL;
    }
    return &sub->unk34[sub->unk54];
}

// If the current player's list has entries and its selected slot holds an object, sets the texts and
// visibility of UI elements 0x30, 0x28, 0x20, 0x31, 0x32 and of the two ids in D_0021F9C0 from that object;
// always sets bit 4 and clears bit 1 of the player's unk4.
void func_004BDF28(void) {
    Rec24 buf[2];
    Player *menu;
    Sub *list;
    Obj *item;
    s32 planet;
    s32 *icon_elements;
    Info *challenge;
    s32 id;
    s32 reward_a;
    s32 reward_b;
    s32 icon_count;
    s32 i;

    menu = &D_0030A6F0[func_00506BB8()];
    list = &menu->unk4C8;
    if (list->unk50 > 0) {
        item = current_slot(list)->unk8;
        if (item != NULL) {
            planet = func_0054C0E0(challenge_menu_level);
            challenge = func_0054BF00(func_0054C070(planet, item->unk4));
            func_005062D0(func_004A2798(&D_00221920, 0x30), func_0045E850(challenge->unkC));
            func_00506000(func_004A2798(&D_00221920, 0x30), 1);
            reward_a = func_0046BBF0(planet, item->unk4);
            reward_b = func_0046B3B8(planet, item->unk4);
            text_format_signed_number(D_0030A690, reward_a, 0);
            text_format_signed_number(D_0030A6C0, reward_b, 0);
            func_005062D0(func_004A2798(&D_00221920, 0x28), D_0030A690);
            func_005062D0(func_004A2798(&D_00221920, 0x20), D_0030A6C0);
            id = func_004A2798(&D_00221920, 0x31);
            func_005062D0(id, func_0045E850(0x300F));
            id = func_004A2798(&D_00221920, 0x32);
            func_005062D0(id, func_0045E850(0x3010));
            func_00506000(func_004A2798(&D_00221920, 0x28), 1);
            func_00506000(func_004A2798(&D_00221920, 0x20), 1);
            icon_count = func_004FD040(buf, planet, item->unk4, 0);
            icon_elements = D_0021F9C0;
            for (i = 0; i < 2; i++) {
                func_004999D0(&buf[i]);
                func_00506000(func_004A2798(&D_00221920, *icon_elements), i < icon_count);
                func_00506590(func_004A2798(&D_00221920, *icon_elements), buf[i].unk8);
                func_005063C0(func_004A2798(&D_00221920, *icon_elements++), buf[i].unkC);
            }
        }
    }
    menu->unk4 = (menu->unk4 | 4) & ~1;
}
