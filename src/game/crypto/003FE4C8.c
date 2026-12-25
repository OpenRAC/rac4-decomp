#include "common.h"
typedef struct {
    u8 pad[8];
    void (*f8)(void *);
} Obj003FE4C8;

// Calls the handler stored in the object, passing the object.
void func_003FE4C8(Obj003FE4C8 *obj) {
    obj->f8(obj);
}
