/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    u8 pad0[0x28];
    struct Type1 *f28;
    struct Type1 *f2C;
    u8 pad30[0x94];
    struct Type1 *fC4;
    struct Type1 *fC8;
} Type1;
extern void ssl_session_list_remove(Type1 *, Type1 *);

/* Insert the node at the head of the list. */
void func_L00_00507CE0(Type1 *arg0, Type1 *arg1)
{
    Type1 *first;
    if (arg1->fC8 && arg1->fC4)
        ssl_session_list_remove(arg0, arg1);
    first = arg0->f28;
    if (first == NULL) {
        arg0->f28 = arg1;
        arg0->f2C = arg1;
        arg1->fC4 = (Type1 *)&arg0->f28;
        arg1->fC8 = (Type1 *)&arg0->f2C;
    } else {
        arg1->fC8 = first;
        first->fC4 = arg1;
        arg1->fC4 = (Type1 *)&arg0->f28;
        arg0->f28 = arg1;
    }
}
