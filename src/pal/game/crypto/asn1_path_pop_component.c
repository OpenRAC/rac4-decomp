/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050D780. */
#include "common.h"
#include "names/pal/game.h"

extern s32 lib_strlen(char *);
extern char *mem_move_checked(char *, char *, s32);
extern void lib_free(void *);

/* Removes the first component of a dotted path in place; frees the string and clears the pointer
   when there is only one. */
void asn1_path_pop_component(char **path) {
    char *p;
    s32 i;
    s32 rest_size;

    p = *path;
    if (p == 0)
        return;
    for (i = 0; (*path)[i] != '.' && (*path)[i] != 0; i++)
        ;
    if ((*path)[i] == 0) {
        lib_free(*path);
        *path = 0;
    } else {
        rest_size = lib_strlen(*path + i + 1) + 1;
        mem_move_checked(*path, *path + i + 1, rest_size);
    }
}
