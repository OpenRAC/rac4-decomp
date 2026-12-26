#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[512];
    u8 b200[48];
    u128_t v230;
    u8 pad240[691 - 576];
    u8 b2B3;
    u8 pad2B4[712 - 692];
    f32 f2C8;
    u8 pad2CC[728 - 716];
    f32 f2D8;
    u8 pad2DC[1136 - 732];
} Ent_5271A0;
extern void copy_aligned(u8 *, void *, s32);
extern Ent_5271A0 cameras[];

/* PAL: from rac3-decomp's func_L01_003EE670 */
void camera_hero_view_init(u8 *obj)
{
    Ent_5271A0 *ent = &cameras[*(s32 *)(obj + 148)];
    *(u128_t *)(obj + 48) = ent->v230;
    copy_aligned(obj, ent->b200, 48);
    *(u16 *)(obj + 126) = 0;
    ent->b2B3 = 0;
    cameras[*(s32 *)(obj + 148)].f2D8 = 0.075f;
    cameras[*(s32 *)(obj + 148)].f2C8 = 0.075f;
}
