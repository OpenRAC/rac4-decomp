/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct Object Object;

typedef struct {
    void (*f0)(Object *object);
} Methods;

struct Object {
    char _p0[0xC];
    Methods *methods;
};

/* Calls the first method of an object's table on the object. */
void call_first_method(Object *object)
{
    object->methods->f0(object);
}
