/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F88C8. */
#include "pal/menu_transfer.h"

typedef struct {
    u8 bytes[8];
} PalTransformDescriptor;

typedef struct {
    s32 first;
    s32 second;
} PalTransformKey;

extern const PalTransformDescriptor D_L00_004AFDD0;
extern s32 func_L00_00543E78(s32 *output);
extern s32 func_L00_00544940(void **output);
extern s32 func_L00_00532CD0(PalRecordObject **object);
extern s32 func_L00_00532DA0(void *object, s32 (*read)(void **), s32 kind);
extern s32 func_L00_00532AA8(Request *request, PalRecordObject *object, PalTransformDescriptor *descriptor, s32 flags);
extern s32 func_L00_00532B38(Request *request, void *output, s32 *written, s32 capacity,
                             const void *input, s32 length, Request *argument, s32 mode);
extern s32 func_L00_00532C18(Request *request, void *output, s32 *written, s32 capacity, Request *argument, s32 mode);

s32 func_L00_005346D8(const void *input, s32 length, s32 first, s32 second, u8 *output, u32 capacity, u32 *written)
{
    PalTransformDescriptor descriptor = D_L00_004AFDD0;
    PalTransformKey key;
    s32 initialSize;
    s32 finalSize;
    Request *request = NULL;
    PalRecordObject *object = NULL;
    s32 status;

    do {
        status = -1;
        if (length != 0x80) {
            break;
        }
        if (capacity < 0x80) {
            break;
        }
        key.second = second;
        key.first = first;
        status = func_003FD478(&request);
        if (status != 0) {
            break;
        }
        status = func_003FD588((s32)request, func_L00_00543E78, 0);
        if (status != 0) {
            break;
        }
        status = func_L00_00532CD0(&object);
        if (status != 0) {
            break;
        }
        status = func_L00_00532DA0(object, func_L00_00544940, (s32)&key);
        if (status != 0) {
            break;
        }
        status = func_L00_00532AA8(request, object, &descriptor, 0);
        if (status != 0) {
            break;
        }
        status = func_L00_00532B38(request, output, &initialSize, capacity, input, 0x80, NULL, 0);
        if (status != 0) {
            break;
        }
        status = func_L00_00532C18(request, output + initialSize, &finalSize, capacity - initialSize, NULL, 0);
        if (status != 0) {
            break;
        }
        *written = initialSize + finalSize;
    } while (0);
    if (status != 0) {
        status = -1;
    }
    func_003FD538(&request);
    func_003FF788(&object);
    return status;
}
