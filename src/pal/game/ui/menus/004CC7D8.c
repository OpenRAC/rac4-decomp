#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14];
    s32 unk1C;
    u8 pad20[0x44];
} Unk004CC7D8Record;

extern Unk004CC7D8Record item_select_screens[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 item_select_gui;
extern u8 D_001CE3E0[];
extern s32 D_003D27A8[];

extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *, s32);
extern void func_00506590(s32, s32);
extern s32 func_0049A9D8(void *, s32);
extern void func_005071B8(s32, s32);
extern s32 func_00506000(s32, s32);
extern s32 func_004CD640(s32);
extern void func_005063C0(s32, u32);
extern s32 func_004CD748(s32);
extern void func_004CCA38(s32);

/* Shows the icon of each of the eight item slots that is available, greyed out when the online
   rules disallow it, and selects the first usable one (slot 8 if none). */
void func_004CC7D8(void) {
    s32 index;
    Unk004CC7D8Record *rec;
    s32 i;
    s32 *table;
    s32 one;

    index = func_00506BB8();
    rec = (Unk004CC7D8Record *)((u32)item_select_screens + (u32)(index * 0x64));
    if (is_online_game == 0 && D_0021EE58 == 1) {
        func_00506590(func_004A2798(&item_select_gui, 0x35), 1);
        rec->unk1C = func_0049A9D8(D_001CE3E0, -1);
        func_005071B8(func_004A2798(&item_select_gui, 0x35), rec->unk1C);
        func_00506000(func_004A2798(&item_select_gui, 0x35), 1);
    } else {
        func_00506000(func_004A2798(&item_select_gui, 0x35), 0);
    }
    i = 0;
    table = D_003D27A8;
    one = 1;
    for (; i < 8; i++) {
        if (func_004CD640(i)) {
            func_00506000(func_004A2798(&item_select_gui, *table), 1);
            if (is_online_game == 0 && D_0021EE58 == one && i < 4) {
                func_005063C0(func_004A2798(&item_select_gui, *table), 0x80404040u);
                func_00506590(func_004A2798(&item_select_gui, *table), 0x754B);
            } else {
                if (rec->unk4 < 0) {
                    rec->unk4 = i;
                }
                func_005063C0(func_004A2798(&item_select_gui, *table), 0x80808080u);
                func_00506590(func_004A2798(&item_select_gui, *table), func_004CD748(i));
            }
        } else {
            func_00506000(func_004A2798(&item_select_gui, *table), 0);
        }
        table++;
    }
    if (rec->unk4 < 0) {
        rec->unk4 = 8;
    }
    func_004CCA38(index);
}
