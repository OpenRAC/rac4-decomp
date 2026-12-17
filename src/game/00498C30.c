#include "common.h"

/* Returns the colour of kind 0 to 4, or 0. */
u32 func_00498C30(s32 kind)
{
    switch (kind) {
    case 0:
        return 0x80780A00;
    case 1:
        return 0x80518012;
    case 2:
        return 0x80AB7D00;
    case 3:
        return 0x80144090;
    case 4:
        return 0x80444444;
    }
    return 0;
}
