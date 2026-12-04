/* cflags: -Wuninitialized */
/* Not matching yet. BYTES 2/104 (1 words differ).
 * Differing instruction offsets include 0x30.
 * Reproduce with
 * python tools/check_func.py --version pal func_004C3F68 nonmatching/pal/game/func_004C3F68.c --diff
 */
#include "common.h"

typedef struct {
    s32 phase;
    u8 pad04[0xC];
    s32 index;
    u8 pad14[0x60];
} State;

typedef struct {
    s32 handle;
    s32 field04;
} MenuItem;

extern State D_0030B7F8[];
extern const MenuItem D_003D23B0[];
extern s32 D_00221980;
extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *group, s32 item);
extern s32 func_005063C0(s32 handle, u32 color);

void func_004C3F68(void)
{
    State *state = D_0030B7F8;
    s32 slot = func_00506BB8();
    s32 handle;

    state += slot;
    handle = func_004A2798(&D_00221980, D_003D23B0[state->index].handle);
    func_005063C0(handle, 0x80808080u);
}
