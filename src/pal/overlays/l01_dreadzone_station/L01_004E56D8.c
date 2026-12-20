#include "common.h"

typedef struct {
    u8 pad00[0xAC];
    u8 *data;
} Object;

u8 *func_L01_004E56D8(Object *object)
{
    return object->data + 0x438;
}
