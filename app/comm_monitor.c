#include "comm_monitor.h"

#include "app_config.h"

void CommMonitor_Init(CommMonitor_t *self)
{
    self->silent_ms = 0U;
    self->valid_count = 0U;
    self->failsafe = false;
}

bool CommMonitor_Step(CommMonitor_t *self, CommRx_t rx)
{
    if (rx == COMM_RX_VALID) {
        self->silent_ms = 0U;
    } else if (self->silent_ms < COMM_TIMEOUT_MS) {
        self->silent_ms = (uint16_t)(self->silent_ms + APP_STEP_MS);
    } else {
        /* 이미 시간 초과. 오버플로를 막기 위해 더 세지 않는다. */
    }

    if (self->silent_ms >= COMM_TIMEOUT_MS) {
        self->failsafe = true;     /* REQ-014 */
        self->valid_count = 0U;
    } else if (self->failsafe) {
        if (rx == COMM_RX_VALID) {
            self->valid_count++;
            if (self->valid_count >= COMM_RECOVERY_COUNT) {
                self->failsafe = false; /* REQ-016 */
            }
        } else if (rx == COMM_RX_INVALID) {
            self->valid_count = 0U; /* 잘못된 명령이 끼면 연속이 아니다 */
        } else {
            /* 명령 사이의 빈 주기. 횟수를 유지한다. */
        }
    } else {
        /* 정상 상태 유지 */
    }

    return self->failsafe;
}
