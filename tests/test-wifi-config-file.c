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
 * Whether a provisioning file already holds what would be written to it.
 */

#include <string.h>

#include <glib.h>
#include <glib/gstdio.h>

#include "wifi_config_file.h"

static const char config[] =
	"[service_LT]\nType=wifi\nName=LT\nSecurity=ieee8021x\nEAP=peap\n";

static gchar *dir;

static gchar *write_file(const char *name, const char *data)
{
	gchar *path = g_build_filename(dir, name, NULL);

	g_assert_true(g_file_set_contents(path, data, -1, NULL));
	return path;
}

static void test_same(void)
{
	gchar *path = write_file("same.config", config);

	g_assert_true(wifi_config_file_matches(path, config, strlen(config)));

	g_unlink(path);
	g_free(path);
}

static void test_changed(void)
{
	gchar *path = write_file("changed.config", config);
	gchar *other = g_strdup(config);

	/* One byte different: EAP=ttls is the same length as EAP=peap. */
	memcpy(strstr(other, "peap"), "ttls", 4);
	g_assert_false(wifi_config_file_matches(path, other, strlen(other)));

	/* What is saved, and more. */
	gchar *longer = g_strconcat(config, "Phase2=MSCHAPV2\n", NULL);
	g_assert_false(wifi_config_file_matches(path, longer, strlen(longer)));

	/* Only the start of what is saved. */
	g_assert_false(wifi_config_file_matches(path, config, strlen(config) - 1));

	g_free(longer);
	g_free(other);
	g_unlink(path);
	g_free(path);
}

static void test_not_saved(void)
{
	gchar *path = g_build_filename(dir, "missing.config", NULL);

	g_assert_false(wifi_config_file_matches(path, config, strlen(config)));
	g_assert_false(wifi_config_file_matches(NULL, config, strlen(config)));
	g_assert_false(wifi_config_file_matches(path, NULL, 0));

	g_free(path);
}

int main(int argc, char *argv[])
{
	int ret;

	g_test_init(&argc, &argv, NULL);
	dir = g_dir_make_tmp("test-wifi-config-file-XXXXXX", NULL);
	g_assert_nonnull(dir);

	g_test_add_func("/wifi-config-file/same", test_same);
	g_test_add_func("/wifi-config-file/changed", test_changed);
	g_test_add_func("/wifi-config-file/not-saved", test_not_saved);

	ret = g_test_run();
	g_rmdir(dir);
	g_free(dir);
	return ret;
}
