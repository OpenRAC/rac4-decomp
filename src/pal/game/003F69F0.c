#include "common.h"
#include "pal/menu_transfer.h"

/* Uses the same request lifetime as the resident wrapper, func_003F7118. */
extern s32 func_003FF440(Request *, void *, s32 *, s32, Request *, s32);

s32 func_003F69F0__pal(Request *request)
{
    s32 status;

    do {
        s32 output[4];
        s32 written;

        status = func_003FF440(request, output, &written, 0, NULL, 0);
    } while (0);
    func_003FD538(&request);
    return status;
}
