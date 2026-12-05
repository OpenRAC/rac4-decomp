/* Not matching yet. BYTES 7/148 (4 words differ).
 * Differing instruction offsets include 0x68, 0x78, 0x7C, 0x80.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_00620DE0 nonmatching/pal/l41_battledome_tower/func_L41_00620DE0.c --diff
 */
#include "common.h"

typedef struct {
    u32 kind;
    s32 owner;
    u8 pad08[0x24];
    u8 flag;
} Record;

extern u32 D_L41_00220558;
extern u32 D_L41_00220560;
extern s32 D_L41_00223854;
extern s32 func_005123A0(s32);
extern s32 func_L41_00621CE8(s32 *);

static inline s32 check_owner(s32 handle)
{
    Record *record = (Record *)func_005123A0(handle);
    s64 result = 0;

    if (record != 0)
        result = func_L41_00621CE8((s32 *)record) != 0;
    return result;
}

s32 func_L41_00620DE0(s32 handle)
{
    Record *record = (Record *)func_005123A0(handle);

    if (record != 0 && ((record->kind & D_L41_00220560) >> D_L41_00220558) == 6 &&
        record->flag != 0) {
        return record->owner == D_L41_00223854;
    }
    return check_owner(handle);
}
