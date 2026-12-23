/* cflags: @ee296 -O2 -G0 */
#include "pal/l00_hash_table.h"

typedef struct {
    void *data;
    u32 length;
    void (*release)(void *);
} PalMethodBuffer;

extern char D_003CCED0[];
extern s32 func_00408490(void *, PalMethodBuffer *, const char *);
extern s32 func_00408608__pal(void *);

s32 func_003FFAC0__pal(PalMethodBuffer *object, void *source)
{
    s32 status = func_00408490(source, object, D_003CCED0);
    if (status == 0) {
        return func_00408608__pal(object->data);
    }
    return status;
}
