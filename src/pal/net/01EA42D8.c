/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_01EA42D8__pal(s32 status)
{
    s32 result;

    switch ((u32)status) {
    case 0x0:
        result = 0x0;
        break;
    case 0x2:
        result = 0x17;
        break;
    case 0x3:
        result = 0xA;
        break;
    case 0x4:
    case 0xC350:
    case 0xC351:
    case 0xC353:
    case 0xC355:
    case 0xC356:
        result = 0x23;
        break;
    case 0x5:
        result = 0x11;
        break;
    case 0x64:
        result = 0x16;
        break;
    case 0xC357:
        result = 0x19;
        break;
    case 0xC358:
        result = 0xE;
        break;
    case 0xCB25:
        result = 0xE;
        break;
    case 0xC359:
        result = 0x2E;
        break;
    case 0xC35A:
        result = 0xC;
        break;
    case 0xC35B:
        result = 0x2C;
        break;
    case 0xC35C:
        result = 0x2D;
        break;
    case 0xCB23:
        result = 0xF;
        break;
    case 0xCB24:
        result = 0x3;
        break;
    case 0xCB26:
    case 0xCB27:
    case 0xCB2B:
        result = 0xD;
        break;
    case 0xCB28:
        result = 0x22;
        break;
    case 0xCB29:
        result = 0x1A;
        break;
    case 0xCB2A:
    case 0xCB2C:
        result = 0x25;
        break;
    case 0xCB2D:
        result = 0x10;
        break;
    case 0xCB2E:
        result = 0x2;
        break;
    case 0xCB2F:
        result = 0x2B;
        break;
    case 0xCB30:
    case 0xCB31:
        result = 0x20;
        break;
    case 0xCB21:
    case 0xCB22:
    default:
        result = 0x1E;
        break;
    }
    return result;
}
