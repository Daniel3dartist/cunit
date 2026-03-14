/*
 *  CUnit - A Unit testing framework library for C.
 *  Copyright (C) 2001       Anil Kumar
 *  Copyright (C) 2004-2006  Anil Kumar, Jerry St.Clair
 *  Copyright (C) 2019-      Ian Norton
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

/*
 * Internal functions for rendering a JUnit XML report file once all tests are completed
 */

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "CUnit/Automated.h"
#include "CUnit/AutomatedJUnitXml.h"
#include "CUnit/TestDB.h"
#include "CUnit/Util.h"
#include <stdlib.h>
#include <assert.h>

#define _DEFAULT_REPORT_SIZE 512

static int count_suite_init_errors(CU_pSuite pSuite) {
  return CU_count_test_failures(pSuite->pCleanupFuncTest) + CU_count_test_failures(pSuite->pInitializeFuncTest);
}

static int count_all_init_errors(CU_pTestRegistry pTestRegistry) {
  CU_pSuite s = pTestRegistry->pSuite;
  int n = 0;
  while (s) {
    n += count_suite_init_errors(s);
    s = s->pNext;
  }
  return n;
}

static int count_suite_init_funcs(CU_pSuite pSuite) {
  int n = 0;
  if (pSuite) {
    if (pSuite->pInitializeFuncTest) n++;
    if (pSuite->pCleanupFuncTest) n++;
  }
  return n;
}

static int count_all_init_funcs(CU_pTestRegistry pTestRegistry) {
  int n = 0;
  if (pTestRegistry) {
    CU_pSuite s = pTestRegistry->pSuite;
    while (s) {
      n += count_suite_init_funcs(s);
      s = s->pNext;
    }
  }
  return n;
}

static void format_testcase(CU_dstr *dst, const char *esc_name, CU_pSuite suite, CU_pTest test) {
  char *esc_test_name = CU_escape_string(test->pName);
  CU_pFailureRecord failure = NULL;
  CU_dstr_putf(dst,
             "    <testcase classname=\"%s.%s\" name=\"%s\" time=\"%f\">\n",
             CU_automated_package_name_get(),
             esc_name,
             esc_test_name,
             CU_get_test_duration(test)
  );

  if (test->fSkipped || suite->fSkipped) {
    char *skipreason = NULL;
    if (suite->fSkipped) {
      if (suite->pSkipReason)
        skipreason = CU_escape_string(suite->pSkipReason);
      CU_dstr_puts(dst, "      <skipped reason=\"suite skipped\">");
      CU_dstr_putf(dst,
                 "Function: %s\n"
                 "File: %s\n"
                 "Line: %u\n",
                 suite->pSkipFunction,
                 suite->pSkipFile,
                 suite->uiSkipLine
      );
    } else {
      if (test->pSkipReason)
        skipreason = CU_escape_string(test->pSkipReason);
      CU_dstr_puts(dst, "      <skipped reason=\"test skipped\">");
      CU_dstr_putf(dst,
                 "Function: %s\n"
                 "File: %s\n"
                 "Line: %u\n",
                 test->pSkipFunction,
                 test->pSkipFile,
                 test->uiSkipLine
      );
    }
    if (skipreason)
      CU_dstr_puts(dst, skipreason);
    free(skipreason);
    CU_dstr_puts(dst, "      </skipped>\n");
  }

  while ((failure = CU_iterate_test_failures(test, failure))) {
    /* add each failure */
    CU_dstr failure_msg = {0};
    char *tmp_failure = NULL;
    CU_dstr_init(&failure_msg, _DEFAULT_REPORT_SIZE);
    CU_always_assert(failure);
    switch (failure->type) {
      case CUF_SuiteCleanupFailed:
        CU_dstr_putf(&failure_msg, "%s Suite-wide cleanup failed", suite->pName);
        break;
      case CUF_SuiteInitFailed:
        CU_dstr_putf(&failure_msg, "%s Suite-wide setup failed", suite->pName);
        break;
      case CUF_AssertFailed:
        CU_dstr_putf(&failure_msg,
                   "Function: %s\n"
                   "File: %s\n"
                   "Line: %u\n"
                   "Assertion Failed:\n"
                   "Condition: '%s'\n\n",
                   failure->strFunction,
                   failure->strFileName,
                   failure->uiLineNumber,
                   failure->strCondition
        );
        break;
      default:
        break;
    }
    tmp_failure = CU_escape_string(failure_msg.buf);
    CU_dstr_putf(dst, "      <failure>%s</failure>\n", tmp_failure);
    free(tmp_failure);
    CU_dstr_reset(&failure_msg);
  }

  CU_dstr_puts(dst, "    </testcase>\n");
  free(esc_test_name);

}

