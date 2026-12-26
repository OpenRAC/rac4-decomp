#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern void func_0012EEE0(void);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern void boot_options_unpack(char *);
extern void player_options_copy_from_first(void);
extern void game_run_title_screen(void);
extern s32 level_program_load(void);
extern void flush_cache(s32);
extern char str_bopt[];
extern char str_gooey[];
extern char str_multi[];
extern u8 game_boot_pass_count;
extern s32 frontend_return_screen;
extern s32 D_0021DD08;
s32 D_0021DD04 = 0;

/* Program entry: count and handle the arguments (a path prefix and two switches), start up,
 * then run the first program and each one it names next, for ever. */
void game_main(s32 argc, char **argv) {
    void (*run)(void);

    func_0012EEE0();
    game_boot_pass_count = 0;
    if (argc > 0) {
        do {
            if (libc_strncmp(*argv, str_bopt, 5) == 0) {
                boot_options_unpack(*argv + 5);
                game_boot_pass_count++;
            } else if (libc_strcmp(*argv, str_gooey) == 0) {
                frontend_return_screen = 2;
                D_0021DD08 = 1;
                game_boot_pass_count++;
            } else if (libc_strcmp(*argv, str_multi) == 0) {
                D_0021DD04 = 1;
                game_boot_pass_count++;
            }
            argv++;
        } while (--argc != 0);
    }
    player_options_copy_from_first();
    run = game_run_title_screen;
    for (;;) {
        run();
        run = (void (*)(void))level_program_load();
        flush_cache(0);
        flush_cache(2);
    }
}
