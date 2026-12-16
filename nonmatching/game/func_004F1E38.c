/* Not matching yet: COMPILE: needs volatile for the poll of D_00221EA8->fC (matched C may not use it), and tools/ps2eeas_nops.py then stops on the short loop ("GNU as pads this branch more than ps2eeas did"). (tools/check_func.py func_004F1E38 nonmatching/game/func_004F1E38.c --diff). Not part of the build. */
#include "common.h"
typedef struct Video { u8 pad[0xC]; s32 fC; } Video;
extern Video *D_00221EA8;
extern void func_004F0D68(void *);
extern void func_004F22C8(void *);
extern void func_004F1EA0(void *);
extern void func_004F1CA8(void *, s32);
void func_004F1E38(u8 *arg0)
{
    func_004F0D68(arg0 + 0x48);
    func_004F22C8(D_00221EA8);
    func_004F1EA0(arg0);
    while (((volatile s32 *)D_00221EA8)[3] != 0) {
    }
    func_004F1CA8(arg0, 3);
}
