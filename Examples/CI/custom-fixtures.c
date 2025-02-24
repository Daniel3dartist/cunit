//
// Created by Ian Norton on 2025-02-24.
//
#include <stdio.h>
#include "custom-fixtures.h"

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