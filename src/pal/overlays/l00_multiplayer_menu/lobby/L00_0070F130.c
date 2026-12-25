#include "common.h"

typedef struct { char c[8]; } B8;
extern s32 D_003F3D70[];
extern B8 D_00220B48[];
extern void func_L00_0070D8B0();
/* Build a request on the stack and pass it on. */
void func_L00_0070F130(s32 target_id) {
    struct { s32 f0; s32 f4; s32 f8; char pad[0xF]; B8 s; char rest[0x1A0 - 0x2B]; } request;
    request.f0 = D_003F3D70[0];
    request.f4 = 1;
    request.f8 = target_id;
    request.s = D_00220B48[0];
    func_L00_0070D8B0(&request);
}
