#include "common.h"

typedef struct { u8 pad[0x28]; } S;
extern S D_00498F28[];

/* Return the SSLv2 cipher at preference index or null outside the table. */
S *func_L00_004FDA18(u32 index) {
    if (index >= 8) {
        return 0;
    }
    return &D_00498F28[7 - index];
}
