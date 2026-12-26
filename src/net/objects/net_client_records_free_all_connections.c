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
void net_client_records_free_all(s32);
extern Type1 *net_object_context;
extern s32 net_client_records[];

/* Frees the client records for each of the four connections and clears the word at +0x128. */
void net_client_records_free_all_connections(void) {
    u32 index;
    u32 i;

    if (net_client_records[0] != 0) {
        i = 0;
        do {
            index = i;
            i += 1;
            net_client_records_free_all(dme_connection_at(index));
        } while (i < 4U);
    }
    if (net_object_context != NULL) {
        net_object_context->f128 = 0;
    }
}
