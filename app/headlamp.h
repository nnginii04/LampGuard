#ifndef HEADLAMP_H
#define HEADLAMP_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    HEADLAMP_MODE_OFF,
    HEADLAMP_MODE_ON,
    HEADLAMP_MODE_AUTO
} HeadlampMode_t;

typedef struct {
    bool     on;
    uint16_t dark_ms;   /* 어두운 상태가 이어진 시간 */
    uint16_t bright_ms; /* 밝은 상태가 이어진 시간 */
} Headlamp_t;

void Headlamp_Init(Headlamp_t *self);

/* 10 ms마다 호출한다. 전조등을 켜야 하면 true를 돌려준다. */
bool Headlamp_Step(Headlamp_t *self, HeadlampMode_t mode, uint16_t lux, bool failsafe);

#endif
