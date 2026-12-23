#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* 요구사항에서 정한 수치. 값의 근거는 docs/requirements.md에 있다. */
#define APP_STEP_MS             10U   /* 모든 Step 함수의 호출 주기 */

#define HEADLAMP_LUX_ON         200U  /* REQ-003: 이 값 이하면 어두움 */
#define HEADLAMP_LUX_OFF        400U  /* REQ-004: 이 값 이상이면 밝음 */
#define HEADLAMP_AUTO_DELAY_MS  2000U /* REQ-003, REQ-004 */

#define COMM_TIMEOUT_MS         500U  /* REQ-014 */
#define COMM_RECOVERY_COUNT     3U    /* REQ-016 */

#endif
