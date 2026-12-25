#include "common.h"
#include "names/pal/levels.h"

// Maps a code from 0 to 100 to the code it stands for; 41 and unknown codes give -1.
s32 tls1_alert_code(u32 arg0)
{
    switch (arg0) {
    case 0:
        return 0;
    case 10:
        return 10;
    case 20:
        return 20;
    case 21:
        return 21;
    case 22:
        return 22;
    case 30:
        return 30;
    case 40:
        return 40;
    case 41:
        return -1;
    case 42:
        return 42;
    case 43:
        return 43;
    case 44:
        return 44;
    case 45:
        return 45;
    case 46:
        return 46;
    case 47:
        return 47;
    case 48:
        return 48;
    case 49:
        return 49;
    case 50:
        return 50;
    case 51:
        return 51;
    case 60:
        return 60;
    case 70:
        return 70;
    case 71:
        return 71;
    case 80:
        return 80;
    case 90:
        return 90;
    case 100:
        return 100;
    }
    return -1;
}
