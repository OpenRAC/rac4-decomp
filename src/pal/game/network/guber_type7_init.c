#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x18];
    s32 f18;
    s16 f1C;
    u8 pad1E[2];
    s32 f20;
    s32 f24;
    s32 f28;
    u8 f2C;
    u8 pad2D[3];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    u8 f50;
    u8 f51;
} Record;

/* Initialize the same record fields as the level callback func_L00_006F5840. */
void guber_type7_init(Record *record)
{
    record->f20 = 0;
    record->f1C = 0;
    record->f24 = -1;
    record->f28 = -1;
    record->f2C = 0;
    record->f30 = 0;
    record->f34 = -1;
    record->f48 = -1;
    record->f38 = -1;
    record->f44 = -1;
    record->f3C = -1;
    record->f40 = -1;
    record->f50 = 0;
    record->f4C = -1;
    record->f51 = 1;
    record->f18 = 0;
}
