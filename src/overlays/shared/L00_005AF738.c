/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern f32 D_00222190;
extern f32 D_0023C6F0[];

extern void func_004E7990(s32, u64, s32);
extern void func_00448C68(s32);
extern void func_L00_0065B218(void);
extern void func_00449BF8(s32, s32, s32, s32);
extern s32 func_00448A68(s32);
extern void func_L00_005AEA40(s32);
extern void func_L00_0061E2A0(void);
extern void func_00496A78(s32);
extern void func_L00_0061E2D8(void);
extern void func_00448D98(void);
extern void hud_moby_draw(void);
extern void func_004E7830(s32);
extern void moby_patch_gifs(void);
extern void func_00454338(void);
extern void func_L00_005AB748(void);

/* Clamps D_00222190 to 1 and passes it times 128 to func_00449BF8 when above 0.001, runs the per-player calls for each of *`hero_count_ptr` players, then the closing sequence with index 4. */
void func_L00_005AF738(void)
{
    s32 i;

    func_004E7990(0x47, 0x33001, 0);
    func_00448C68(0);
    func_L00_0065B218();
    if (D_00222190 > 0.001f) {
        D_00222190 = D_00222190 < 1.0f ? D_00222190 : 1.0f;
        func_00449BF8(0, 0, 0, (s32)(D_00222190 * 128.0f));
    }
    D_0023C6F0[0] = 0.62f;
    for (i = 0; i < *hero_count_ptr; i++) {
        func_L00_005AEA40(func_00448A68(i));
        func_L00_0061E2A0();
        func_00496A78(i);
        func_L00_0061E2D8();
    }
    func_00448D98();
    hud_moby_draw();
    func_004E7830(0x10);
    moby_patch_gifs();
    func_004E7990(0x47, 0x33001, 0);
    func_00448C68(0);
    func_00454338();
    func_L00_005AB748();
    func_L00_005AEA40(0);
    func_L00_0061E2A0();
    func_00496A78(4);
    func_L00_0061E2D8();
    func_00448D98();
}
