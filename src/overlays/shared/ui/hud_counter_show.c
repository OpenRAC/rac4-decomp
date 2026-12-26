#include "common.h"

#include "vu0.h"
#include "names/core.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 flags;
    s32 count;
    s32 timer;
    s32 delta;
    u8 pad10[0x90 - 0x10];
    s8 text[0x20];
    s8 text2[0xDC - 0xB0];
    f32 show_time;
    f32 xE0;
    u8 padE4[0xEC - 0xE4];
} HudCounterSlot;

typedef struct {
    f32 x;
    f32 y;
} HudCounterPosition;

extern HudCounterSlot hud_indicator_slots[];
extern HudCounterPosition hud_counter_slot_positions[];
extern s8 hud_counter_total_format[];
extern s8 hud_counter_value_format[];
extern u8 hud_counter_slash_total_format[];
extern f32 D_0022055C;
extern f32 D_0022057C;

extern s32 libc_strlen(u8 *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_00560FC8(s8 *str, s32 limit, f32 size);
extern s32 func_005D72B8(s32 index);
extern void func_00659E90(s32, s32);
extern void func_00659F80(s32, s32);
extern void func_0065A538(s32, f32, f32);
extern f32 func_L00_005BCE18(f32 x);
extern u32 func_L00_005BD140(u32, u32, f32);
extern s32 gui_element_set_position_mp_menu(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_color_by_id_level(s32 handle, u32 value);
extern s32 func_L00_0069D028(s32, s32);
extern s32 func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);

static __inline__ f32 text_width(s8 *str, f32 size) {
    if (str != 0 && size != 0.0f) {
        return (f32)func_00560FC8(str, -1, size * D_0022055C) / D_0022057C;
    }
    return 0.0f;
}

/* Show an entry's counter: format its texts, scale and tint the labels and place them. */
s32 hud_counter_show(s32 index, s32 label, s32 value, s32 total) {
    s32 saved = func_L00_0069DC90();
    s32 slot;
    s32 over_limit;
    s32 timer;
    f32 size;
    f32 scale;
    f32 half;
    f32 width;
    f32 y;

    func_L00_0069DC48(index);
    slot = func_005D72B8(index);
    hud_indicator_slots[index].flags |= 8;
    hud_indicator_slots[index].show_time = 5.0f;
    if (value != hud_indicator_slots[index].count) {
        hud_indicator_slots[index].timer = 0;
        hud_indicator_slots[index].delta = value - hud_indicator_slots[index].count;
        hud_indicator_slots[index].count = value;
    }
    func_00659E90(0xE0009, label);
    size = 1.0f;
    libc_sprintf(hud_indicator_slots[index].text, hud_counter_total_format, total);
    {
        s32 len = libc_strlen((u8 *)hud_indicator_slots[index].text);

        libc_sprintf(hud_indicator_slots[index].text, hud_counter_value_format, len, value);
        libc_sprintf(hud_indicator_slots[index].text2, (s8 *)hud_counter_slash_total_format, len, total);
    }
    over_limit = total < value;
    func_L00_0069D028(0xE0009, 1);
    func_00659F80(0xE0009, 0x80D0D0D0);
    gui_element_set_color_by_id_level(0xE0009, 0x40000000);
    func_L00_0069D028(0xE000A, 1);
    func_L00_0069D028(0xE000B, 1);
    func_00659F80(0xE000B, 0x8020F0F0);
    gui_element_set_color_by_id_level(0xE000B, 0x40000000);
    gui_element_set_color_by_id_level(0xE000A, 0x40000000);
    if (over_limit) {
        size = 1.4f;
    }
    if (hud_indicator_slots[index].timer < 10 && hud_indicator_slots[index].delta < 0) {
        size = 1.2f;
    }
    size *= 1.2f;
    scale = size;
    timer = hud_indicator_slots[index].timer;
    if (timer < 13) {
        scale = (timer < 4 ? timer * 0.1f : (12 - timer) * 0.033f) * size + size;
    }
    func_0065A538(0xE000A, scale, scale);
    if (over_limit) {
        func_00659F80(0xE000A, func_L00_005BD140(0x80FFFFFF, 0x8040B0D0,
                                                   fabs_asm(func_L00_005BCE18(hud_indicator_slots[index].xE0))));
    } else if (hud_indicator_slots[index].timer < 20 && hud_indicator_slots[index].delta < 0) {
        func_00659F80(0xE000A, 0x803050FF);
    } else {
        func_00659F80(0xE000A, 0x8020F0F0);
    }
    half = text_width(hud_indicator_slots[index].text, size) * 0.5f;
    width = text_width(hud_indicator_slots[index].text2, 1.2f);
    y = hud_counter_slot_positions[slot].y + 0.04f;
    half *= 1.05f;
    gui_element_set_position_mp_menu(0xE000B, hud_counter_slot_positions[slot].x, y);
    gui_element_set_position_mp_menu(0xE000A, hud_counter_slot_positions[slot].x - width - half, y);
    return func_L00_0069DC48(saved);
}
