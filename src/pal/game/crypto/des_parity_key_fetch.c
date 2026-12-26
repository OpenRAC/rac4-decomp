/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"
#include "names/pal/game.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char D_003CCED0[];
extern s32 alg_fetch_or_make_entry(void *, PalMethodBuffer *, const char *);
extern s32 des_check_key_parity_status(void *);

/* Fetches or makes the entry for the DES key info type in `context` and, when that works, returns
   the key parity check of its data. */
s32 des_parity_key_fetch(PalMethodBuffer *entry, void *context)
{
    s32 status = alg_fetch_or_make_entry(context, entry, D_003CCED0);
    if (status == 0) {
        return des_check_key_parity_status(entry->data);
    }
    return status;
}
