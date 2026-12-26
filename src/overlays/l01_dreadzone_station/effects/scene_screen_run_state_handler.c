#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x70];
    s32 state;
} ScriptedScene;

extern ScriptedScene scripted_scene;
extern u8 draw_callbacks;
extern void callback_list_append(void *, void (*)(void *), void *);

extern void particle_register_level_updates(void);
extern void scene_screen_get_moby_source(void);
extern void scene_screen_get_quad_source(void);
extern void func_L01_0052E6F8(void);
extern void scene_screen_set_source_by_frame_limit(void);
extern void scene_screen_set_quad_source_state7(void);
extern void scene_screen_set_quad_source_by_frame(void);
extern void scene_screen_set_quad_source_state14(void);
extern void func_L01_0052FF30(void);
extern void func_L01_00530000(void);
extern void scene_actor_reveal_update(void);
extern void scene_spinning_ring_draw(void *);

/* Runs the handler of the current state of `scripted_scene` (+0x70); state 100 queues
   `scene_spinning_ring_draw` on `draw_callbacks`. */
void scene_screen_run_state_handler(void)
{
    switch (scripted_scene.state) {
    case 0:
        particle_register_level_updates();
        break;
    case 3:
        scene_screen_get_moby_source();
        break;
    case 4:
        scene_screen_get_quad_source();
        break;
    case 5:
        func_L01_0052E6F8();
        break;
    case 6:
        scene_screen_set_source_by_frame_limit();
        break;
    case 7:
        scene_screen_set_quad_source_state7();
        break;
    case 8:
        scene_screen_set_quad_source_by_frame();
        break;
    case 14:
        scene_screen_set_quad_source_state14();
        break;
    case 17:
        func_L01_0052FF30();
        break;
    case 11:
        func_L01_00530000();
        break;
    case 1:
        scene_actor_reveal_update();
        break;
    case 100:
        callback_list_append(&draw_callbacks, scene_spinning_ring_draw, 0);
        break;
    }
}
