#include "unity.h"
#include "unity_internals.h"

void setUp(void) {}
void tearDown(void) {}

void will_fail() {
    TEST_ASSERT_TRUE(false);
}

int main() {
    UNITY_BEGIN();

    RUN_TEST(will_fail);

    return UNITY_END();
}
