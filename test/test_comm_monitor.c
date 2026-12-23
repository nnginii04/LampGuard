#include "comm_monitor.h"
#include "unity.h"

static CommMonitor_t comm;

void setUp(void) { CommMonitor_Init(&comm); }
void tearDown(void) {}

static bool silent_ms(unsigned ms)
{
    bool failsafe = comm.failsafe;
    for (unsigned t = 0; t < ms; t += 10U) {
        failsafe = CommMonitor_Step(&comm, COMM_RX_NONE);
    }
    return failsafe;
}

static void test_REQ_014_timeout_after_last_command(void)
{
    CommMonitor_Step(&comm, COMM_RX_VALID);
    TEST_ASSERT_FALSE(silent_ms(480));
    TEST_ASSERT_TRUE(silent_ms(40));
}

static void test_REQ_014_timeout_without_first_command(void)
{
    TEST_ASSERT_FALSE(silent_ms(480));
    TEST_ASSERT_TRUE(silent_ms(40));
}

static void test_REQ_014_valid_command_restarts_timer(void)
{
    silent_ms(480);
    CommMonitor_Step(&comm, COMM_RX_VALID);
    TEST_ASSERT_FALSE(silent_ms(480));
}

static void test_REQ_014_invalid_commands_do_not_restart_timer(void)
{
    bool failsafe = false;
    for (int i = 0; i < 52; i++) {
        failsafe = CommMonitor_Step(&comm, COMM_RX_INVALID);
    }
    TEST_ASSERT_TRUE(failsafe);
}

static void test_REQ_016_recovers_on_third_valid_command(void)
{
    silent_ms(1000);
    TEST_ASSERT_TRUE(CommMonitor_Step(&comm, COMM_RX_VALID));
    TEST_ASSERT_TRUE(silent_ms(90));
    TEST_ASSERT_TRUE(CommMonitor_Step(&comm, COMM_RX_VALID));
    TEST_ASSERT_TRUE(silent_ms(90));
    TEST_ASSERT_FALSE(CommMonitor_Step(&comm, COMM_RX_VALID));
}

static void test_REQ_016_invalid_command_breaks_the_sequence(void)
{
    silent_ms(1000);
    CommMonitor_Step(&comm, COMM_RX_VALID);
    CommMonitor_Step(&comm, COMM_RX_VALID);
    CommMonitor_Step(&comm, COMM_RX_INVALID);
    TEST_ASSERT_TRUE(CommMonitor_Step(&comm, COMM_RX_VALID));
    TEST_ASSERT_TRUE(CommMonitor_Step(&comm, COMM_RX_VALID));
    TEST_ASSERT_FALSE(CommMonitor_Step(&comm, COMM_RX_VALID));
}

static void test_REQ_016_timeout_breaks_the_sequence(void)
{
    silent_ms(1000);
    CommMonitor_Step(&comm, COMM_RX_VALID);
    CommMonitor_Step(&comm, COMM_RX_VALID);
    silent_ms(520);
    TEST_ASSERT_TRUE(CommMonitor_Step(&comm, COMM_RX_VALID));
}

static void test_REQ_016_second_outage_needs_three_commands_again(void)
{
    silent_ms(1000);
    for (int i = 0; i < 3; i++) {
        CommMonitor_Step(&comm, COMM_RX_VALID);
    }
    TEST_ASSERT_TRUE(silent_ms(520));
    TEST_ASSERT_TRUE(CommMonitor_Step(&comm, COMM_RX_VALID));
    TEST_ASSERT_TRUE(CommMonitor_Step(&comm, COMM_RX_VALID));
    TEST_ASSERT_FALSE(CommMonitor_Step(&comm, COMM_RX_VALID));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_REQ_014_timeout_after_last_command);
    RUN_TEST(test_REQ_014_timeout_without_first_command);
    RUN_TEST(test_REQ_014_valid_command_restarts_timer);
    RUN_TEST(test_REQ_014_invalid_commands_do_not_restart_timer);
    RUN_TEST(test_REQ_016_recovers_on_third_valid_command);
    RUN_TEST(test_REQ_016_invalid_command_breaks_the_sequence);
    RUN_TEST(test_REQ_016_timeout_breaks_the_sequence);
    RUN_TEST(test_REQ_016_second_outage_needs_three_commands_again);
    return UNITY_END();
}
