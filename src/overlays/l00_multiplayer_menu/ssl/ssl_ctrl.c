#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C3E28 (src/levels/39_multiplayer_menu/L39_004C3E28.c, GPL-3.0), the same code in both games. */

typedef struct Type1 Type1;
typedef struct {
    char _p0[0x30];
    s64 (*ctrl)(Type1 *, s32, s64, s32);
} V_004C3E28;
struct Type1 {
    char _p0[0x8];
    V_004C3E28 *method;
    char _pC[0x58 - 0xC];
    s32 read_ahead;
    char _p5C[0xE0 - 0x5C];
    s32 fE0;
    char _pE4[0xFC - 0xE4];
    s32 fFC;
    s64 options;
    char _p108[0x110 - 0x108];
    s32 f110;
    s32 f114;
    s64 f118;
    s64 f120;
};
/* Handles generic connection control commands (read-ahead, options, mode, buffer size limits)
   and passes the rest to the method. */
s64 SSL_ctrl(Type1 *ssl, s32 cmd, s64 larg, s32 parg) {
    s64 ret;
    switch (cmd) {
    case 0x28:
        return ssl->read_ahead;
    case 0x29:
        ret = ssl->read_ahead;
        ssl->read_ahead = larg;
        return ret;
    case 0x2E:
        ret = 0;
        if (parg == 100 || parg == 101) {
            ssl->f118 = larg;
            ret = 1;
        }
        if (parg == 102 || parg == 100) {
            ssl->f120 = larg;
            ret = 1;
        }
        return ret;
    case 0x2F:
        ret = 0x19000;
        if (parg == 101) {
            if (ssl->f118 != 0) {
                ret = ssl->f118;
            }
        } else if (parg == 102) {
            if (ssl->f120 != 0) {
                ret = ssl->f120;
            }
        } else {
            ret = 0;
        }
        return ret;
    case 0x20:
        return ssl->options |= larg;
    case 0x33:
        return ssl->f110;
    case 0x32:
        ret = ssl->f110;
        ssl->f110 = larg;
        return ret;
    case 0x36:
        return ssl->f114;
    case 0x35:
        ret = ssl->f114;
        ssl->f114 = larg;
        return ret;
    case 0x34:
        ret = ssl->fE0;
        ssl->fE0 = larg;
        return ret;
    case 0x37:
        return ssl->fFC;
    default:
        return ssl->method->ctrl(ssl, cmd, larg, parg);
    }
}
