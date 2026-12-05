#include "pal/moby_color_vars.h"

extern u8 D_L07_0039D2A0[];
void *D_L07_00220EE4 = D_L07_0039D2A0;
u32 D_L07_00220EE8 = 0x7F804020;
u32 D_L07_00220EEC = 0x00804020;

extern f32 D_L07_0039D300[];
extern f32 D_L07_0039D318[];
extern f32 D_L07_0039D330[];
extern void func_L01_00516098(u8 *moby);

/* Fill class 0x26B5 pvar slots once, then run the shared moby handler. */
void func_L07_004069F8(u8 *moby) {
    PalMobyColorVars *vars = *(PalMobyColorVars **)(moby + 0xAC);

    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        pal_init_moby_color_vars(vars, D_L07_0039D300, D_L07_0039D318, 0,
            &D_L07_00220EE4, &D_L07_00220EE8, &D_L07_00220EEC, D_L07_0039D330);
    }
    func_L01_00516098(moby);
}
