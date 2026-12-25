#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L00_0061F798(s32, s32);
extern void func_L01_005241D8(s32);
extern s32 func_L01_00584068();
extern s32 func_L01_005864C8(void);
extern s32 current_level;
extern u8 D_1F87F0[];
s32 current_mission = 0;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 *moby_array;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type1;

typedef struct {
    s32 f0;
    s32 (*f4)(u8 *);
} Type2;

/* Runs the current mission's exit action unless the mission is already completed: shows the
   screen for the record's +4 id, or switches on the record's moby when its class allows. Returns
   1 when something was run. */
s32 func_L01_00586540(void) {
    Type1 *record;
    Type2 *switch_table;
    Type2 *value_table;
    Type2 *r2;
    s32 screen_id;
    u8 *moby;
    u8 *s;
    s32 slot;
    s32 flags = D_1F87F0[current_mission * 12 + ((current_level - 1) % 20) * 0x304 + 8];

    if ((flags >> 2) & 1) return 0;
    if ((current_level == 1 || current_level == 0x15) && current_mission == 1) return 0;
    slot = current_mission;
    record = (Type1 *)func_L01_00584068(slot);
    if (record == 0) goto L00586734;
    screen_id = record->f4;
    if (screen_id != -1) {
        if (D_0021E824 == 0 && (u32)D_0021E828 < 2 && func_L01_005864C8()) {
            func_L00_0061F798(0, 3);
        }
        func_L01_005241D8(screen_id);
        return 1;
    }
    {
        s32 moby_index = record->f8;
        if (moby_index == screen_id) goto L00586734;
        moby = moby_array + moby_index * 0x100;
    }
    switch_table = func_L00_005DEBD0(*(s16 *)(moby + 0xBC), 0x13, 0xC);
    value_table = func_L00_005DEBD0(*(s16 *)(moby + 0xBC), 0x14, 8);
    if (switch_table == 0) goto L00586734;
    if (switch_table->f4 == 0) return 0;
    if (value_table == 0) return 0;
    if (value_table->f4 == 0) return 0;
    if (value_table->f4(moby) != 0) return 0;
    r2 = 0;
    if (*(s16 *)(moby + 0xBC) == 0xF6E) {
        r2 = func_L00_005DEBD0(0xF6E, 0, 8);
    }
    s = *(u8 **)(moby + 0xAC);
    if (r2 != 0 && r2->f4 != 0 && !r2->f4(moby)) return 0;
    if (D_0021E824 == 0 && (u32)D_0021E828 < 2 && *(s32 *)(s + 0x6C) != 0xA0 && func_L01_005864C8()) {
        func_L00_0061F798(0, 3);
    }
    switch_table->f4(moby);
    return 1;
L00586734:
    return 0;
}
