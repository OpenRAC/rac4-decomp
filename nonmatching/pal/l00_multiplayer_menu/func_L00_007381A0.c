/* cflags: -G16 */
/* PAL SCES_532.85 near miss.
 * SIZE 152/144. The word and halfword loads use different argument registers and add a move and mask at the call.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007381A0 nonmatching/pal/l00_multiplayer_menu/func_L00_007381A0.c --diff
 */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Rec;

extern char D_001718B0[];
extern char D_002210E8[];
extern char D_002210F0[];
extern char D_004BC638[];
extern void func_001579F0(s32, u32, u32);
extern void func_0045FCB0(s32, s32, s32);

Rec D_002233A8 = {0, 0, 0};
s32 D_002233B4 = 0;

/* Once, record the netgui paths, then hand the BOPT buffer to both callees. */
void func_L00_007381A0(void) {
    char local[0x20];
    Rec tmp;
    char *opt;

    if (D_002233B4 == 0) {
        tmp.a = (s32)D_001718B0;
        tmp.b = (s32)local;
        tmp.c = (s32)D_002210E8;
        D_002233B4 = 1;
        D_002233A8 = tmp;
    }
    opt = D_002210F0;
    *(u32 *)local = *(u32 *)opt;
    *(u16 *)(local + 4) = *(u16 *)(opt + 4);
    func_001579F0((s32)(local + 5), *(u32 *)local, *(u16 *)(local + 4));
    func_0045FCB0((s32)D_004BC638, 3, (s32)&D_002233A8);
}
