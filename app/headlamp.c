#include "headlamp.h"

#include "app_config.h"

static void reset_timers(Headlamp_t *self)
{
    self->dark_ms = 0U;
    self->bright_ms = 0U;
}

static void step_auto(Headlamp_t *self, uint16_t lux)
{
    if (lux <= HEADLAMP_LUX_ON) {
        self->bright_ms = 0U;
        if (self->dark_ms < HEADLAMP_AUTO_DELAY_MS) {
            self->dark_ms = (uint16_t)(self->dark_ms + APP_STEP_MS);
        }
        if (self->dark_ms >= HEADLAMP_AUTO_DELAY_MS) {
            self->on = true;  /* REQ-003 */
        }
    } else if (lux >= HEADLAMP_LUX_OFF) {
        self->dark_ms = 0U;
        if (self->bright_ms < HEADLAMP_AUTO_DELAY_MS) {
            self->bright_ms = (uint16_t)(self->bright_ms + APP_STEP_MS);
        }
        if (self->bright_ms >= HEADLAMP_AUTO_DELAY_MS) {
            self->on = false; /* REQ-004 */
        }
    } else {
        reset_timers(self);   /* REQ-004: 중간 밝기에서는 현재 상태 유지 */
    }
}

void Headlamp_Init(Headlamp_t *self)
{
    self->on = false;
    reset_timers(self);
}

bool Headlamp_Step(Headlamp_t *self, HeadlampMode_t mode, uint16_t lux, bool failsafe)
{
    if (failsafe) {
        self->on = true;      /* REQ-015 */
        reset_timers(self);
    } else if (mode == HEADLAMP_MODE_AUTO) {
        step_auto(self, lux);
    } else {
        self->on = (mode == HEADLAMP_MODE_ON); /* REQ-001, REQ-002 */
        reset_timers(self);
    }

    return self->on;
}
