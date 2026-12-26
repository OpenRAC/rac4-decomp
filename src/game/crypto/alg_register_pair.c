/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { s32 a; s32 b; } EntryPair;
s32 crypto_pool_alloc(s32, EntryPair **, s32);
s32 entry_list_append(s32, s32, EntryPair *);
extern char alg_buffer_entry_type[];
/* Allocates a two-word record holding first and second from the context and lists it under `alg_buffer_entry_type`. */
s32 alg_register_pair(s32 context, s32 first, s32 second) {
    EntryPair *record;
    s32 status;
    status = crypto_pool_alloc(context, &record, 8);
    if (status == 0) {
        record->a = first;
        record->b = second;
        status = entry_list_append(context, (s32)alg_buffer_entry_type, record);
    }
    return status;
}
