/* cflags: @ee296 -O2 -G0 */
#include "menu_record_memory.h"
#include "names/game.h"

extern void _sce_dnas_free(void *);

/* Frees a library heap block; null is ignored. */
void lib_free(void *buffer)
{
    if (buffer != NULL) {
        _sce_dnas_free(buffer);
    }
}
