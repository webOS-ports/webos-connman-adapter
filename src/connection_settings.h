// Copyright (c) 2012-2019 LG Electronics, Inc.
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

#ifndef CONNECTION_SETTINGS_H_
#define CONNECTION_SETTINGS_H_

#include <stdbool.h>

/*
 * What a connect request asks for. On its own, out of wifi_service.h, so the
 * parts that only fill it in or write it out can be built and tested without
 * luna.
 */
typedef struct connection_settings
{
	char *passkey;
	char *ssid;
	bool wpsmode;
	char *wpspin;
	bool hidden;
	bool store;
	/* 802.1X, see wifi_enterprise.h */
	char *identity;
	char *anonymous_identity;
	char *eap_type;
	char *ca_cert_file;
	char *domain_suffix_match;
	char *ocsp;
	char *client_cert_file;
	char *private_key_file;
	char *private_key_passphrase;
	char *phase2;
	char *passphrase;
} connection_settings_t;

#endif /* CONNECTION_SETTINGS_H_ */
