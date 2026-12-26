#include "common.h"
#include "names/level_00.h"

typedef struct Type1 Type1;

extern Type1 bio_buffer_filter_method;

/* Returns the address of this level's `bio_buffer_filter_method` block. */
Type1 *func_L00_00515CD8(void)
{
    return &bio_buffer_filter_method;
}
