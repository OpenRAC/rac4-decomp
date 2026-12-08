/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "network_diagnostic.h"
#include "network_registration.h"

typedef struct Obj Obj;

Obj *func_01F039BC(s32, s32 *, Obj **);
extern s32 D_0019DF78[];

void func_01F03B10(void *self, s32 key, s32 entries)
{
    NetworkRegistrantC4 *object = self;

    object->registry = (NetworkRegistry *)func_01F039BC((s32)object, (s32 *)key, (Obj **)entries);
    if (object->registry == NULL) {
        func_01F0C090((char *)D_0019DF78, 0x8D);
    }
    func_01EFEF40(object->registry, object);
}
