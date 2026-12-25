#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad[0x1C];
} Type1;

extern s32 func_0011D9A8(void *p, const char *fmt, ...);
extern void mp_lobby_host_time_stamp(void);
extern const char D_L00_00220B60[];
extern Type1 D_L00_003B1738[];
extern s32 D_L00_003F41B8[];

/* Reads up to five numbers, 9 characters apart from offset 0x1B of the message, into each lobby
   slot and D_003F41B8, stamps the host time, and returns 2. */
s32 func_L00_007105E0(s32 unused, u8 *message) {
    s32 var_s1;
    s32 var_s4;
    s32 buf;
    s32 offset = 0;

    var_s1 = 0;
    var_s4 = 1;
    mp_lobby_host_time_stamp();
    for (; var_s4 != 0 && var_s1 < 5; var_s1++) {
        if (func_0011D9A8(message + 0x1B + offset, D_L00_00220B60, &buf) == 1) {
            offset += 9;
            D_L00_003B1738[var_s1].fC = buf;
            D_L00_003F41B8[var_s1] = buf;
        } else {
            var_s4 = 0;
        }
    }
    return 2;
}
