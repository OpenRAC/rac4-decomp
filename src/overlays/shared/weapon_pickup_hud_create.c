#include "common.h"
#include "names/levels.h"

extern s32 func_L00_0069DC90(void);
extern void func_L00_0069DC48(s32);
extern s32 func_L01_0065B800(s32);
extern void func_0065B7C8(s32);
extern void func_L00_00628000(s32);
extern void func_0065A538(s32, f32, f32);
extern void func_00659F80(s32, s32);
extern void func_00659C98(s32, s32);
extern s32 func_L00_0069D028(s32, s32);
extern s32 func_L00_0069DFB8(s32, s32);
extern s32 func_L00_0069DD58(s32, s32);

/* Set up a block of 0x14 slots from 0x1D0001 when the 0x1D0000 query reports it free. */
void weapon_pickup_hud_create(s32 unused, s32 arg1) {
    s32 saved;
    s32 id;
    s32 i;

    saved = func_L00_0069DC90();
    func_L00_0069DC48(arg1);
    if (func_L01_0065B800(0x1D0000) == 0) {
        func_0065B7C8(0x1D0000);
        for (i = 0; i < 0x14; i++) {
            id = i + 0x1D0001;
            func_L00_00628000(id);
            func_0065A538(id, 0.05f, 0.066666506f);
            func_00659F80(id, 0x80D0D0D0);
            func_00659C98(id, 1);
            func_L00_0069D028(id, 0);
            func_L00_0069DFB8(0x1D0000, id);
        }
        func_L00_0069DD58(4, 0x1D0000);
    }
    func_L00_0069DC48(saved);
}
