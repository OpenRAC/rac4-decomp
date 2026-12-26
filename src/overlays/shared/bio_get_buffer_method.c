#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Type1 Type1;

extern Type1 bio_buffer_filter_method;

/* Returns the address of this level's `bio_buffer_filter_method` block. */
Type1 *bio_get_buffer_method(void)
{
    return &bio_buffer_filter_method;
}
