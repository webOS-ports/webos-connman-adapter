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
#include <stddef.h>
#include <string.h>

#include "errors.h"
#include "wifi_connect_error.h"

static const struct
{
	const char *connman_error;
	const char *message;
	unsigned int code;
} errors[] =
{
	{ "invalid-key", "The supplied password is incorrect",
	  WCA_API_ERROR_INVALID_KEY },
	/* 802.1X: the server turned down the identity, password or client
	 * certificate */
	{ "auth-failed", "The network did not accept the sign-in details",
	  WCA_API_ERROR_AUTH_FAILED },
	/* 802.1X: the server's certificate did not match the CA certificate
	 * or domain that was asked for */
	{ "certificate-failed", "The network's certificate could not be verified",
	  WCA_API_ERROR_CERTIFICATE_FAILED },
	{ "login-failed", "Login failed", WCA_API_ERROR_LOGIN_FAILED },
	{ "connect-failed", "Could not establish a connection to access point",
	  WCA_API_ERROR_CONNECT_FAILED },
	{ "dhcp-failed", "Could not retrieve a valid IP address by using DHCP",
	  WCA_API_ERROR_DHCP_FAILED },
	{ "pin-missing", "PIN is missing", WCA_API_ERROR_PIN_MISSING },
	{ "out-of-range", "Out of range", WCA_API_ERROR_OUT_OF_RANGE },
	{ "blocked", "Access point refused the connection",
	  WCA_API_ERROR_BLOCKED },
	{ "online-check-failed",
	  "Connected but the network has no internet access",
	  WCA_API_ERROR_ONLINE_CHECK_FAILED },
};

bool wifi_connect_error(const char *connman_error, const char **message,
                        unsigned int *code)
{
	size_t i;

	if (NULL == connman_error || NULL == message || NULL == code)
	{
		return false;
	}

	for (i = 0; i < sizeof(errors) / sizeof(errors[0]); i++)
	{
		if (0 == strcmp(connman_error, errors[i].connman_error))
		{
			*message = errors[i].message;
			*code = errors[i].code;
			return true;
		}
	}

	return false;
}
