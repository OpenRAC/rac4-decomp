/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_id_not_listed(s32 offset, s32 count, const s32 *excluded);

static inline u32 rotateRight8(u32 value)
{
    return (((s32)value >> 8) & 0x00FFFFFF) | ((value << 24) & 0xFF000000);
}

static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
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

typedef s32 (*WordOperation)(s32, s32, s32, s32, const s32 *);

/* Undoes the byte reorder on every word before `end`, except the listed offsets from `base`.
   Returns 0. */
s32 dnas_menu_entry_shuffle(s32 address, s32 end, s32 base, s32 skip_count, const s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(u32 *)address = restoreWord(*(u32 *)address);
        }
    }
    return 0;
}

/* XORs every word before `end` with 0x09F8ED17 and rotates it right by 13, except the listed
   offsets. Returns 0. */
s32 dnas_menu_entry_unmask_rotate(s32 address, s32 end, s32 base, s32 skip_count, const s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(u32 *)address = rotateRight13(*(u32 *)address ^ 0x09F8ED17);
        }
    }
    return 0;
}

/* Undoes the byte reorder, XORs with 0xA95128C3 and rotates right by 8 every word before `end`,
   except the listed offsets. Returns 0. */
s32 dnas_menu_entry_byte_mix(s32 address, s32 end, s32 base, s32 skip_count, const s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = rotateRight8(restoreWord(value) ^ 0xA95128C3);
        }
    }
    return 0;
}

/* XORs with 0x09F8ED17, rotates right by 8 and by 13 and restores byte order on every word
   before `end`, except the listed offsets. Returns 0. */
s32 dnas_menu_entry_word_mix(s32 address, s32 end, s32 base, s32 skip_count, const s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 value = *(u32 *)address;
            *(u32 *)address = restoreWord(rotateRight13(rotateRight8(value ^ 0x09F8ED17)));
        }
    }
    return 0;
}
