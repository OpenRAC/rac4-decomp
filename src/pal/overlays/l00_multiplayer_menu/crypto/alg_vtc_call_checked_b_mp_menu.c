/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_0050C6D8, func_L39_005075D0. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Connection Connection;

typedef struct {
    s32 (*get_output_size)(s32 *, s32, s32);
    s32 (*convert)(void *, s32, s32, s32, Connection *, s32, s32);
    char _p8[0x10];
    s32 (*prepare)(void **);
} Operations;

struct Connection {
    char _p0[0xC];
    Operations *operations;
};

typedef struct {
    char _p0[8];
    s32 f8;
    char _pC[4];
    void *buffer;
} Object;

extern s32 buffer_record_resize(void **, s32);
extern s32 crypto_error_to_status(s32);

typedef struct {
    u8 pad00[0xC];
    s32 (*dispatch)(void *, s32, s32, s32, s32);
} MenuTransferDispatchMethods;

typedef struct {
    u8 pad00[0x10];
    MenuTransferDispatchMethods *methods;
    u8 pad14[0xC];
    void *state;
} MenuTransferDispatch;

/* Calls the method at offset 0xC of the object table with its context; turns a failure into a
   status. */
s32 alg_vtc_call_checked_b_mp_menu(MenuTransferDispatch *dispatch, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 status = dispatch->methods->dispatch(dispatch->state, arg1, arg2, arg3, arg5);
    if (status != 0) {
        return crypto_error_to_status(status);
    }
    return status;
}

/* Asks the method table for the output size, resizes the object buffer, runs the optional
   prepare step and converts the input. Returns 0 or an error status. */
s32 alg_object_size_and_convert(Object *object, s32 arg1, s32 arg2, Connection *connection, s32 arg4, s32 arg5)
{
    s32 size;
    s32 result;

    result = connection->operations->get_output_size(&size, arg1, object->f8);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    result = buffer_record_resize(&object->buffer, size);
    if (result != 0) {
        return result;
    }
    if (connection->operations->prepare != NULL) {
        result = connection->operations->prepare(&object->buffer);
        if (result != 0) {
            return crypto_error_to_status(result);
        }
    }
    result = connection->operations->convert(object->buffer, arg1, object->f8, arg2, connection, arg4, arg5);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return result;
}
