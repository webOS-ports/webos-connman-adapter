// Copyright (c) 2026 Herman van Hazendonk <github.com@herrie.org>
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
// SPDX-License-Identifier: Apache-2.0
/*
 * connman's Error for a failed service, as connect reports it.
 */

#include <glib.h>

#include "errors.h"
#include "wifi_connect_error.h"

static void test_known(void)
{
	static const struct
	{
		const char *error;
		unsigned int code;
	} cases[] =
	{
		{ "invalid-key", WCA_API_ERROR_INVALID_KEY },
		{ "auth-failed", WCA_API_ERROR_AUTH_FAILED },
		{ "certificate-failed", WCA_API_ERROR_CERTIFICATE_FAILED },
		{ "login-failed", WCA_API_ERROR_LOGIN_FAILED },
		{ "connect-failed", WCA_API_ERROR_CONNECT_FAILED },
		{ "dhcp-failed", WCA_API_ERROR_DHCP_FAILED },
		{ "pin-missing", WCA_API_ERROR_PIN_MISSING },
		{ "out-of-range", WCA_API_ERROR_OUT_OF_RANGE },
		{ "blocked", WCA_API_ERROR_BLOCKED },
		{ "online-check-failed", WCA_API_ERROR_ONLINE_CHECK_FAILED },
	};
	gsize i;

	for (i = 0; i < G_N_ELEMENTS(cases); i++)
	{
		const char *message = NULL;
		unsigned int code = 0;

		g_assert_true(wifi_connect_error(cases[i].error, &message, &code));
		g_assert_cmpuint(code, ==, cases[i].code);
		g_assert_nonnull(message);
		g_assert_cmpstr(message, !=, "");
	}
}

/* The two 802.1X failures say what to fix, not that the AP is unreachable. */
static void test_enterprise_messages(void)
{
	const char *message = NULL;
	unsigned int code = 0;

	g_assert_true(wifi_connect_error("auth-failed", &message, &code));
	g_assert_cmpstr(message, ==,
	                "The network did not accept the sign-in details");

	g_assert_true(wifi_connect_error("certificate-failed", &message, &code));
	g_assert_cmpstr(message, ==,
	                "The network's certificate could not be verified");
}

static void test_unknown_keeps_default(void)
{
	const char *message = "Unknown error";
	unsigned int code = WCA_API_ERROR_UNKNOWN;

	g_assert_false(wifi_connect_error("something-new", &message, &code));
	g_assert_false(wifi_connect_error(NULL, &message, &code));
	g_assert_false(wifi_connect_error("", &message, &code));
	g_assert_cmpstr(message, ==, "Unknown error");
	g_assert_cmpuint(code, ==, WCA_API_ERROR_UNKNOWN);

	g_assert_false(wifi_connect_error("auth-failed", NULL, &code));
	g_assert_false(wifi_connect_error("auth-failed", &message, NULL));
	g_assert_cmpuint(code, ==, WCA_API_ERROR_UNKNOWN);
}

int main(int argc, char **argv)
{
	g_test_init(&argc, &argv, NULL);

	g_test_add_func("/connect-error/known", test_known);
	g_test_add_func("/connect-error/enterprise", test_enterprise_messages);
	g_test_add_func("/connect-error/unknown", test_unknown_keeps_default);

	return g_test_run();
}
