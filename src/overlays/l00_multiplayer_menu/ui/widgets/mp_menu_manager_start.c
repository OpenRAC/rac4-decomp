#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct MpMenuManager {
    u8 pad0[0x64];
    s32 screens[0x29];
} MpMenuManager;

typedef struct MpMemoryAreas {
    u8 pad0[0x14];
    u8 *base;
    u8 *next;
    u8 pad1C[0x4];
    u8 *end;
} MpMemoryAreas;

extern MpMemoryAreas mp_menu_memory_areas;
extern u8 mp_menu_memory_buffer[];
extern u8 mp_web_input_interface_vtable[];
extern u8 mp_web_input_vtable[];
extern void *D_0021DF6C;
extern void *D_0021DF70;
extern void *mp_web_allocator;

MpMenuManager *mp_menu_manager = 0;
u8 *mp_menu_heap_next = 0;
s32 mp_menu_heap_free = 0;
void *D_0021DF74 = 0;
void *D_0021DF7C = 0;

void *func_L00_0015DB80(s32, void *);
MpMenuManager *mp_menu_new(void *);
s32 mp_menu_screen_create(u8 *, s32);
void *web_input_interface_construct(void *);
void *web_input_init(void *);
void *mp_font_init(void *);
void *mp_web_allocator_construct(void *);
void *mp_web_row_list_construct(void *);
void mp_message_system_init(void);
void mp_clan_challenge_register_messages(void);
void mp_lobby_menu_reset(void);
void match_results_menu_register_messages(void);
void mp_private_chat_register_message(void);
void mp_game_invite_register_messages(void);

/* Sets up the menu memory block, creates the menu manager and its 41 screens, then several
   service objects and subsystems. */
// Sets up the level's memory: a 0x130-byte context with 41 entries, then
// several objects carved one after another from a fixed buffer.
// `web_input_interface_construct` and `web_input_init` are declared here as returning a pointer
// (their code leaves a value in v0); only the register choice depends on it.
void mp_menu_manager_start(u8 *base, s32 size) {
    s32 i;
    u8 *b;
    u8 *p;
    u8 *q;

    mp_menu_memory_areas.end = base + size;
    mp_menu_heap_free = size;
    mp_menu_memory_areas.base = base;
    mp_menu_heap_next = base;
    mp_menu_manager = mp_menu_new(func_L00_0015DB80(0x130, base));
    mp_menu_heap_next += 0x130;
    mp_menu_heap_free -= 0x130;
    for (i = 0; i < 0x29; i++) {
        mp_menu_manager->screens[i] = mp_menu_screen_create((u8 *)mp_menu_manager, i);
    }
    b = mp_menu_memory_buffer;
    p = func_L00_0015DB80(4, b);
    b += 4;
    web_input_interface_construct(p);
    D_0021DF6C = p;
    *(u8 **)p = mp_web_input_interface_vtable;
    D_0021DF70 = mp_font_init(func_L00_0015DB80(8, b));
    b += 8;
    q = func_L00_0015DB80(0xE4, b);
    b += 0xE4;
    web_input_init(q);
    *(u8 **)(q + 0xD8) = mp_web_input_vtable;
    D_0021DF74 = q;
    mp_web_allocator = mp_web_allocator_construct(func_L00_0015DB80(0x10420, b));
    D_0021DF7C = mp_web_row_list_construct(func_L00_0015DB80(0x404, b + 0x10420));
    mp_message_system_init();
    mp_clan_challenge_register_messages();
    mp_lobby_menu_reset();
    match_results_menu_register_messages();
    mp_private_chat_register_message();
    mp_game_invite_register_messages();
    mp_menu_memory_areas.next = mp_menu_heap_next;
}
