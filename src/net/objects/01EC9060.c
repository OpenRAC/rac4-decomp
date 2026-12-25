/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x128];
    s32 f128;
};

s32 dme_connection_at(u32);
void func_01EC8FF0(s32);
extern Type1 *net_object_context;
extern s32 net_client_records[];

/* Frees the client records for each of the four connections and clears the word at +0x128. */
void func_01EC9060(void) {
    u32 index;
    u32 i;

    if (net_client_records[0] != 0) {
        i = 0;
        do {
            index = i;
            i += 1;
            func_01EC8FF0(dme_connection_at(index));
        } while (i < 4U);
    }
    if (net_object_context != NULL) {
        net_object_context->f128 = 0;
    }
}
