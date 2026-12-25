#include "common.h"
#include "names/game.h"

extern s32 D_1DFA70[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Entry3;

extern Entry3 D_323680[];
extern void copy_aligned(void *, const void *, u32);

/* Appends data to a staging buffer and records an entry with its address, size and tag. Copies
   count qwords but reserves size qwords; returns the entry index, -1 when the buffer lacks room
   or -2 when 64 entries are used. */
s32 func_004E2990(s32 source, s32 copy_qwords, s32 size_qwords, s32 tag)
{
    s32 next_count;
    s32 index;
    s32 size_bytes;

    size_bytes = size_qwords << 4;
    if (D_1DFA70[1] - (D_1DFA70[12] - D_1DFA70[0]) < size_bytes) {
        return -1;
    }
    if (D_1DFA70[13] == 0x40) {
        return -2;
    }
    copy_aligned((void *)D_1DFA70[12], (const void *)source, (u32)(copy_qwords << 4));
    next_count = D_1DFA70[13];
    index = next_count;
    next_count++;
    D_323680[index].unk0 = D_1DFA70[12];
    D_323680[index].unk4 = size_qwords;
    D_323680[index].unk8 = tag;
    D_1DFA70[13] = next_count;
    D_1DFA70[12] += size_bytes;
    return index;
}
