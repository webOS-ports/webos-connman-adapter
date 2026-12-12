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

#ifndef WIFI_ENTERPRISE_H_
#define WIFI_ENTERPRISE_H_

#include <glib.h>
#include <pbnjson.h>

#include "connection_settings.h"

/*
 * 802.1X (WPA2/WPA3-Enterprise) networks. connman only joins one it has a
 * provisioning file for, so connect's security.enterpriseSecurity is turned
 * into a group of such a file (wifi_<ssid>_ieee8021x.config). Kept free of
 * luna and D-Bus so it can be tested on its own.
 *
 * enterpriseSecurity, as Android's enterprise Wi-Fi dialog asks for it:
 *
 *   eapType               "peap", "ttls", "tls" or "pwd"           required
 *   identity              the user name
 *   anonymousIdentity     the outer identity of PEAP/TTLS
 *   passphrase            the password (not for tls)
 *   phase2                PEAP/TTLS inner method, e.g. "MSCHAPV2", "GTC",
 *                         "PAP", "MSCHAP"; left out: any
 *   useSystemCertificates true: check the server against the system CA
 *                         bundle (WIFI_SYSTEM_CA_BUNDLE)
 *   caCertFile            or a CA certificate file of its own
 *   domainSuffixMatch     the server certificate must be for this domain
 *                         or one under it
 *   ocsp                  "none", "request", "require" or "require-all"
 *   clientCertFile        tls: the user certificate (PEM or PKCS#12)
 *   privateKeyFile        tls: its key, if not in clientCertFile
 *   privateKeyPassphrase  the key's or the PKCS#12 bundle's passphrase
 *
 * fastProvisioning and pacFile (EAP-FAST) are refused as not implemented.
 */

#define WIFI_SYSTEM_CA_BUNDLE "/etc/ssl/certs/ca-certificates.crt"

typedef enum
{
	WIFI_ENTERPRISE_OK = 0,
	WIFI_ENTERPRISE_INVALID,
	WIFI_ENTERPRISE_NOT_IMPLEMENTED,
} wifi_enterprise_result_t;

/*
 * Fill in the 802.1X fields of settings from an enterpriseSecurity object.
 * On anything but WIFI_ENTERPRISE_OK, *error (if given) says what was wrong,
 * as static text for the luna reply; settings may be partly filled in.
 */
wifi_enterprise_result_t wifi_enterprise_parse(jvalue_ref enterprise,
                                               connection_settings_t *settings,
                                               const char **error);

/*
 * Write settings' 802.1X entries into the connman provisioning group, and
 * remove those it does not have, so a file written again for the same
 * network keeps nothing of what it said before. FALSE when settings has no
 * EAP type.
 */
gboolean wifi_enterprise_store(GKeyFile *keyfile, const gchar *group,
                               const connection_settings_t *settings);

#endif /* WIFI_ENTERPRISE_H_ */
