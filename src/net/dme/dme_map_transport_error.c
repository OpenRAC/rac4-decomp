/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Translates a result of the lower transport layer into a DME error code; unknown codes give
   0x1E. */
s32 dme_map_transport_error(s32 transport_result)
{
    s32 error;

    switch ((u32)transport_result) {
    case 0x0:
        error = 0x0;
        break;
    case 0x2:
        error = 0x17;
        break;
    case 0x3:
        error = 0xA;
        break;
    case 0x4:
    case 0xC350:
    case 0xC351:
    case 0xC353:
    case 0xC355:
    case 0xC356:
        error = 0x23;
        break;
    case 0x5:
        error = 0x11;
        break;
    case 0x64:
        error = 0x16;
        break;
    case 0xC357:
        error = 0x19;
        break;
    case 0xC358:
        error = 0xE;
        break;
    case 0xCB25:
        error = 0xE;
        break;
    case 0xC359:
        error = 0x2E;
        break;
    case 0xC35A:
        error = 0xC;
        break;
    case 0xC35B:
        error = 0x2C;
        break;
    case 0xC35C:
        error = 0x2D;
        break;
    case 0xCB23:
        error = 0xF;
        break;
    case 0xCB24:
        error = 0x3;
        break;
    case 0xCB26:
    case 0xCB27:
    case 0xCB2B:
        error = 0xD;
        break;
    case 0xCB28:
        error = 0x22;
        break;
    case 0xCB29:
        error = 0x1A;
        break;
    case 0xCB2A:
    case 0xCB2C:
        error = 0x25;
        break;
    case 0xCB2D:
        error = 0x10;
        break;
    case 0xCB2E:
        error = 0x2;
        break;
    case 0xCB2F:
        error = 0x2B;
        break;
    case 0xCB30:
    case 0xCB31:
        error = 0x20;
        break;
    case 0xCB21:
    case 0xCB22:
    default:
        error = 0x1E;
        break;
    }
    return error;
}
