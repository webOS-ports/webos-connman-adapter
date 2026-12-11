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
#include <string.h>

#include <glib.h>

#include "wifi_config_file.h"

bool wifi_config_file_matches(const char *pathname, const char *data,
                              size_t length)
{
	gchar *current = NULL;
	gsize current_length = 0;
	bool same;

	if (pathname == NULL || data == NULL)
		return false;

	if (!g_file_get_contents(pathname, &current, &current_length, NULL))
		return false;

	same = current_length == length && memcmp(current, data, length) == 0;

	g_free(current);
	return same;
}
