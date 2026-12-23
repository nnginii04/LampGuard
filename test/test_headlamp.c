#include "headlamp.h"
#include "unity.h"

static Headlamp_t lamp;

void setUp(void) { Headlamp_Init(&lamp); }
void tearDown(void) {}

/* 같은 입력을 ms 동안 넣고 마지막 출력을 돌려준다. */
static bool run_ms(HeadlampMode_t mode, uint16_t lux, bool failsafe, unsigned ms)
{
    bool on = lamp.on;
    for (unsigned t = 0; t < ms; t += 10U) {
        on = Headlamp_Step(&lamp, mode, lux, failsafe);
    }
    return on;
}

static void test_REQ_001_on_mode_turns_on(void)
{
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_ON, 1000, false, 10));
}

static void test_REQ_002_off_mode_turns_off(void)
{
    run_ms(HEADLAMP_MODE_ON, 0, false, 10);
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_OFF, 0, false, 10));
}

static void test_REQ_003_auto_turns_on_after_2s_dark(void)
{
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_AUTO, 200, false, 1900));
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 200, false, 200));
}

static void test_REQ_003_short_shadow_does_not_turn_on(void)
{
    run_ms(HEADLAMP_MODE_AUTO, 100, false, 1900);
    run_ms(HEADLAMP_MODE_AUTO, 300, false, 10);
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_AUTO, 100, false, 1900));
}

static void test_REQ_003_bright_moment_restarts_dark_timer(void)
{
    run_ms(HEADLAMP_MODE_AUTO, 100, false, 1900);
    run_ms(HEADLAMP_MODE_AUTO, 500, false, 10);
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_AUTO, 100, false, 1900));
}

static void test_REQ_004_auto_turns_off_after_2s_bright(void)
{
    run_ms(HEADLAMP_MODE_ON, 400, false, 10);
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 400, false, 1900));
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_AUTO, 400, false, 200));
}

static void test_REQ_004_dark_moment_restarts_bright_timer(void)
{
    run_ms(HEADLAMP_MODE_ON, 500, false, 10);
    run_ms(HEADLAMP_MODE_AUTO, 500, false, 1900);
    run_ms(HEADLAMP_MODE_AUTO, 100, false, 10);
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 500, false, 1900));
}

static void test_REQ_004_middle_lux_keeps_state(void)
{
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_AUTO, 201, false, 5000));
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_AUTO, 399, false, 5000));
    run_ms(HEADLAMP_MODE_ON, 0, false, 10);
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 201, false, 5000));
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 399, false, 5000));
}

static void test_REQ_015_failsafe_turns_on_in_every_mode(void)
{
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_OFF, 1000, true, 10));
    Headlamp_Init(&lamp);
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 1000, true, 10));
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 1000, true, 5000));
}

static void test_REQ_015_auto_restarts_timing_after_failsafe(void)
{
    run_ms(HEADLAMP_MODE_ON, 0, false, 10);
    run_ms(HEADLAMP_MODE_AUTO, 1000, false, 1900);
    run_ms(HEADLAMP_MODE_AUTO, 1000, true, 10);
    TEST_ASSERT_TRUE(run_ms(HEADLAMP_MODE_AUTO, 1000, false, 1900));
    TEST_ASSERT_FALSE(run_ms(HEADLAMP_MODE_AUTO, 1000, false, 200));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_REQ_001_on_mode_turns_on);
    RUN_TEST(test_REQ_002_off_mode_turns_off);
    RUN_TEST(test_REQ_003_auto_turns_on_after_2s_dark);
    RUN_TEST(test_REQ_003_short_shadow_does_not_turn_on);
    RUN_TEST(test_REQ_003_bright_moment_restarts_dark_timer);
    RUN_TEST(test_REQ_004_auto_turns_off_after_2s_bright);
    RUN_TEST(test_REQ_004_dark_moment_restarts_bright_timer);
    RUN_TEST(test_REQ_004_middle_lux_keeps_state);
    RUN_TEST(test_REQ_015_failsafe_turns_on_in_every_mode);
    RUN_TEST(test_REQ_015_auto_restarts_timing_after_failsafe);
    return UNITY_END();
}
