#include "overlay_object_flags.h"

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
} Type4;
typedef struct {
    u8 pad0[4];
    Type4 *f4;
} Type3;
typedef struct {
    u8 pad0[0x18];
    Type3 *f18;
} Type2;
typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[0x48 - 0xD];
    Type2 *f48[1];
} Type1;
typedef struct {
    u8 pad0[0x24];
    Type1 *f24;
    u8 pad28[0x54 - 0x28];
    u8 f54;
} Type0;
typedef struct {
    u8 pad0[0x198];
    u64 f198[1];
} Type6;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[0x38 - 0x10];
    Type6 *f38;
    Type6 *f3C;
    u8 pad40[0x74 - 0x40];
    s32 f74;
    u8 pad78[0x1A0 - 0x78];
    u64 f1A0;
    u64 f1A8;
} Type5;

Type5 *func_00595D00();

/* Sets or clears bit bit_number (1 to 32) in the record's mask, updates two 64-bit masks and
   recomputes its flags from the class's animation sequences; returns 1 if the bit changed. */
s32 func_L01_005B4FE8(void *object, s32 bit_number, s32 enable) {
    Type0 *arg0 = object;
    Type5 *record;
    u32 bit;
    s32 mask;
    s32 is_set;
    s32 i;
    Type4 *sequence_data;

    record = func_00595D00(arg0);
    if (record == NULL || (u32)(bit_number - 1) >= 32) {
        return 0;
    }
    mask = 1 << (bit_number - 1);
    is_set = (record->f74 & mask) > 0;
    if (is_set == enable) {
        return 0;
    }
    if (enable != 0) {
        record->f74 |= mask;
        if (record->f38 != NULL) {
            record->f1A0 |= record->f38->f198[bit_number];
        }
        if (record->f3C != NULL) {
            record->f1A8 |= record->f3C->f198[bit_number];
        }
    } else {
        record->f74 &= ~mask;
        if (record->f38 != NULL) {
            record->f1A0 &= ~record->f38->f198[bit_number];
        }
        if (record->f3C != NULL) {
            record->f1A8 &= ~record->f3C->f198[bit_number];
        }
    }
    record->f4 &= 0xFFFF1FFC;
    for (i = 0; i < arg0->f24->fC; i++) {
        sequence_data = arg0->f24->f48[i]->f18->f4;
        if (sequence_data != NULL && ((record->f74 >> (sequence_data->f7 - 1)) & 1)) {
            if (sequence_data->f4 == 1) {
                record->f4 |= 1;
            } else if ((u8)(sequence_data->f4 - 2) < 2) {
                record->f4 |= 2;
            } else if (sequence_data->f6 == 2) {
                record->f4 |= 0x2000;
            } else if (sequence_data->f6 == 3) {
                record->f4 |= 0x4000;
            } else if (sequence_data->f6 == 4) {
                record->f4 |= 0x8000;
            }
        }
    }
    sequence_data = arg0->f24->f48[arg0->f54]->f18->f4;
    if (sequence_data != NULL && sequence_data->f7 == bit_number) {
        record->fC = 1;
    }
    return 1;
}
