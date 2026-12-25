/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
typedef struct { s32 a; s32 b; } S;
s32 crypto_pool_alloc(s32, S **, s32);
void entry_list_append(s32, s32, S *);
extern char D_003CCEE0[];
/* Allocates a two-word record holding first and second from the context and lists it under D_003CCEE0. */
void alg_register_pair(s32 context, s32 first, s32 second) {
    S *record;
    if (crypto_pool_alloc(context, &record, 8) == 0) {
        record->a = first;
        record->b = second;
        entry_list_append(context, (s32)D_003CCEE0, record);
    }
}
