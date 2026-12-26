#include "overlay_object_flags.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 mask_bit;
} SequenceData;
typedef struct {
    u8 pad0[4];
    SequenceData *data;
} SequenceHeader;
typedef struct {
    u8 pad0[0x18];
    SequenceHeader *header;
} Sequence;
typedef struct {
    u8 pad0[0xC];
    u8 sequence_count;
    u8 padD[0x48 - 0xD];
    Sequence *sequences[1];
} MobyClass;
typedef struct {
    u8 pad0[0x24];
    MobyClass *class_data;
    u8 pad28[0x54 - 0x28];
    u8 current_sequence;
} Moby;
typedef struct {
    u8 pad0[0x198];
    u64 bit_masks[1];
} AnimBitTable;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    s32 fC;
    u8 pad10[0x38 - 0x10];
    AnimBitTable *f38;
    AnimBitTable *f3C;
    u8 pad40[0x74 - 0x40];
    s32 anim_mask;
    u8 pad78[0x1A0 - 0x78];
    u64 f1A0;
    u64 f1A8;
} Type5;

Type5 *func_00595D00();

/* Sets or clears bit bit_number (1 to 32) in the record's mask, updates two 64-bit masks and
   recomputes its flags from the class's animation sequences; returns 1 if the bit changed. */
s32 moby_set_anim_mask_bit(void *object, s32 bit_number, s32 enable) {
    Moby *arg0 = object;
    Type5 *record;
    u32 bit;
    s32 mask;
    s32 is_set;
    s32 i;
    SequenceData *sequence_data;

    record = func_00595D00(arg0);
    if (record == NULL || (u32)(bit_number - 1) >= 32) {
        return 0;
    }
    mask = 1 << (bit_number - 1);
    is_set = (record->anim_mask & mask) > 0;
    if (is_set == enable) {
        return 0;
    }
    if (enable != 0) {
        record->anim_mask |= mask;
        if (record->f38 != NULL) {
            record->f1A0 |= record->f38->bit_masks[bit_number];
        }
        if (record->f3C != NULL) {
            record->f1A8 |= record->f3C->bit_masks[bit_number];
        }
    } else {
        record->anim_mask &= ~mask;
        if (record->f38 != NULL) {
            record->f1A0 &= ~record->f38->bit_masks[bit_number];
        }
        if (record->f3C != NULL) {
            record->f1A8 &= ~record->f3C->bit_masks[bit_number];
        }
    }
    record->f4 &= 0xFFFF1FFC;
    for (i = 0; i < arg0->class_data->sequence_count; i++) {
        sequence_data = arg0->class_data->sequences[i]->header->data;
        if (sequence_data != NULL && ((record->anim_mask >> (sequence_data->mask_bit - 1)) & 1)) {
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
    sequence_data = arg0->class_data->sequences[arg0->current_sequence]->header->data;
    if (sequence_data != NULL && sequence_data->mask_bit == bit_number) {
        record->fC = 1;
    }
    return 1;
}
