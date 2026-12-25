/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_0050C6D8, func_L39_005075D0. */
#include "common.h"
#include "names/pal/game.h"

typedef struct Connection Connection;

typedef struct {
    s32 (*f0)(s32 *, s32, s32);
    s32 (*f4)(void *, s32, s32, s32, Connection *, s32, s32);
    char _p8[0x10];
    s32 (*f18)(void **);
} Operations;

struct Connection {
    char _p0[0xC];
    Operations *fC;
};

typedef struct {
    char _p0[8];
    s32 f8;
    char _pC[4];
    void *f10;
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
s32 func_L00_00548A30(MenuTransferDispatch *dispatch, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 status = dispatch->methods->dispatch(dispatch->state, arg1, arg2, arg3, arg5);
    if (status != 0) {
        return crypto_error_to_status(status);
    }
    return status;
}

/* Asks the method table for the output size, resizes the object buffer, runs the optional
   prepare step and converts the input. Returns 0 or an error status. */
s32 func_L00_00548A78(Object *object, s32 arg1, s32 arg2, Connection *connection, s32 arg4, s32 arg5)
{
    s32 size;
    s32 result;

    result = connection->fC->f0(&size, arg1, object->f8);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    result = buffer_record_resize(&object->f10, size);
    if (result != 0) {
        return result;
    }
    if (connection->fC->f18 != NULL) {
        result = connection->fC->f18(&object->f10);
        if (result != 0) {
            return crypto_error_to_status(result);
        }
    }
    result = connection->fC->f4(object->f10, arg1, object->f8, arg2, connection, arg4, arg5);
    if (result != 0) {
        return crypto_error_to_status(result);
    }
    return result;
}
