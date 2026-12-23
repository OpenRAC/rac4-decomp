/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

/* Type tag of the algorithm objects: its address is what func_L39_004F5D60 compares against. The body calls the first method of the object's method table (+0xC).
 * Parameter arg0 is the object. */
void func_L00_00552E78(void *obj) {
    (**(void (***)(void *))((u8 *)obj + 0xC))(obj);
}
