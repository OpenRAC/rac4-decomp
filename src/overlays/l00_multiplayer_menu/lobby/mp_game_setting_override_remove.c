#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_0070C410(s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC;
} Entry;

extern Entry mp_game_setting_table[];
extern u8 mp_game_setting_overrides[];

/* Clears the override of a setting and removes its bits from the group mask, releasing the group
   when the mask becomes empty. */
void mp_game_setting_override_remove(s32 overrides, s32 setting) {
    s32 t = func_0070C410(setting);
    s32 o12 = t * 0xC;
    s32 flag;
    s32 idx;
    s32 *p;
    s32 v;

    overrides += o12;
    flag = mp_game_setting_table[t].unkC;
    ((u8 *)overrides)[0x118] = 0;
    if (flag != 0) {
        u8 *base = mp_game_setting_overrides;
        u8 *b8 = base + 8;
        idx = mp_game_setting_table[t].unk4 * 0x14;
        p = (s32 *)(b8 + idx);
        v = *p & ~mp_game_setting_table[t].unk8;
        *p = v;
        if (v == 0) {
            base[idx] = 0;
        }
    }
}
