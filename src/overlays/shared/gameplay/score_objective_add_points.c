#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

/* Accumulates a product of two lookup tables into the sub-object's counter, doubling it when the sub-object's flag is set. */
typedef struct ScoreObjectiveVars {
    u8 f00[0x88];
    s32 score;
    s32 f8C;
    s16 double_points_time;
    u8 f94[0x2C];
} ScoreObjectiveVars;

typedef struct Moby {
    u8 f00[0xAC];
    ScoreObjectiveVars *pvars;
} Moby;

extern s32 score_objective_step_values[];

s32 score_objective_segment_values[2] = {0, 0};

/* Adds the product of two table values to the score, doubled while the double-points timer runs. */
void score_objective_add_points(Moby *moby, s32 segment, s32 step) {
    s32 points = score_objective_segment_values[segment] * score_objective_step_values[step];
    ScoreObjectiveVars *vars = moby->pvars;
    s32 double_time = vars->double_points_time;
    s32 score = vars->score;
    s32 doubled = points * 2;

    if (double_time != 0) {
        points = doubled;
    }
    vars->score = score + points;
}
