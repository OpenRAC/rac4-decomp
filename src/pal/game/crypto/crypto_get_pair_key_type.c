/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char crypto_pair_key_type[];

s32 crypto_get_pair_key_type(PalMethodBuffer *object)
{
    object->data = crypto_pair_key_type;
    return 1;
}
