#include "common.h"
#include "names/core.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern int create_thread();
extern int start_thread_clean_context();
extern void voice_headset_thread(void);

extern s32 audio_stream_timer[];
extern s32 voice_player_muted_flags[];
extern u8 voice_headset_thread_stack[];
extern void *program_global_pointer_short;

s32 voice_thread_created = 0;

typedef struct {
    s32 f0;
    void *entry;
    void *stack;
    s32 stack_size;
    void *global_pointer;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} ThreadParams;

/* Initializes the worker thread and clears the table once. */
s32 voice_thread_create(void) {
    ThreadParams s;
    s32 tid;
    s32 i;

    if (voice_thread_created == 0) {
        libc_memset(voice_headset_thread_stack, 0, 0x800);
        s.entry = (void *)voice_headset_thread;
        s.stack_size = 0x800;
        s.stack = voice_headset_thread_stack;
        s.global_pointer = &program_global_pointer_short;
        s.f14 = 1;
        s.f20 = 0;
        tid = create_thread(&s);
        audio_stream_timer[0] = tid;
        if (tid == -1) {
            return 0;
        }
        start_thread_clean_context(tid, 0);
        for (i = 9; i >= 0; i--) {
            voice_player_muted_flags[i] = 0;
        }
        voice_thread_created = 1;
    }
    return 1;
}
