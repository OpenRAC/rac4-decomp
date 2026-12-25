/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Callback Callback;
struct Callback {
    u8 pad00[0xC];
    void (**table)(Callback *);
};

/* Calls the first entry of the object method table with the object. */
void func_L00_00543E28(Callback *self)
{
    self->table[0](self);
}
