#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s8 str_dev9x[];
extern s8 str_dev9[];
extern s32 net_power_off_thread_id_short;
extern s32 net_power_off_semaphore_short;
extern int delete_sema();
void delete_thread(s32);
void terminate_thread(s32);
void cd_set_power_handler(s32, s32);
s32 fs_devctl(void *, s32, s32, s32, s32, s32);
s32 lf_search_module_by_name(void *);

/* Runs the init calls once `lf_search_module_by_name` on `str_dev9` succeeds, then polls `fs_devctl` on `str_dev9x` until it returns non-negative. */
void dev9_shutdown(void) {
    if (lf_search_module_by_name(str_dev9) >= 0) {
        cd_set_power_handler(0, 0);
        terminate_thread(net_power_off_thread_id_short);
        delete_thread(net_power_off_thread_id_short);
        delete_sema(net_power_off_semaphore_short);
        do {
        } while (fs_devctl(str_dev9x, 0x4402, 0, 0, 0, 0) < 0);
    }
}
