/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_packet.h"

typedef s32 (*MenuRecordCallback)(s32, s32, s32, s32, s32, s32);

extern void *(*D_004A19AC)(void);
extern MenuRecordCallback D_004A19BC;
extern void *func_L00_00541CD0(void *handle);

void *func_L00_005267A8(void)
{
    return func_L00_00541CD0(D_004A19AC());
}

void func_L00_00526FF8(MenuRecordCallback callback)
{
    D_004A19BC = callback;
}

u32 func_L00_00528AC8(PalMenuPacketContext *packet)
{
    return packet->fB8.words[0];
}
