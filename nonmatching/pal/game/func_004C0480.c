/* Not matching yet. BYTES 3/188 (3 words differ).
 * Differing instruction offsets include 0x44, 0x58, 0x64.
 * Reproduce with
 * python tools/check_func.py --version pal func_004C0480 nonmatching/pal/game/func_004C0480.c --diff
 */
#include "common.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s32 f04;
    s32 kind;
} Payload;

typedef struct {
    u8 pad00[8];
    Payload *payload;
    u8 pad0C[0xC];
} Row;

typedef struct {
    u8 pad00[0x34];
    Row *rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
} List;

static inline Row *row_at(List *list, s32 i)
{
    if (i < 0) {
        i = list->selected;
        if (i < 0)
            return NULL;
    }
    return &list->rows[i];
}

extern s32 func_00506BB8(void);

typedef struct {
    u8 before[0x1EC];
    List list;
    u8 after[0x258 - 0x1EC - sizeof(List)];
} Context;

extern Context D_0030B358[];

s32 func_004C0480(void)
{
    Context *context = &D_0030B358[func_00506BB8()];
    s32 result = -1;
    s32 first = 1;
    List *list = &context->list;
    s32 i;

    for (i = 0; i < list->count; i++) {
        Payload *payload = row_at(&context->list, i)->payload;
        if (payload->f02 != 0 && payload->f00 == 0 && first) {
            result = i;
            first = 0;
        }
    }

    return result;
}
