//
// Created by Ian Norton on 2025-02-24.
//
#include <stdio.h>
#include "custom-fixtures.h"

#include <stdlib.h>
#include <time.h>

static void setup_color() {
  printf("\n\t****Begin Green Session!\n");
}

static void reset_color() {
    printf("\n\t****End Green Session.\n");
}


CU_Fixture custom_session_color = {
    "custom color fixture",
    CU_ScopeSession,
    setup_color,
    reset_color,
    };

static void begin_suite(void) {
  CU_Suite *cur_suite = CU_get_current_suite();
  printf("\n\t\t Begin fixture for Suite %s\n", cur_suite->pName);
}

static void end_suite(void) {
    CU_Suite *cur_suite = CU_get_current_suite();
    printf("\n\t\t End fixture for Suite %s\n", cur_suite->pName);
}

CU_Fixture custom_suite_fixture = {
    "custom suite fixture",
    CU_ScopeSuite,
    begin_suite,
    end_suite,
    };

static void begin_complex_fixture(void) {
    static char buffer[1024];
    srand(time(NULL));
    complex_custom_fixture.fixture_number = rand() % 100;
    complex_custom_fixture.fixture_data = buffer;
    snprintf(buffer, sizeof(buffer), "there are %d cats", rand() % 10);
}

static void end_complex_fixture(void) {

}

// a more complex example, this fixture stores and cleans up some
// data used by tests
ComplexCustomFixture complex_custom_fixture = {
    0,
    NULL,
    {
        "my complex fixture",
        CU_ScopeSuite,
        begin_complex_fixture,
        end_complex_fixture,
    }
};