/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 f0; char _p4[0x1C]; s32 f20; char _p24[0xC]; char f30[4]; } G;
typedef struct { void *f0; s32 *f4; s32 f8; } Obj;
extern G *headset_rpc_buffer;
extern s32 headset_sema;
extern s32 func_00126BD0();
extern void libc_memcpy(void *, void *, s32);
/* Completion callback of a headset read: copies the received bytes to the caller's buffer,
   stores the byte count and reply status, and signals the headset semaphore. */
void func_00152E58(Obj *pending) {
    libc_memcpy(pending->f0, headset_rpc_buffer->f30, headset_rpc_buffer->f20);
    *pending->f4 = headset_rpc_buffer->f20;
    pending->f8 = headset_rpc_buffer->f0;
    func_00126BD0(headset_sema);
}
