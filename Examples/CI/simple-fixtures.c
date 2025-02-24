//
// CUnit example created by inb on 24/02/25.
//

#include "simple-fixtures.h"
#include "stdio.h"

/* the most basic kind of fixture, very simple functions used to bracket tests */
static void setup_session(void) {
  fprintf(stderr, "\n\t\t >> Begin Session!\n");
}

static void reset_session(void) {
  fprintf(stderr, "\n\t\t  < End Session.\n");
}

/* expose this for tests as an extern */
CU_Fixture custom_session_fixture = {
  "custom session fixture",
  CU_ScopeSession, // session scoped fixtures are setup on first use, and torn down at the end of all tests
  setup_session,
  reset_session,
};

/* a slightly more complex suite-level fixture, that is setup when first used and cleared at the end of the current
 * suite */
static void begin_suite(void) {
  CU_Suite *cur_suite = CU_get_current_suite();
  fprintf(stderr,"\n\t\t >> Begin fixture for Suite %s\n", cur_suite->pName);
}

static void end_suite(void) {
  CU_Suite *cur_suite = CU_get_current_suite();
  fprintf(stderr,"\n\t\t  < End fixture for Suite %s\n", cur_suite->pName);
}

/*
 * Below is an example of how to use values defined by a fixture and read them from tests.
 */

CU_Fixture custom_suite_fixture = {
  "custom suite fixture",
  CU_ScopeSuite,  // suite scoped fixtures are setup on first use, and reset at the end of the current suite
  begin_suite,
  end_suite,
};
