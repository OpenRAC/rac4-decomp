/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x60];
    void (*shutdown)(s32);
} NetHooks_1EC34D8;

extern s32 net_session_init_count;
extern u32 net_session_count;
extern s32 net_session_table;
extern s32 D_0016954C;
extern s32 D_00169550;
extern s32 net_session_initialized;
extern NetHooks_1EC34D8 *net_callbacks;
extern u8 net_session_mutex[];

extern s32 func_01EC3460();
extern s32 func_01EC3498(void);
extern s32 func_01EA7408(void);
extern s32 func_01EA9D98(void *);
extern s32 dme_lock_destroy(void *);
extern void func_01EA8EC8(s32, s32);
extern void func_01EA74A0(void);
extern void dme_heap_free(s32 *);
extern void net_session_free(u32, s32);

/* Initializes the networking library on the first call (mutex and subsystems) and counts the
   calls. Returns 0 or an error code. */
s32 net_session_init(s32 config) {
    if (net_session_init_count == 0) {
        s32 result = func_01EA7408();
        s32 mutex_result;

        if (result != 0) {
            return result;
        }
        mutex_result = func_01EA9D98(net_session_mutex);
        if (mutex_result != 0) {
            return mutex_result;
        }
        net_session_initialized = 1;
        net_session_table = 0;
        net_session_count = 0;
        if (net_callbacks != 0) {
            func_01EA8EC8(0, config);
        } else {
            func_01EA8EC8(0, 0);
        }
    }
    net_session_init_count++;
    return 0;
}

/* Releases one initialization; the last one closes every session, frees the tables and destroys
   the mutex. */
s32 net_session_shutdown(void) {
    u32 i = 0;
    s32 result = func_01EC3460();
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
        func_01EA74A0();
        if (net_session_table != 0) {
            dme_heap_free(&net_session_table);
        }
        net_session_table = 0;
        net_session_count = 0;
        if (D_0016954C != 0) {
            dme_heap_free(&D_0016954C);
            D_00169550 = 0;
        }
        if (net_callbacks != 0) {
            net_callbacks->shutdown(0);
        }
    }
    net_session_init_count--;
    func_01EC3498();
    if (net_session_init_count == 0) {
        net_session_initialized = 0;
        mutex_result = dme_lock_destroy(net_session_mutex);
        if (mutex_result != 0) {
            return mutex_result;
        }
    }
    return 0;
}
