/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F88C8. */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"

typedef struct {
    u8 bytes[8];
} PalTransformDescriptor;

typedef struct {
    s32 first;
    s32 second;
} PalTransformKey;

extern const PalTransformDescriptor D_L00_004B0FF0;
extern s32 func_L00_00544378(s32 *output);
extern s32 func_L00_00544E40(void **output);
extern s32 func_L00_005331D0(PalRecordObject **object);
extern s32 func_L00_005332A0(void *object, s32 (*read)(void **), s32 kind);
extern s32 func_L00_00532FA8(Request *request, PalRecordObject *object, PalTransformDescriptor *descriptor, s32 flags);
extern s32 func_L00_00533038(Request *request, void *output, s32 *written, s32 capacity,
                             const void *input, s32 length, Request *argument, s32 mode);
extern s32 func_L00_00533118(Request *request, void *output, s32 *written, s32 capacity, Request *argument, s32 mode);

s32 func_L00_00565460(const void *input, s32 length, s32 first, s32 second, u8 *output, u32 capacity, u32 *written)
{
    PalTransformDescriptor descriptor = D_L00_004B0FF0;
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
        status = crypto_handle_new(&request);
        if (status != 0) {
            break;
        }
        status = crypto_handle_generate_and_set((s32)request, func_L00_00544378, 0);
        if (status != 0) {
            break;
        }
        status = func_L00_005331D0(&object);
        if (status != 0) {
            break;
        }
        status = func_L00_005332A0(object, func_L00_00544E40, (s32)&key);
        if (status != 0) {
            break;
        }
        status = func_L00_00532FA8(request, object, &descriptor, 0);
        if (status != 0) {
            break;
        }
        status = func_L00_00533038(request, output, &initialSize, capacity, input, 0x80, NULL, 0);
        if (status != 0) {
            break;
        }
        status = func_L00_00533118(request, output + initialSize, &finalSize, capacity - initialSize, NULL, 0);
        if (status != 0) {
            break;
        }
        *written = initialSize + finalSize;
    } while (0);
    if (status != 0) {
        status = -1;
    }
    crypto_handle_free(&request);
    crypto_obj_free(&object);
    return status;
}
