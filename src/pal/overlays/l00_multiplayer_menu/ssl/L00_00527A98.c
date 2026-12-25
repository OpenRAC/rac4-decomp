/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing -fno-thread-jumps -fno-cse-skip-blocks */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
} Type1;

extern Type1 *func_L00_004F80E0(void *);
extern s32 ssl_dispatch_signature_type(void *);

/* Classify the supplied or looked-up object descriptor. */
s32 func_L00_00527A98(void *object, Type1 *descriptor)
{
    s32 result = -1;

    if (descriptor == NULL)
        descriptor = func_L00_004F80E0(object);
    if (descriptor != NULL) {
        if (descriptor->f0 == 6)
            result = 0;
        else if (descriptor->f0 == 0x74)
            result = 2;
        else if (descriptor->f0 == 0x1C) {
            if (object == NULL)
                result = 4;
            else {
                s32 type = ssl_dispatch_signature_type(object);

                if (type == 6)
                    result = 3;
                else {
                    result = -1;
                    if (type == 0x74)
                        result = 4;
                }
            }
        } else {
            result = -1;
        }
    }
    return result;
}
