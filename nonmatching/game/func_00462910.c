/* Not matching yet: SIZE ours 308 / disc 356. Texture branches share header generation and schedule descriptor loads differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00462910 nonmatching/game/func_00462910.c --diff
 */
#include "common.h"

typedef struct { u64 word; u64 unused; } PacketWord;
typedef struct { u64 first, second, third; } Descriptor;

extern Descriptor D_00241B60[];
extern PacketWord D_00241CE0[], D_00241CF8[];
extern s32 D_001DFD00;

/* Write texture state words for an indexed or fallback texture. */
void func_00462910(PacketWord *out, s32 a, s32 b, s32 c, s32 d, s32 index)
{
    const Descriptor *descriptor = &D_00241B60[index];
    u64 first = descriptor->first;
    u64 second = descriptor->second;
    u64 third = descriptor->third;

    if (index >= 0) {
        out[0].word = (second & 0x1C) | ((u64)b << 6) | 0x20 | ((u64)a << 32);
        out[1].word = (u64)c | ((u64)d << 2) | ((u64)index << 24);
        out[2].word = first;
        out[3].word = third;
    } else if (index < -1) {
        const PacketWord *fallback = index == -3 ? D_00241CF8 : D_00241CE0;
        out[0].word = ((u64)a << 32) | 0x20 | ((u64)b << 6);
        out[1].word = 5;
        out[2].word = fallback[0].word;
        out[3].word = fallback[1].word;
    } else {
        out[0].word = ((u64)a << 32) | 0x20 | ((u64)b << 6);
        out[1].word = 5;
        out[2].word = (D_001DFD00 >> 8) | 0xC004000 | ((((u64)0x8000 << 29) | 0x9800) << 19);
        out[3].word = 0;
    }
}
