#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    char *options_buffer;
    char *f4;
} Type1;

Type1 multiplayer_restart_exec_args = {0};
s32 multiplayer_restart_args_ready = 0;
extern char str_multi_2[];
extern s64 str_bopt_2[];
extern char boot_executable_path[];
extern void boot_options_pack(char *);
extern void system_shutdown_and_exec(s32, s32, s32);

// Registers (once) the option `multiplayer_restart_exec_args` = { local buffer, `str_multi_2` }, copies
// the 6-byte prefix `str_bopt_2` into the buffer, fills the rest with
// `boot_options_pack` and hands the option to `system_shutdown_and_exec`.
void system_restart_in_multiplayer(void) {
    s64 buf[4];
    Type1 t;

    if (multiplayer_restart_args_ready == 0) {
        t.options_buffer = (char *)buf;
        t.f4 = str_multi_2;
        multiplayer_restart_args_ready = 1;
        multiplayer_restart_exec_args = t;
    }
    __builtin_memcpy(buf, str_bopt_2, 6);
    boot_options_pack((char *)buf + 5);
    system_shutdown_and_exec((s32)boot_executable_path, 2, (s32)&multiplayer_restart_exec_args);
}
