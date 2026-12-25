#include "common.h"

/* Returns the colour of kind 1 to 5, or 0. */
u32 func_00498BC0(s32 kind)
{
    switch (kind) {
    case 1:
        return 0x80AB7D00;
    case 2:
        return 0x807B00C9;
    case 3:
        return 0x80518012;
    case 4:
        return 0x80144090;
    case 5:
        return 0x80444444;
    }
    return 0;
}
