/* Not matching yet: SIZE ours 228 / disc 240. Transfer setup retains fewer registers; confirm the fixed fallback limit symbol if revisiting.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_004635C8 nonmatching/game/func_004635C8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x64C];
    s32 f64C;
    u8 pad650[0x18];
    s32 f668, f66C;
} Type1;

extern Type1 D_001C2040[];
extern u8 *D_0023ABBC;
extern u8 *D_0021DA24;
extern u8 D_01E99F80[];
extern void func_001634A8(s32);
extern s32 func_00163808(s32, void *, u32, s32, s32, s32, s32);

/* Reserve space for the transfer, aligning it below the selected limit. */
s32 func_004635C8(void)
{
    s32 length = ((D_001C2040[0].f66C << 11) + 0x106F) & ~0xFFF;
    u8 *buffer;
    if (D_0023ABBC) {
        D_0021DA24 = (u8 *)(((u32)D_0023ABBC - 0x80 - length) & ~0xF);
    } else {
        D_0021DA24 = (u8 *)(((u32)D_01E99F80 - length) & ~0xF);
    }
    *(s32 *)(D_0021DA24 + 8) = 0x80;
    buffer = D_0021DA24 + *(s32 *)(D_0021DA24 + 8);
    func_001634A8(1);
    func_00163808(0, buffer, D_001C2040[0].f668 + D_001C2040[0].f64C, D_001C2040[0].f66C, 0, 0, 0);
    return 1;
}
