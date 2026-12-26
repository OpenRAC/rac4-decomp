/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef union { vu0_q q; f32 f[4]; s32 i[4]; } V_;
typedef struct {
    s32 fog_color; s32 unk4; s32 unk8; s32 unkC;     
    V_ regs[5];                               
    V_ gif[4];                                
    f32 near_clip, far_clip, aspect_x, aspect_y;      
    V_ fov;                                   
    f32 proj[16];                                     
    f32 proj2[16];                                    
    f32 proj3[16];                                    
    V_ inverse_screen_scale;                  
    V_ screen_scale;                          
    V_ screen_bias;                           
    V_ inverse_projection_scale;              
    V_ viewport_aspect;                       
    V_ inverse_viewport_aspect;               
    V_ aspect_scale;                          
    V_ clip_scale;                            
    V_ clip_distances;                        
    f32 half_width, half_height, scr_x, scr_y;        
    f32 fog_mul, fog_add, fog_near_dist, fog_far_dist; 
    f32 fog_slope, fog_base, fog_near_int, fog_far_int; 
    u8 pad240[0x28];
    s32 f268;                                         
} ViewRenderParams;
typedef struct { s32 pal; u8 pad4[0xAF]; u8 widescreen; } GameSettings;
typedef struct { u8 pad[0x28]; s32 mul, max, far_int, near_int; u8 pad38[8]; V_ scale, bias; } F_;
typedef struct { u8 pad[0x10]; s32 mul, far_int, near_int; u8 pad1c[0x44]; V_ constants[3]; u8 pad90[0x10]; s32 x, y; } T_;

extern ViewRenderParams view_render_params;
extern GameSettings game_settings;
extern s32 split_screen_mode;
extern s32 game_state;
extern V_ view_clip_constants[4];
extern f32 D_003DB490[];
extern f32 D_003DAE30[];
extern f32 view_fog_multiplier;

extern F_ D_003DA2E0;
extern F_ D_003DA290;
extern T_ view_constants_packet;
extern f32 D_0021FDC0[4];
extern f32 math_atan2(f32, f32);
extern f32 math_cos(f32);
extern void lod_update_blend_matrix(void);
extern void copy_aligned();


/* Minus two times a float. */
static __inline__ f32 twice(f32 x) {
    return x * -2.0f;
}

/* Fills in a projection matrix. */
static __inline__ void set_projection(f32 *m, f32 viewport_width, f32 viewport_height, f32 horizontal_fov, f32 vertical_fov, f32 near_clip, f32 far_clip, f32 depth_scale, f32 projection_fog_multiplier) {
    m[0] = viewport_width / (horizontal_fov * near_clip);
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = viewport_height / (vertical_fov * near_clip);
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = (far_clip + near_clip) / (near_clip * (far_clip - near_clip)) * depth_scale;
    m[11] = 1.0f / near_clip * projection_fog_multiplier;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = twice(near_clip) * far_clip / (near_clip * (far_clip - near_clip)) * depth_scale;
    m[15] = 0.0f;
}

