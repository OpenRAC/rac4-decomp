/* PAL SCES_532.85 near miss.
 * SIZE 204/216. A redundant byte mask and two nops before division are absent, and the table and index use exchanged registers.
 * Reproduce: python3 tools/check_func.py --version pal func_L07_00542D30 nonmatching/pal/l07_valix_lighthouse/func_L07_00542D30.c --diff
 */
#include "common.h"

extern u8 D_00267FD0[];
extern void *D_00267480[];
extern void func_004740D0(u8 *moby, s32 index, f32 frame);
extern void func_L00_00521468(u8 *moby);

/* Reject id -1. Scale the current anim, swap in the byte-table anim, scale again. */
void func_L07_00542D30(u8 *moby, s32 id) {
    void *anim;
    f32 scale;
    u8 kind;
    s16 index;

    if (id == -1) {
        return;
    }
    func_004740D0(moby, 0, 0.0f);
    anim = *(void **)(moby + 0x24);
    scale = *(f32 *)(moby + 0x70) / *(f32 *)((u8 *)anim + 0x24);
    *(s16 *)(moby + 0xBC) = (s16)id;
    index = (s16)id;
    *(f32 *)(moby + 0x70) = scale;
    kind = D_00267FD0[index];
    moby[0x22] = kind;
    anim = D_00267480[kind];
    *(void **)(moby + 0x24) = anim;
    scale = scale * *(f32 *)((u8 *)anim + 0x24);
    moby[0x56] = 0xFF;
    *(f32 *)(moby + 0x70) = scale;
    *(void **)(moby + 0x98) = *(void **)((u8 *)anim + 0x10);
    func_004740D0(moby, 0, 0.0f);
    func_L00_00521468(moby);
}
