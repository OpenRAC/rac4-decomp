#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Type1 Type1;

extern Type1 x509_hash_dir_lookup_method;

/* Returns the address of this level's `x509_hash_dir_lookup_method` block. */
Type1 *x509_hash_dir_lookup(void)
{
    return &x509_hash_dir_lookup_method;
}
