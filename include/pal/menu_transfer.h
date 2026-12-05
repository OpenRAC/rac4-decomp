#ifndef RAC4_PAL_MENU_TRANSFER_H
#define RAC4_PAL_MENU_TRANSFER_H

#include "common.h"

typedef struct Request Request;

s32 func_003F7090(Request *request, void *buffer, u32 position, u32 count);
s32 func_003F7118(Request *request);

s32 func_L00_0050D6F8(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0050DE30(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0055AC70(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0050D760(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0050DE98(Request *request, void *buffer, u32 position, u32 count);
s32 func_L00_0055ACD8(Request *request, void *buffer, u32 position, u32 count);

#endif
