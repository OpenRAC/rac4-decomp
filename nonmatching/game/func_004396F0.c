/* SIZE ours 232 / disc 236.
 * The result path now uses the retail table base. The fallback folds the pending-table offset into its address and uses different temporaries.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_004396F0 nonmatching/game/func_004396F0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x1A];
    s16 f1A;
    s32 f1C;
} Type1;

typedef struct {
    u8 pad0[0xD];
    u8 count;
    u8 padE[0x1A];
    Type1 *entries;
} Type2;

typedef struct {
    s32 flags;
    s16 pending[2];
} Type3;

extern u8 D_00243750[];
extern Type2 *D_00242C00[];
extern struct { u8 pad[0x90]; void *entries[16]; } D_001D2200;
extern Type3 D_0020B9C0;

void func_004396F0(void *result, s64 arg)
{
    s32 *request = (s32 *)(s32)arg;

    if (result != NULL) {
        Type2 *table = D_00242C00[D_00243750[(s32)((u32)*request << 4) >> 16]];
        s32 i;

        for (i = 0; i < table->count; i++) {
            table->entries[i].f1C = (s32)((u32)*request << 20) >> 28;
            table->entries[i].f1A = i;
        }
        D_001D2200.entries[(s32)((u32)*request << 20) >> 28] = result;
        *(u8 *)request = 5;
    } else {
        s32 value = *request;
        s16 *slot = D_0020B9C0.pending + (value >> 28);

        if (*slot == -1)
            *slot = (u32)value >> 12;
        *(u8 *)request = 0;
    }
}