CU_EXPORT void CU_automated_render_junit(char** outstr, const char* filename) {
  CU_always_assert(outstr && "No destination pointer");
  *outstr = NULL;
  CU_pRunSummary summary = CU_get_run_summary();
  CU_pTestRegistry registry = CU_get_registry();
  CU_pSuite suite = registry->pSuite;
  if (summary) {
    CU_dstr dst = {0};
    char *esc_name = CU_escape_string(filename);
    int all_errors = count_all_init_errors(registry);
    int all_failures = all_errors + CU_count_all_failures(registry);
    int all_tests = CU_count_all_tests(registry) + count_all_init_funcs(registry);

    CU_dstr_init(&dst, _DEFAULT_REPORT_SIZE);
    CU_dstr_puts(&dst, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    CU_dstr_putf(&dst,
            "<testsuites errors=\"%d\" failures=\"%d\" tests=\"%d\" name=\"%s\" time=\"%f\">\n",
            all_errors,
            all_failures,
            all_tests,
            esc_name,
            summary->ElapsedTime
            );
    free(esc_name);

    /* iterate through all suites */
    while (suite) {
      if (!CU_is_suite_filtered(suite)) {
        CU_pTest test = suite->pTest;
        int errors = count_suite_init_errors(suite);
        int test_count = CU_count_suite_tests(suite) + count_suite_init_funcs(suite);
        int test_failures = errors + CU_count_suite_failures(suite);
        esc_name = CU_escape_string(suite->pName);
        CU_dstr_putf(&dst,
                   "  <testsuite errors=\"%d\" failures=\"%d\" tests=\"%d\" name=\"%s\" time=\"%f\">\n",
                   errors,
                   test_failures,
                   test_count,
                   esc_name,
                   CU_get_suite_duration(suite)
        );

        /* record suite setup */
        if (suite->pInitializeFuncTest) format_testcase(&dst, esc_name, suite, suite->pInitializeFuncTest);

        /* iterate through all the tests */
        while (test) {
          if (!CU_is_test_filtered(test)) {
            format_testcase(&dst, esc_name, suite, test);
          }
          test = test->pNext;
        }

        /* record suite cleanup */
        if (suite->pCleanupFuncTest) format_testcase(&dst, esc_name, suite, suite->pCleanupFuncTest);

        CU_dstr_puts(&dst, "  </testsuite>\n");
        free(esc_name);
      }
      suite = suite->pNext;
    }

    CU_dstr_puts(&dst, "</testsuites>\n");
    *outstr = CU_dstr_release(&dst);
  }
}


CU_EXPORT void CU_automated_finish_junit(const char* filename)
{
  char* reportXml = NULL;
  FILE* outfile = fopen(filename, "w");
  if (!outfile) {
    CU_set_error(CUE_FOPEN_FAILED);
  } else {
    CU_automated_render_junit(&reportXml, filename);

    fputs(reportXml, outfile);

    if (fclose(outfile)) {
      CU_set_error(CUE_FCLOSE_FAILED);
    }
    free(reportXml);
  }
}
