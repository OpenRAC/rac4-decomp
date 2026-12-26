/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
/* inlined pal/client_request.h with US global names */
extern s32 libc_printf(const char *fmt, ...);
extern void signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode, const void *send, s32 sendSize,
                       void *receive, s32 receiveSize, void (*complete)(void *), void *argument);
typedef struct {
    s32 result;
    s32 pad04[2];
    s32 value;
    u8 first;
    u8 second;
    u8 option;
    u8 pad13[0xD];
    s32 size;
    s32 pad24[3];
} Request;
extern Request *headset_rpc_buffer;
extern s32 headset_sema[];
extern s32 headset_rpc_client_short[];

typedef s32 (*Alloc)(s32);
typedef void (*Release)(s32);
extern s32 libc_malloc(s32);
extern void libc_free(s32);
extern void sif_rpc_init(s32);
extern s32 sif_rpc_bind(void *, s32, s32);
extern void *libc_memset(void *, s32, u32);
extern s32 create_sema(void *);
extern void dcache_invalidate_range(void *, void *);

extern u32 headset_last_exchange_size;
extern s32 headset_max_transfer[];
extern s32 headset_transfer_buffer[];
extern s32 *headset_status_word;
extern Alloc headset_allocator_callback;
extern Release headset_release_callback;
extern char *lg_aud_library_version;
extern Request headset_rpc_exchange_buffer[];
extern s32 headset_sync_result;
extern u8 headset_status_buffer[];
extern char str_lg_aud_init_liblgaud_a_is[];
extern char str_lg_aud_init_lgaud_irx_is[];
extern char str_lg_aud_init_rpc_binding_error[];
extern char str_lg_aud_init_system_halted[];
extern char str_lg_aud_init_rpc_error[];
extern char str_lg_aud_init_wrong_version_of[];
extern char str_lg_aud_init_warning_version_mismatch[];
extern char str_lg_aud_init_continuing[];
extern char str_lg_aud_init_unable_to_allocate[];
extern char str_lg_aud_init_unable_to_create[];
extern char str_lg_aud_init_max_streaming_data[];

/* Binds the headset RPC service, checks the module version, sets up the transfer buffer and
   semaphore and registers the shared status word. Uses alloc and release, or the default heap;
   fatal errors spin. Returns 0. */
s32 mp_headset_init(Alloc alloc_fn, Release release_fn)
{
    s32 delay;
    s32 *slot;
    s32 version;
    struct { s32 status, initial, maximum, wait, attribute, option; } sem;
    u32 bytes;

    sif_rpc_init(0);
    headset_status_word = (s32 *)((u32)headset_status_buffer | 0x20000000);
    *headset_status_word = 0;
    headset_sync_result = 0;
    while (1) {
        delay = 0x10000;
        if (sif_rpc_bind(headset_rpc_client_short, 0x50494C42, 0) < 0) {
            libc_printf(str_lg_aud_init_rpc_binding_error);
            libc_printf(str_lg_aud_init_system_halted);
            while (1) {}
        }
        if (headset_rpc_client_short[9])
            break;
        while (delay--) {}
    }
    headset_rpc_exchange_buffer->pad04[1] = 0;
    if (sce_sif_call_rpc(headset_rpc_client_short, 16, 0, headset_rpc_exchange_buffer, 32, headset_rpc_exchange_buffer, 48, 0, 0)) {
        libc_printf(str_lg_aud_init_rpc_error);
        libc_printf(str_lg_aud_init_system_halted);
        while (1) {}
    }
    if (headset_rpc_exchange_buffer->pad04[1] != 0x01090600) {
        if ((headset_rpc_exchange_buffer->pad04[1] & 0xFFFF0000) != 0x01090000) {
            libc_printf(str_lg_aud_init_wrong_version_of);
            version = headset_rpc_exchange_buffer->pad04[1];
            libc_printf(str_lg_aud_init_liblgaud_a_is, 1, 9, 6);
            libc_printf(str_lg_aud_init_lgaud_irx_is, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
            libc_printf(str_lg_aud_init_system_halted);
            while (1) {}
        }
        libc_printf(str_lg_aud_init_warning_version_mismatch);
        version = headset_rpc_exchange_buffer->pad04[1];
        libc_printf(str_lg_aud_init_liblgaud_a_is, 1, 9, 6);
        libc_printf(str_lg_aud_init_lgaud_irx_is, version >> 24, (version >> 16) & 255, (version >> 8) & 255);
        libc_printf(str_lg_aud_init_continuing);
    }
    if (!alloc_fn)
        alloc_fn = libc_malloc;
    if (!release_fn)
        release_fn = libc_free;
    headset_allocator_callback = alloc_fn;
    headset_release_callback = release_fn;
    if (headset_transfer_buffer[0] && headset_last_exchange_size != headset_rpc_exchange_buffer->size) {
        release_fn(headset_transfer_buffer[0]);
        headset_transfer_buffer[0] = 0;
    }
    if (!headset_transfer_buffer[0]) {
        if ((u32)headset_rpc_exchange_buffer->size <= 0x170) {
            headset_rpc_buffer = headset_rpc_exchange_buffer;
            headset_last_exchange_size = 0x170;
            headset_max_transfer[0] = 0x140;
        } else {
            bytes = (headset_rpc_exchange_buffer->size + 63) & ~63;
            bytes += 64;
            slot = headset_transfer_buffer;
            *slot = alloc_fn(bytes);
            if (!*slot) {
                libc_printf(str_lg_aud_init_unable_to_allocate, bytes);
                libc_printf(str_lg_aud_init_system_halted);
                while (1) {}
            }
            headset_rpc_buffer = (Request *)((headset_transfer_buffer[0] + 63) & ~63);
            headset_last_exchange_size = headset_rpc_exchange_buffer->size;
            headset_max_transfer[0] = headset_rpc_exchange_buffer->size - 48;
        }
    }
    if (headset_sema[0] == -1) {
        void *info = &sem;
        libc_memset(info, 0, sizeof(sem));
        sem.maximum = 1;
        sem.initial = 1;
        sem.option = 0;
        headset_sema[0] = create_sema(info);
        if (headset_sema[0] == -1) {
            libc_printf(str_lg_aud_init_unable_to_create);
            libc_printf(str_lg_aud_init_system_halted);
            while (1) {}
        }
    }
    dcache_invalidate_range(headset_status_buffer, headset_status_buffer + 63);
    headset_rpc_exchange_buffer->size = (s32)headset_status_buffer;
    sce_sif_call_rpc(headset_rpc_client_short, 23, 0, headset_rpc_exchange_buffer, 48, headset_rpc_exchange_buffer, 0, 0, 0);
    libc_printf(str_lg_aud_init_max_streaming_data, lg_aud_library_version, headset_max_transfer[0]);
    return 0;
}
