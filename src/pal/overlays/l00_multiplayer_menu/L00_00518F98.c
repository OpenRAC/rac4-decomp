/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad[0x1C];
    void *resource;
} MenuResourceOwner;

extern void *func_L00_0051F020(void);
extern void func_L00_0051F068(void *);

s32 func_L00_00518F98(MenuResourceOwner *object)
{
    void *resource = func_L00_0051F020();

    object->resource = resource;
    return resource == NULL ? 0x2715 : 0;
}

s32 func_L00_00518FD0(MenuResourceOwner *object)
{
    if (object->resource != NULL)
        func_L00_0051F068(object->resource);
    return 0;
}

static inline s32 validateResourceValue(s32 value)
{
    return value == 1 ? 0 : 0x2722;
}

s32 func_L00_00519000(void *object, s32 value)
{
    return validateResourceValue(value);
}

s32 func_L00_00519010__pal(void *object, s32 value)
{
    return validateResourceValue(value);
}
