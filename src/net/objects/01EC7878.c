/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x3C];
    s32 (*f3C)();
};

extern Type1 *net_callbacks;

/* Asks the game's hook about this session; returns its answer, or 0 without hooks. Probably
   whether security is in use. */
s32 func_01EC7878(s32 session_id) {
    s32 result;

    if (net_callbacks != NULL) {
        result = net_callbacks->f3C(session_id & 0x7FFFFFFF, 0xFFFF, 0, 0);
    } else {
        result = 0;
    }
    return result;
}
