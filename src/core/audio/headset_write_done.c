/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 f0; char _p4[0x1C]; s32 f20; } G;
typedef struct { char _p0[4]; s32 *f4; s32 f8; } Obj;
extern G *headset_rpc_buffer;
extern s32 headset_sema;
extern s32 func_00126BD0();
/* Completion callback of an asynchronous headset transfer: stores the byte count and reply
   status in the pending record and signals the headset semaphore. */
void headset_write_done(Obj *pending) {
    *pending->f4 = headset_rpc_buffer->f20;
    pending->f8 = headset_rpc_buffer->f0;
    func_00126BD0(headset_sema);
}
