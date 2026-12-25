#include "common.h"

/* Stores arg1 at byte 0x1C of entry arg0 of D_2F32B8 (0x54 bytes each) and calls func_004A7958 and func_004C5658 when it changes. */
extern void func_004A7958(s32 arg0, s32 arg1);
extern void func_004C5658();
extern u8 D_2F32B8[];

/* Stores a byte at 0x1C of a player's UI record and, when it changes, calls func_004A7958 and
   func_004C5658. */
void func_00498098(s32 player, s32 value) {
    u8 *record;

    record = &D_2F32B8[player * 0x54];
    if (record[0x1C] != value) {
        record[0x1C] = value;
        func_004A7958(player, value);
        func_004C5658(player, value);
    }
}
