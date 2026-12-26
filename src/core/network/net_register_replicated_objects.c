#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Rec10 {
    s32 a;
    s32 b;
    s32 c;
    u8 d;
} Rec10;

extern void net_player_records_reset(void);
extern s32 dme_register_app_handler(void *arg0, void *arg1);
extern s32 net_class_begin_locked(void);
extern s32 net_class_add_field_locked(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, Rec10 *arg5);
extern s32 net_class_end_locked(void *arg0, void *arg1, s32 arg2);
extern s32 net_class_set_callbacks_locked(s32 a0, void *a1, void *a2, void *a3);
extern void net_session_on_create(void);
extern void net_session_on_update(void);
extern void net_match_setup_detach(void);
extern void net_on_player_object_created(void);
extern void net_object_mark_field_changed(void);
extern void net_on_player_object_destroyed(void);
extern void net_on_voice_status(void);
extern void net_on_player_update(void);
extern void net_on_join_request(void);
extern void net_on_player_names(void);
extern void net_on_match_rules(void);
extern char str_t_nw_game_settings[];
extern char str_t_nw_player_data[];
extern s32 match_setup;
extern s32 net_replicated_field_masks[];
extern s32 net_game_settings_class_short;
extern s32 net_player_data_class_short;
extern s32 mp_room_slot_message_type_short;
extern s32 net_voice_status_message_type_short;
extern s32 net_join_request_message_type_short;
extern s32 net_player_names_message_type_short;
extern s32 net_match_rules_message_type;

#define OFS(s, o) ((s32)&(s)[o] - (s32)(s))

/* Registers the two field layouts (0xC0 and 0x1C4 bytes) and the five handlers. */
s32 net_register_replicated_objects(void) {
    u8 t1[0xC0];
    Rec10 ra;
    Rec10 rb;
    u8 t2[0x1C4];
    s32 n;

    ra.a = 0x7530;
    ra.b = 2;
    n = 0;
    ra.c = 0;
    ra.d = 0x40;
    rb.a = 0x32;
    rb.b = 2;
    rb.c = 0;
    rb.d = 0x50;
    net_player_records_reset();
    match_setup = 0;
    net_class_begin_locked();
    net_class_add_field_locked(&n, OFS(t1, 0), 0x10, 6, 4, &ra);
    net_replicated_field_masks[0] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x10), 0xC, 0xD, 1, &ra);
    net_replicated_field_masks[1] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x1C), 4, 4, 1, &ra);
    net_replicated_field_masks[2] = 1 << n;
    n++;
    net_replicated_field_masks[3] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x34), 4, 4, 1, &rb);
    net_replicated_field_masks[4] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x38), 4, 5, 1, &rb);
    net_replicated_field_masks[5] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x3C), 4, 4, 1, &rb);
    net_replicated_field_masks[6] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x40), 4, 4, 1, &rb);
    net_replicated_field_masks[7] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x44), 4, 6, 1, &rb);
    net_replicated_field_masks[8] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x48), 4, 4, 1, &rb);
    net_replicated_field_masks[9] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x4C), 4, 4, 1, &rb);
    net_replicated_field_masks[10] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0xB8), 2, 3, 1, &rb);
    net_replicated_field_masks[13] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x50), 4, 4, 1, &rb);
    net_replicated_field_masks[14] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x54), 4, 4, 1, &rb);
    net_replicated_field_masks[15] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x58), 4, 4, 3, &rb);
    net_replicated_field_masks[16] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x64), 4, 4, 3, &rb);
    net_replicated_field_masks[17] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0x70), 4, 4, 3, &rb);
    net_replicated_field_masks[18] = 1 << n;
    net_class_add_field_locked(&n, OFS(t1, 0xBA), 2, 3, 1, &rb);
    net_replicated_field_masks[19] = 1 << n;
    net_class_end_locked(&net_player_data_class_short, str_t_nw_player_data, 0xC0);
    net_class_set_callbacks_locked(net_player_data_class_short, net_on_player_object_created, net_object_mark_field_changed, net_on_player_object_destroyed);
    n = 0;
    net_class_begin_locked();
    net_class_add_field_locked(&n, OFS(t2, 0xF0), 1, 1, 0xA, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0xFA), 1, 1, 0xA, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x104), 1, 1, 0xA, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x10E), 1, 1, 0xA, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1A6), 1, 1, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x19C), 4, 4, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1A0), 4, 4, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1A4), 2, 2, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1A7), 1, 1, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1A8), 1, 1, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1A9), 1, 1, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1AA), 1, 1, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1AC), 2, 3, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1AE), 1, 1, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1AF), 1, 1, 0xA, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x1BC), 4, 5, 1, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x174), 4, 4, 0xA, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x124), 4, 6, 0xA, &rb);
    net_class_add_field_locked(&n, OFS(t2, 0x14C), 4, 6, 0xA, &rb);
    net_class_end_locked(&net_game_settings_class_short, str_t_nw_game_settings, 0x1C4);
    net_class_set_callbacks_locked(net_game_settings_class_short, net_session_on_create, net_session_on_update, net_match_setup_detach);
    dme_register_app_handler(&net_join_request_message_type_short, net_on_join_request);
    dme_register_app_handler(&mp_room_slot_message_type_short, net_on_player_update);
    dme_register_app_handler(&net_player_names_message_type_short, net_on_player_names);
    dme_register_app_handler(&net_voice_status_message_type_short, net_on_voice_status);
    dme_register_app_handler(&net_match_rules_message_type, net_on_match_rules);
    return 0;
}
