/* cflags: @ee29 -O2 -G0 -mcheck-zero-division */
/* SIZE ours 260 / disc 248. Hashes the tagged value through one of four branches. Dispatch delay slots and the packing of tag and hash differ.
 * Reproduce with tools/check_func.py --version pal func_L00_0051CA48.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0051CA48
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0051CA48.c --diff. */
#include "pal/l00_hash_table.h"

typedef struct {
    const void *f00;
    const void *f04;
    s32 id;
    s32 length;
    const u8 *data;
} PalTaggedValue;

typedef struct {
    s32 tag;
    const PalTaggedValue *value;
} PalTaggedKey;

typedef struct {
    s32 f00;
    s32 name;
    const void *required;
    u8 pad0C[0xC];
} PalBuiltinRecord;

extern void *D_004A1888[];
extern const PalBuiltinRecord D_004A0640[];
extern u64 func_L00_004F9580(s32);
extern s32 func_L00_0051C640(s32 *, s32 *);
extern HashTable *func_L00_004F8D88(HashFunction, HashCompare);
extern s32 func_L00_004F8BE0(HashTable *, s32);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

u64 func_L00_0051CA48(s32 address)
{
    const PalTaggedKey *key = (const PalTaggedKey *)address;
    s32 tag = key->tag;
    const PalTaggedValue *value = key->value;
    s32 hash = 0;

    switch (tag) {
    case 0:
        {
            s32 length = value->length;
            const u8 *data = value->data;
            s32 i;
            s32 shift = 0;
            hash = (s32)((u32)length << 20);
            for (i = 0; i < length; i++, shift += 3) {
                hash ^= (u32)data[i] << (shift % 24);
            }
        }
        break;
    case 1:
        hash = func_L00_004F9580((s32)value->f00);
        break;
    case 2:
        hash = func_L00_004F9580((s32)value->f04);
        break;
    case 3:
        hash = value->id;
        break;
    }
    return (s32)(((u32)key->tag << 30) | (hash & 0x3FFFFFFF));
}
