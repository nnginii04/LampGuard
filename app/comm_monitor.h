#ifndef COMM_MONITOR_H
#define COMM_MONITOR_H

#include <stdbool.h>
#include <stdint.h>

/* 이번 주기에 받은 램프 명령의 상태 */
typedef enum {
    COMM_RX_NONE,
    COMM_RX_VALID,
    COMM_RX_INVALID
} CommRx_t;

typedef struct {
    uint16_t silent_ms;   /* 마지막 유효 명령 이후 지난 시간 */
    uint8_t  valid_count; /* Fail-Safe 중 연속으로 받은 유효 명령 수 */
    bool     failsafe;
} CommMonitor_t;

void CommMonitor_Init(CommMonitor_t *self);

/* 10 ms마다 호출한다. Fail-Safe 상태이면 true를 돌려준다. */
bool CommMonitor_Step(CommMonitor_t *self, CommRx_t rx);

#endif
