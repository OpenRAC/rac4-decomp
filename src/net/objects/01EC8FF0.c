/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/resident_data.h"

typedef struct Type1 {
    u8 pad0[0x128];
    s32 f128;
} Type1;

void func_01EC8FB8(s32, s32);
extern Type1 *net_object_context;
extern s32 net_client_records[];

/* Frees all 256 client records and clears the manager's word at +0x128. */
void func_01EC8FF0(s32 connection)
{
    s32 i;

    if (connection != 0 && net_client_records[0] != 0) {
        for (i = 0; i < 0x100; i++) {
            func_01EC8FB8(connection, i);
        }
    }
    if (net_object_context != NULL) {
        net_object_context->f128 = 0;
    }
}
