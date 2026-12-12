/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 19/216 (11 words differ).
 * First differing words at +0x18, +0x20, +0x2C, +0x38.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_003D2488 nonmatching/pal/l01_dreadzone_station/func_L01_003D2488.c --diff
 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
typedef struct { u8 pad[0x70]; f32 scale; u8 rest[0x6C]; vu0_q axis; } Obj;
extern f32 D_L01_00222C8C;
extern u8 D_L01_00222C20[];
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32,f32);
extern vu0_q func_L01_005A32E0(Obj *,vu0_q,f32,f32,f32);
extern void func_L01_00555250(void *,vu0_q,vu0_q,f32,u32,u32,s32,s32);
void func_L01_003D2488(Obj *o)
{
    vu0_q pos[1];
    if (D_L01_00222C8C < 0.9f && !func_00472E40(15)) {
        pos[0] = func_L01_005A32E0(o,pos[0],o->scale*0.0f,o->scale*-5.5f,o->scale*6.75f);
        func_L01_00555250(D_L01_00222C20,pos[0],o->axis,func_00472EB8(0.3f,1.0f),ee_alpha(127)|ee_rgb(128,128,128),ee_rgb(128,128,128),0,0);
    }
}
