/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x60];
    void (*shutdown)(s32);
} NetShutdownCallbacks;

extern s32 net_session_init_count;
extern u32 net_session_count;
extern s32 net_session_table;
extern s32 net_link_scratch_buffer;
extern s32 net_link_scratch_buffer_size;
extern s32 net_session_initialized;
extern NetShutdownCallbacks *net_callbacks;
extern u8 net_session_mutex[];

extern s32 net_session_lock();
extern s32 net_session_unlock(void);
extern s32 rt_socket_startup(void);
extern s32 dme_lock_init(void *);
extern s32 dme_lock_destroy(void *);
extern void dme_set_key(s32, s32);
extern void rt_socket_cleanup(void);
extern void dme_heap_free(s32 *);
extern void net_session_free(u32, s32);

/* Initializes the networking library on the first call (mutex and subsystems) and counts the
   calls. Returns 0 or an error code. */
s32 net_session_init(s32 config) {
    if (net_session_init_count == 0) {
        s32 result = rt_socket_startup();
        s32 mutex_result;

        if (result != 0) {
            return result;
        }
        mutex_result = dme_lock_init(net_session_mutex);
        if (mutex_result != 0) {
            return mutex_result;
        }
        net_session_initialized = 1;
        net_session_table = 0;
        net_session_count = 0;
        if (net_callbacks != 0) {
            dme_set_key(0, config);
        } else {
            dme_set_key(0, 0);
        }
    }
    net_session_init_count++;
    return 0;
}

/* Releases one initialization; the last one closes every session, frees the tables and destroys
   the mutex. */
s32 net_session_shutdown(void) {
    u32 i = 0;
    s32 result = net_session_lock();
    s32 mutex_result;

    if (result != 0) {
        return result;
    }
    if (net_session_init_count == 1) {
        if (net_session_count != 0) {
            do {
                net_session_free(i, 6);
                i++;
            } while (i < net_session_count);
        }
        rt_socket_cleanup();
        if (net_session_table != 0) {
            dme_heap_free(&net_session_table);
        }
        net_session_table = 0;
        net_session_count = 0;
        if (net_link_scratch_buffer != 0) {
            dme_heap_free(&net_link_scratch_buffer);
            net_link_scratch_buffer_size = 0;
        }
        if (net_callbacks != 0) {
            net_callbacks->shutdown(0);
        }
    }
    net_session_init_count--;
    net_session_unlock();
    if (net_session_init_count == 0) {
        net_session_initialized = 0;
        mutex_result = dme_lock_destroy(net_session_mutex);
        if (mutex_result != 0) {
            return mutex_result;
        }
    }
    return 0;
}
