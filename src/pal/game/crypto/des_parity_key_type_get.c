/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char des_parity_key_type[];

s32 des_parity_key_type_get(PalMethodBuffer *object)
{
    object->data = des_parity_key_type;
    return 1;
}
