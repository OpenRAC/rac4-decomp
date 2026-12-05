/* Not matching yet. BYTES 121/368 (36 words differ).
 * Differing instruction offsets include 0xA0, 0xA4, 0xA8, 0xAC and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L01_004A9670 nonmatching/pal/shared/func_L01_004A9670.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x679];
    u8 selector;
    u8 pad67A[0xE];
    u8 blocked;
    u8 pad689[0xD];
    u8 lastPick;
    u8 pad697[0x3D];
    s32 sound;
} DispatchVars;

typedef struct {
    u8 pad0[0x20];
    u8 mode;
    u8 pad21[0x48];
    u8 animation;
    u8 pad6A[0x42];
    DispatchVars *vars;
} DispatchObject;

typedef struct {
    u8 pad0[0x18];
    s32 markedFrame;
    u8 pad1C[0x30];
    s32 lastFrame;
} AudioState;

extern s32 D_0021DE40;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern AudioState *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 func_L01_004A8B18(u8 *, s32, ...);
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);

void func_L01_004A9670(DispatchObject *object, s32 mode)
{
    DispatchVars *vars = object->vars;
    AudioState *audio = func_0047DE20();
    s32 id;

    if (vars->blocked != 0 || object->mode == 0x18 || object->animation == 5)
        return;
    if ((s32)((u32)D_0021DE40 - (u32)audio->lastFrame) < 3000)
        return;
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0)
        return;
    if (func_00472E40(4) != 0)
        return;

    switch (mode) {
    case 1:
        id = -1;
        break;
    case 2:
        id = -1;
        break;
    case 3:
        id = -1;
        break;
    case 4:
        id = -1;
        break;
    case 5:
        id = -1;
        if (vars->selector == 1)
            id = (s16)func_L01_004A8B18(&vars->lastPick, 2, 0x2A91, 0x2A92);
        else if (vars->selector == 2)
            id = (s16)func_L01_004A8B18(&vars->lastPick, 1, 0x2A93);
        break;
    case 6:
        id = -1;
        break;
    case 7:
        id = -1;
        break;
    case 8:
        id = -1;
        break;
    case 9:
        id = -1;
        break;
    case 10:
        id = -1;
        break;
    case 11:
        id = -1;
        break;
    case 12:
    default:
        id = -1;
        break;
    }
    if (id >= 0) {
        audio->markedFrame = D_0021DE40;
        vars->sound = id;
        audio->lastFrame = D_0021DE40;
        func_0045DFC8(id, -1, 3, (s32)object, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
