/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed(s32 offset, s32 count, s32 *excluded);

static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
}

/* XORs each word in [address, end) with 0x09F8ED17 and rotates it right by 13 bits. Words whose
   offset from base is in the skip list are left as they are. Returns 0. */
s32 dnas_word_xor_rotr13_b(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(u32 *)address = rotateRight13(*(u32 *)address ^ 0x09F8ED17);
        }
    }
    return 0;
}

static inline u32 rotateRight8(u32 value)
{
    return (((s32)value >> 8) & 0x00FFFFFF) | ((value << 24) & 0xFF000000);
}

static inline u32 restoreWord(u32 value)
{
    u32 middle = (value << 8) & 0xFF00;
    u32 outer;

    middle |= ((s32)value >> 8) & 0x00FF0000;
    outer = ((s32)value >> 16) & 0xFF;
    outer |= (value << 16) & 0xFF000000;
    return middle | outer;
}

/* Undoes the byte shuffle of each word in [address, end), XORs it with 0xA95128C3 and rotates it
   right by 8 bits. Words whose offset from base is in the skip list are left as they are.
   Returns 0. */
s32 dnas_word_unshuffle_xor_rotr8_b(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = rotateRight8(restoreWord(value) ^ 0xA95128C3);
        }
    }
    return 0;
}

/* XORs each word in [address, end) with 0x09F8ED17, rotates it right by 8 and then 13 bits and
   undoes the byte shuffle. Words whose offset from base is in the skip list are left as they
   are. Returns 0. */
s32 dnas_word_xor_rotr_unshuffle_b(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = restoreWord(rotateRight13(rotateRight8(value ^ 0x09F8ED17)));
        }
    }
    return 0;
}

/* XORs each word in [address, end) with 0x09F8ED17. Words whose offset from base is in the skip
   list are left as they are. Returns 0. */
s32 dnas_word_xor_09f8ed17_b(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(u32 *)address = *(u32 *)address ^ 0x09F8ED17;
        }
    }
    return 0;
}

/* XORs each word in [address, end) with 0xA95128C3. Words whose offset from base is in the skip
   list are left as they are. Returns 0. */
s32 dnas_word_xor_a95128c3_b(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(u32 *)address = *(u32 *)address ^ 0xA95128C3;
        }
    }
    return 0;
}

/* Rotates each word in [address, end) right by 13 bits. Words whose offset from base is in the
   skip list are left as they are. Returns 0. */
s32 dnas_word_rotr13_b(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 13) & 0x7FFFF) | (((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}

/* Rotates each word in [address, end) right by 8 bits. Words whose offset from base is in the
   skip list are left as they are. Returns 0. */
s32 dnas_word_rotr8_b(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, skip_count, skip_offsets) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 8) & 0xFFFFFF) | (((u32)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
