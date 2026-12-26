/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_00500BC8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


extern void crypto_free(void *p);

typedef struct S_00500B50 { s32 a0, a4, a8, aC, a10; } S_00500B50;

typedef struct DirectoryLookup {
    void *f0;
    s32 count;
    void **names;
    void *values;
} DirectoryLookup;
struct S_004DB110_00500EC8;
extern void buf_mem_free(struct S_004DB110_00500EC8 *);

/* Frees a directory lookup's data: each directory name, both arrays, the buffer and the struct. */
void free_dir(void *lookup) {
    DirectoryLookup *dir_data = ((DirectoryLookup **)lookup)[3];
    s32 i;

    for (i = 0; i < dir_data->count; i++) {
        if (dir_data->names[i] != 0) {
            crypto_free(dir_data->names[i]);
        }
    }
    if (dir_data->names != 0) {
        crypto_free(dir_data->names);
    }
    if (dir_data->values != 0) {
        crypto_free(dir_data->values);
    }
    if (dir_data->f0 != 0) {
        buf_mem_free(dir_data->f0);
    }
    crypto_free(dir_data);
}
