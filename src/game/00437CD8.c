#include "common.h"
#include "names/game_data.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18;
} Count;

extern u32 func_00469C40(const void *, void *);
extern u8 D_00171D38[];
extern u8 *message_table;
extern Count message_state[];

u8 *D_0021E1C8 = 0;
s32 *D_0021E1CC = 0;

/* Stores arg0 in byte 0xBD of D_00171D38, unpacks the block of the table at D_0021E1CC that
   the value selects into the buffer at D_0021E1C8, keeps the buffer in `message_table`, stores its
   entry count (first word / 16) and adds the buffer address to the first word of each
   16-byte entry */
void func_00437CD8(u16 arg0)
{
    s32 *table;
    u8 *src;
    s32 i;

    table = D_0021E1CC;
    src = 0;
    if (table == 0 || D_0021E1C8 == 0) {
        return;
    }
    D_00171D38[0xBD] = arg0;
    switch (D_00171D38[0xBD]) {
    case 0:
    case 1:
        src = (u8 *)table + table[0];
        break;
    case 2:
        src = (u8 *)table + table[2];
        break;
    case 3:
        src = (u8 *)table + table[4];
        break;
    case 4:
        src = (u8 *)table + table[6];
        break;
    case 5:
        src = (u8 *)table + table[8];
        break;
    }
    func_00469C40(src, D_0021E1C8);
    message_table = D_0021E1C8;
    message_state[0].f18 = *(u32 *)message_table >> 4;
    for (i = 0; i < message_state[0].f18; i++) {
        *(s32 *)(message_table + i * 16) += (s32)message_table;
    }
}
