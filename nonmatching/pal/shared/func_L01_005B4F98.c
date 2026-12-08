/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss.
 * BYTES 51/184 (30 words differ). Restores the wide saved-register frame. The twelve getter calls resolve. Saved slots, the ninth-argument load and the store at +0x4E remain reordered; the getter declaration still needs a shared object type.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_005B4F98
 * nonmatching/pal/shared/func_L01_005B4F98.c --diff
 */
#include "common.h"

struct Obj;
extern s32 func_00476660(struct Obj *object);

/* Initialize the optional descriptor and clear flag 2 on its owner. */
void func_L01_005B4F98(struct Obj *object, s32 first, s32 second, u32 param,
                       s32 mode, u32 low, u32 high, s32 type, s32 extra)
{
    u8 *node = (u8 *)(u32)func_00476660(object);
    u8 *owner = (u8 *)object;

    if (node != NULL) {
        u32 packed = (low & 0xFFFFU) | (high << 16);
        *(u16 *)(owner + 0x34) &= 0xFFFDU;
        node[0x16] = (u8)type;
        node[0x15] = (u8)first;
        node[0x17] = (u8)second;
        *(u32 *)(node + 0x48) = param;
        *(u16 *)(node + 0x4C) = (u16)mode;
        *(u32 *)(node + 0x44) = packed;
        *(u16 *)(node + 0x4E) = (u16)extra;
    }
}
