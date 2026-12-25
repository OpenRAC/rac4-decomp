#include "common.h"

typedef struct {
    u8 pad0[0x550];
    u8 f550;
    u8 f551;
} Session;

extern Session *D_0021DDCC;
extern u8 D_001EF111[16];
extern u8 D_001F0251[16];

/* Whether the byte for the session's side is clear; never while the session is blocked. */
s32 func_004A1DE0(void) {
    if (D_0021DDCC->f551 == 0) {
        if (D_0021DDCC->f550 != 0) {
            return D_001EF111[0] == 0;
        }
        return D_001F0251[0] == 0;
    }
    return 0;
}
