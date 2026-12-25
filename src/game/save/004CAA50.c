#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_00499CE0(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004CAF30(s32 arg0);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 func_00506120(u32 id, u32 value);
extern void *func_0054A980(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);

typedef struct { u8 b[8]; } Q8;
typedef struct {
    s32 level, name, f8, play_time;
    Q8 date;
    s32 f18, f1C;
} SaveSlotInfo;
typedef struct {
    u8 pad[0x34];
    SaveSlotInfo r[4];
} T171948;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Rec2;
typedef struct {
    s8 s[4][0x40];
    s32 h;
} Slot;
typedef struct { u8 b[8]; } Desc;

extern T171948 memcard_state;
extern s8 D_0021FA48[];
extern s8 D_0021FA50[];
extern s8 D_0021FA60[];
extern s8 D_0021FA70[];
extern Rec2 D_003D2618[];
extern Desc D_1CDF50[];
extern Desc D_1CDFD0[];
extern s32 D_2218F8;
extern Slot D_30E5C8[];

/* Fills the widgets of one save slot with its name, play time, date, level name and level
   picture; an empty slot shows the empty text and picture instead. */
void func_004CAA50(s32 slot) {
    if (func_004CAF30(slot) != 0) {
        s32 t, sec, tl, hours, m;
        Q8 q;
        Q8 *pq;
        void *e;
        libc_sprintf(D_30E5C8[slot].s[0], D_0021FA48, memcard_state.r[slot].name, text_get(0x2F1F));
        t = memcard_state.r[slot].play_time / 60;
        sec = t % 60;
        tl = t / 60;
        hours = tl / 60;
        m = tl % 60;
        if (hours >= 0x3E8) {
            hours = 0x3E7;
            m = 0x3B;
            sec = 0x3B;
        }
        libc_sprintf(D_30E5C8[slot].s[1], D_0021FA50, hours, m, sec);
        pq = &memcard_state.r[slot].date;
        q = *pq;
        libc_sprintf(D_30E5C8[slot].s[2], D_0021FA60, q.b[6], q.b[5], q.b[7]);
        e = func_0054A980(func_0054AAD8(memcard_state.r[slot].level));
        libc_sprintf(D_30E5C8[slot].s[3], D_0021FA70, text_get(*(s32 *)((u8 *)e + 4)));
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f0), 1);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f4), 1);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f8), 1);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].fC), 1);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f1C), 0);
        if (memcard_state.r[slot].f8 > 0) {
            gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f18), 1);
        } else {
            gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f18), 0);
        }
        if (D_30E5C8[slot].h != 0) {
            func_00499CE0(D_30E5C8[slot].h);
            D_30E5C8[slot].h = 0;
        }
        D_30E5C8[slot].h = func_00499CA0(&D_1CDF50[memcard_state.r[slot].level % 20], -1);
        func_00506120(ui_id_offset(&D_2218F8, D_003D2618[slot].f10), D_30E5C8[slot].h);
    } else {
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f0), 0);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f4), 0);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f8), 0);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].fC), 0);
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f1C), 1);
        gui_element_set_text(ui_id_offset(&D_2218F8, D_003D2618[slot].f1C), text_get(0x238));
        gui_element_set_visible(ui_id_offset(&D_2218F8, D_003D2618[slot].f18), 0);
        if (D_30E5C8[slot].h != 0) {
            func_00499CE0(D_30E5C8[slot].h);
            D_30E5C8[slot].h = 0;
        }
        D_30E5C8[slot].h = func_00499CA0(&D_1CDFD0[slot], -1);
        func_00506120(ui_id_offset(&D_2218F8, D_003D2618[slot].f10), D_30E5C8[slot].h);
    }
}