/* Sets up the view: field of view, clip scales, fog and the projection matrices, and the packets that carry them. */
void view_setup_projection(void) {
    ViewRenderParams *view;
    ViewRenderParams *clip_view;
    f32 *proj, *proj2, *proj3;
    f32 depth_scale;
    f32 depth_bias;
    f32 horizontal_clip_scale;
    f32 vertical_clip_scale;
    f32 fog_distance_range;
    f32 clip;
    f32 base;
    f32 fog_intensity_range;
    f32 fog_distance_slope;
    f32 near_clip;
    f32 far_clip;
    f32 fog_multiplier;
    f32 projection_fog_multiplier;
    f32 horizontal_fov;
    f32 vertical_fov;
    f32 viewport_width;
    f32 viewport_height;
    s32 near_bits;
    s32 far_bits;
    s32 mul_bits;

    depth_scale = -8388080.0f;
    depth_bias = 8388112.0f;
    if (game_settings.pal != 0) {
        view_render_params.fov.f[1] = view_render_params.fov.f[0] * 0.756f;
    } else {
        view_render_params.fov.f[1] = view_render_params.fov.f[0] * 0.775f;
    }
    if (game_settings.widescreen) {
        { f32 k = 1.3333333f; view_render_params.fov.f[1] = view_render_params.fov.f[1] / k; }
    }
    if (split_screen_mode == 1 && view_render_params.f268 != 0) {
        { f32 k = 1.66666f; view_render_params.fov.f[1] = view_render_params.fov.f[1] / k; }
    }
    view = &view_render_params;
    view->aspect_x = view->scr_x / view->half_width;
    view->aspect_y = view->scr_y / view->half_height;
    view->fov.f[2] = 1.0f / math_cos(math_atan2(1.0f, view->fov.f[0]));
    view->fov.f[3] = 1.0f / math_cos(math_atan2(1.0f, view->fov.f[1]));
    horizontal_clip_scale = 1.0f / math_cos(math_atan2(1.0f, view->fov.f[0] * view->aspect_x));
    vertical_clip_scale = 1.0f / math_cos(math_atan2(1.0f, view->fov.f[1] * view->aspect_y));
    horizontal_clip_scale /= view->fov.f[2];
    vertical_clip_scale /= view->fov.f[3];
    clip = horizontal_clip_scale + vertical_clip_scale;
    clip *= 0.5f;
    if (game_state == 2 && view->fov.f[0] < 0.62f)
        clip *= 1.15f;
    clip_view = &view_render_params;
    proj = clip_view->proj;
    proj2 = clip_view->proj2;
    proj3 = clip_view->proj3;
    clip_view->aspect_scale.f[2] = 1.0f / clip_view->aspect_x;
    clip_view->aspect_scale.f[3] = 1.0f / clip_view->aspect_y;
    clip_view->clip_scale.f[0] = clip_view->fov.f[2];
    clip_view->clip_scale.f[1] = clip_view->fov.f[3];
    clip_view->clip_scale.f[2] = clip;
    clip_view->clip_distances.f[0] = clip_view->far_clip;
    clip_view->clip_distances.f[1] = clip_view->near_clip;
    clip_view->aspect_scale.f[0] = clip_view->aspect_x;
    clip_view->aspect_scale.f[1] = clip_view->aspect_y;
    view_clip_constants[0].q = clip_view->fov.q;
    view_clip_constants[1].q = clip_view->aspect_scale.q;
    view_clip_constants[2].q = clip_view->clip_scale.q;
    view_clip_constants[3].q = clip_view->clip_distances.q;

    clip_view->fog_far_dist = clip_view->fog_far_dist < clip_view->fog_near_dist + 1024.0f ? clip_view->fog_near_dist + 1024.0f : clip_view->fog_far_dist;
    fog_distance_range = clip_view->fog_far_dist - clip_view->fog_near_dist;
    fog_intensity_range = clip_view->fog_far_int - clip_view->fog_near_int;
    clip_view->fog_add =
        (clip_view->fog_near_int * clip_view->fog_far_dist - clip_view->fog_far_int * clip_view->fog_near_dist) /
        fog_distance_range;
    fog_multiplier = fog_intensity_range * clip_view->near_clip;
    fog_multiplier /= fog_distance_range;
    clip_view->fog_mul = fog_multiplier;
    fog_distance_slope = fog_intensity_range / (fog_distance_range / 1024.0f);
    clip_view->fog_slope = fog_distance_slope;
    base = clip_view->fog_near_dist / 1024.0f;
    base *= fog_distance_slope;
    clip_view->fog_base = clip_view->fog_near_int - base;
    view_fog_multiplier = fog_multiplier;
    D_003DAE30[0] = fog_multiplier;
    D_003DB490[0] = fog_multiplier;
    mul_bits = *(s32 *)&clip_view->fog_mul;
    far_bits = *(s32 *)&clip_view->fog_far_int;
    near_bits = *(s32 *)&clip_view->fog_near_int;
    view_constants_packet.mul = mul_bits;
    view_constants_packet.far_int = far_bits;
    view_constants_packet.near_int = near_bits;
    D_003DA290.mul = mul_bits;
    D_003DA290.far_int = far_bits;
    D_003DA290.near_int = near_bits;
    D_003DA2E0.mul = mul_bits;
    D_003DA2E0.far_int = far_bits;
    D_003DA2E0.near_int = near_bits;
    D_003DA290.max = 0x437EFFFF;
    D_003DA2E0.max = 0x437EFFFF;
    lod_update_blend_matrix();

    near_clip = clip_view->near_clip;
    far_clip = clip_view->far_clip;
    horizontal_fov = clip_view->fov.f[0];
    vertical_fov = clip_view->fov.f[1];
    viewport_width = clip_view->half_width;
    viewport_height = clip_view->half_height;
    projection_fog_multiplier = clip_view->fog_mul;
    D_0021FDC0[0] = 0.5f / 210000.0f;
    D_0021FDC0[1] = -0.5f / 210000.0f;
    D_0021FDC0[2] = 0.5f;
    D_0021FDC0[3] = viewport_width / (horizontal_fov * 210000.0f);
    set_projection(proj, viewport_width, viewport_height, horizontal_fov, vertical_fov, near_clip, far_clip, depth_scale, projection_fog_multiplier);
    copy_aligned(proj2, proj, 0x40);
    proj2[11] = 1.0f / clip_view->near_clip;
    copy_aligned(proj3, proj2, 0x40);
    proj3[0] /= clip_view->scr_x;
    proj3[5] /= clip_view->scr_y;
    proj3[10] /= depth_scale;
    proj3[14] /= depth_scale;
    clip_view->inverse_screen_scale.f[0] = 1.0f / clip_view->scr_x;
    clip_view->inverse_screen_scale.f[1] = 1.0f / clip_view->scr_y;
    clip_view->inverse_screen_scale.f[2] = 1.0f / depth_scale;
    clip_view->inverse_screen_scale.f[3] = 1.0f / clip_view->fog_mul;
    clip_view->screen_scale.f[0] = clip_view->scr_x;
    clip_view->screen_scale.f[1] = clip_view->scr_y;
    clip_view->screen_scale.f[2] = depth_scale;
    clip_view->screen_scale.f[3] = clip_view->fog_mul;
    clip_view->inverse_projection_scale.f[0] = clip_view->scr_x / proj[0];
    clip_view->inverse_projection_scale.f[1] = clip_view->scr_y / proj[5];
    clip_view->inverse_projection_scale.f[2] = depth_scale / proj[10];
    clip_view->inverse_projection_scale.f[3] = clip_view->fog_mul;
    clip_view->screen_bias.q = vu0_set_zw(clip_view->screen_bias.q, vu0_join(vu0_pair_const_q(0, 0), vu0_pair_mixed(depth_bias, clip_view->fog_add)));
    clip_view->viewport_aspect.f[0] = clip_view->scr_x / clip_view->half_width;
    clip_view->viewport_aspect.f[1] = clip_view->scr_y / clip_view->half_height;
    clip_view->viewport_aspect.f[2] = 1.0f;
    clip_view->viewport_aspect.f[3] = 1.0f;
    clip_view->inverse_viewport_aspect.f[0] = 1.0f / clip_view->viewport_aspect.f[0];
    clip_view->inverse_viewport_aspect.f[1] = 1.0f / clip_view->viewport_aspect.f[1];
    clip_view->inverse_viewport_aspect.f[2] = 1.0f;
    clip_view->inverse_viewport_aspect.f[3] = 1.0f;
    clip_view->fog_color = *(s32 *)&clip_view->fog_far_int;
    clip_view->unk4 = 0x103E4000;
    clip_view->unk8 = 0xE;
    clip_view->unkC = 0;

    clip_view->gif[0].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[0].i[1] = 0x303E4000;
    clip_view->gif[0].i[2] = 0x412;
    clip_view->gif[0].i[3] = 0x303EC000;
    clip_view->gif[1].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[1].i[1] = 0x302E4000;
    clip_view->gif[1].i[2] = 0x412;
    clip_view->gif[1].i[3] = 0x302EC000;
    clip_view->gif[2].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[2].i[1] = 0x20364000;
    clip_view->gif[2].i[2] = 0x41;
    clip_view->gif[2].i[3] = 0;
    clip_view->gif[3].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[3].i[1] = 0x20264000;
    clip_view->gif[3].i[2] = 0x41;
    clip_view->gif[3].i[3] = 0;
    clip_view->regs[0].q = clip_view->gif[0].q;
    clip_view->regs[1].q = clip_view->viewport_aspect.q;
    clip_view->regs[2].q = clip_view->inverse_screen_scale.q;
    clip_view->regs[3].q = clip_view->screen_scale.q;
    clip_view->regs[4].q = clip_view->screen_bias.q;
    view_constants_packet.constants[0].q = clip_view->screen_bias.q;
    view_constants_packet.constants[1].q = clip_view->inverse_screen_scale.q;
    view_constants_packet.constants[2].q = clip_view->screen_scale.q;
    view_constants_packet.x = clip_view->viewport_aspect.i[0];
    view_constants_packet.y = clip_view->viewport_aspect.i[1];
    D_003DA2E0.scale.q = clip_view->screen_scale.q;
    D_003DA2E0.bias.q = clip_view->screen_bias.q;
}
