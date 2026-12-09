#include "pal/menu_transfer.h"

/* Uses the same request lifetime as the resident wrapper, func_003F7118. */
extern void func_L00_00531218(Request **);
extern s32 func_L00_00532EF0(Request *, void *, s32 *, s32, Request *, s32);

s32 func_L00_0055C550(Request *request)
{
    s32 status;

    do {
        s32 output[4];
        s32 written;

        status = func_L00_00532EF0(request, output, &written, 0, NULL, 0);
    } while (0);
    func_L00_00531218(&request);
    return status;
}
