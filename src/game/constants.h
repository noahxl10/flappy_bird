/* constants.h ─ game-wide compile-time constants
 *
 *  Include once wherever you need screen, physics, or level parameters.
 *  Uses pre-processor macros so nothing needs a separate .c definition.
 */
#ifndef CONSTANTS_H
#define CONSTANTS_H

/* ───── Screen geometry ─────────────────────────────────────────────── */
#define SCREEN_WIDTH      800
#define SCREEN_HEIGHT     600
#define FLOOR            (SCREEN_HEIGHT - 20)

/* ───── Bird / physics ──────────────────────────────────────────────── */
#define BIRD_SIZE         15               /* sprite size (w = h)          */
#define LOOP_TIME         10.0f            /* main-loop Δt in ms            */
#define TIME_STEP        (16.0f / 100.0f)  /* physics Δt in s (0.16 s)      */
#define GRAVITY           9.81f            /* px / ms²                      */
#define FORCE            10.0f             /* N (arbitrary units)           */
#define BALL_MASS         1.0f
#define MAX_VELOCITY  30000.0f
#define ELASTICITY        1.0f

/* ───── Level / pipe scrolling ──────────────────────────────────────── */
#define SCROLLER_SPEED   (1.0f * 16.0f / LOOP_TIME) /* px per render tick */
#define NUM_RECTANGLES    4
#define MIN_OPENING     100               /* min gap between top/bottom    */
#define RECTANGLE_MAX_HEIGHT ((SCREEN_HEIGHT - 100) / 2.0f)
#define RECTANGLE_WIDTH   40

#endif /* CONSTANTS_H */
