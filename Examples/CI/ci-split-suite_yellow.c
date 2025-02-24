#include "ci-split-suite_yellow.h"
#include "simple-fixtures.h"
#include "custom-fixtures.h"


CU_SUITE_SETUP() {
  fprintf(stderr, "open picnic box..\n");
  CU_UseFixture(&custom_suite_fixture);
  CU_UseFixture(&complex_custom_fixture.fixture);
  return CUE_SUCCESS;
}

static void test_yellow_jacket(void) {
  fprintf(stderr, "Buzz Buzz %d\n", complex_custom_fixture.fixture_number);
  fprintf(stderr, "%s", complex_custom_fixture.fixture_data);
  fprintf(stderr, "\n");
}

static void test_yellow_cheese(void) {
  fprintf(stderr, "Yum\n");
  fprintf(stderr, "%s", complex_custom_fixture.fixture_data);
  fprintf(stderr, "\n");
}

CU_CI_AUTO_SUITE(suite_yellow,
            CUNIT_CI_TEST(test_yellow_jacket),
            CUNIT_CI_TEST(test_yellow_cheese)
            )
