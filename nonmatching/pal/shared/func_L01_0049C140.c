/* cflags: -O2 -G8 */
/* Not matching yet. BYTES 13/208 (6 words differ).
 * Differing instruction offsets include 0x64, 0x6C, 0x84, 0x88 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L01_0049C140 nonmatching/pal/shared/func_L01_0049C140.c --diff
 */
#include "common.h"

typedef struct V_0049A7E8 {
    u8 pad0[0x18];
    f32 unk18;
    f32 unk1C;
    s32 unk20[3];
    s32 unk2C;
} V_0049A7E8;

typedef struct M_0049A7E8 {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0xAC - 0x21];
    V_0049A7E8 *unkAC;
} M_0049A7E8;

typedef struct G_0049A7E8 {
    u8 pad0[0x2E20];
    f32 unk2E20;
} G_0049A7E8;

M_0049A7E8 *D_00221D70 = 0;
extern s32 D_0021DE3C;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern G_0049A7E8 *func_00511CC0(s32);
extern s32 func_L00_005A1078(void);
extern s32 func_00453CE8(void *);
extern s32 func_L01_0049C140(M_0049A7E8 *);
extern void func_L01_0049C210(M_0049A7E8 *);


typedef s32 (*SceneCallback)(void);

extern SceneCallback D_L01_00222DD0[];
extern void *D_L01_00222DE0[];
extern SceneCallback D_L01_00222DF0[];
extern void *D_L01_00222E00[];
extern s32 func_L01_0049CC98(void);
extern s32 func_L01_00589620(SceneCallback *callbacks, void **users, s32 capacity,
                            SceneCallback callback, void *user);
extern void func_00474368(void *object, s32 state, s32 animation);

s32 func_L01_0049C140(M_0049A7E8 *object)
{
    V_0049A7E8 *block;

    if (object->unk20 != 0)
        return 0;

    block = object->unkAC;
    block->unk20[0] = 0x73A;
    D_00221D70 = object;
    *(s32 *)((u8 *)block + 4) = -1;
    block->unk18 = func_00511CC0(0)->unk2E20;
    block->unk1C = func_00511CC0(1)->unk2E20;
    func_L01_00589620(D_L01_00222DD0, D_L01_00222DE0, 4, func_L01_0049CC98, object);
    func_L01_00589620(D_L01_00222DF0, D_L01_00222E00, 4, func_L01_0049CC98, object);
    func_00474368(object, 1, -1);
    return 1;
}
