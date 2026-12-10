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

#include "wifi_enterprise.h"

#include <string.h>

static const char *const eap_types[] = { "peap", "ttls", "tls", "pwd", NULL };
static const char *const ocsp_values[] = { "none", "request", "require",
                                           "require-all", NULL };

static gboolean listed(const char *const *list, const char *value)
{
	for (; *list; list++)
	{
		if (g_strcmp0(*list, value) == 0)
		{
			return TRUE;
		}
	}

	return FALSE;
}

/*
 * A string member of the object, copied into *out. The connect schema does
 * not describe enterpriseSecurity, so a member of the wrong type is caught
 * here. An absent member leaves *out as it was.
 */
static gboolean get_string(jvalue_ref object, const char *key, char **out)
{
	jvalue_ref value = NULL;
	raw_buffer buf;

	if (!jobject_get_exists(object, j_cstr_to_buffer(key), &value))
	{
		return TRUE;
	}

	if (!jis_string(value))
	{
		return FALSE;
	}

	buf = jstring_get(value);
	g_free(*out);
	*out = g_strndup(buf.m_str, buf.m_len);
	jstring_free_buffer(buf);

	return TRUE;
}

static gboolean has_text(const char *value)
{
	return value != NULL && value[0] != '\0';
}

wifi_enterprise_result_t wifi_enterprise_parse(jvalue_ref enterprise,
                                               connection_settings_t *settings,
                                               const char **error)
{
	const char *dummy;
	jvalue_ref value = NULL;
	bool system_certificates = false;
	gsize i;

	if (error == NULL)
	{
		error = &dummy;
	}

	*error = NULL;

	if (enterprise == NULL || settings == NULL || !jis_object(enterprise))
	{
		*error = "enterpriseSecurity must be an object";
		return WIFI_ENTERPRISE_INVALID;
	}

	if (jobject_get_exists(enterprise, J_CSTR_TO_BUF("fastProvisioning"), &value) ||
	        jobject_get_exists(enterprise, J_CSTR_TO_BUF("pacFile"), &value))
	{
		*error = "This option is not implemented";
		return WIFI_ENTERPRISE_NOT_IMPLEMENTED;
	}

	const struct
	{
		const char *key;
		char **field;
	} strings[] =
	{
		{ "eapType", &settings->eap_type },
		{ "identity", &settings->identity },
		{ "anonymousIdentity", &settings->anonymous_identity },
		{ "passphrase", &settings->passphrase },
		{ "phase2", &settings->phase2 },
		{ "caCertFile", &settings->ca_cert_file },
		{ "domainSuffixMatch", &settings->domain_suffix_match },
		{ "ocsp", &settings->ocsp },
		{ "clientCertFile", &settings->client_cert_file },
		{ "privateKeyFile", &settings->private_key_file },
		{ "privateKeyPassphrase", &settings->private_key_passphrase },
	};

	for (i = 0; i < G_N_ELEMENTS(strings); i++)
	{
		if (!get_string(enterprise, strings[i].key, strings[i].field))
		{
			*error = "Invalid enterpriseSecurity: a value is not a string";
			return WIFI_ENTERPRISE_INVALID;
		}
	}

	if (jobject_get_exists(enterprise, J_CSTR_TO_BUF("useSystemCertificates"),
	                       &value))
	{
		if (!jis_boolean(value))
		{
			*error = "Invalid useSystemCertificates";
			return WIFI_ENTERPRISE_INVALID;
		}

		jboolean_get(value, &system_certificates);
	}

	if (!listed(eap_types, settings->eap_type))
	{
		*error = "Invalid eapType";
		return WIFI_ENTERPRISE_INVALID;
	}

	if (settings->ocsp != NULL && !listed(ocsp_values, settings->ocsp))
	{
		*error = "Invalid ocsp";
		return WIFI_ENTERPRISE_INVALID;
	}

	if (system_certificates)
	{
		if (has_text(settings->ca_cert_file))
		{
			*error = "useSystemCertificates and caCertFile are exclusive";
			return WIFI_ENTERPRISE_INVALID;
		}

		g_free(settings->ca_cert_file);
		settings->ca_cert_file = g_strdup(WIFI_SYSTEM_CA_BUNDLE);
	}

	/* A certificate is what EAP-TLS authenticates the user with. */
	if (g_strcmp0(settings->eap_type, "tls") == 0 &&
	        !has_text(settings->client_cert_file))
	{
		*error = "eapType tls needs a clientCertFile";
		return WIFI_ENTERPRISE_INVALID;
	}

	/* Only the tunnelled methods have an inner one. */
	if (has_text(settings->phase2) &&
	        g_strcmp0(settings->eap_type, "peap") != 0 &&
	        g_strcmp0(settings->eap_type, "ttls") != 0)
	{
		*error = "phase2 is only for eapType peap and ttls";
		return WIFI_ENTERPRISE_INVALID;
	}

	return WIFI_ENTERPRISE_OK;
}

static void set_or_remove(GKeyFile *keyfile, const gchar *group,
                          const char *key, const char *value)
{
	if (has_text(value))
	{
		g_key_file_set_string(keyfile, group, key, value);
	}
	else
	{
		g_key_file_remove_key(keyfile, group, key, NULL);
	}
}

gboolean wifi_enterprise_store(GKeyFile *keyfile, const gchar *group,
                               const connection_settings_t *settings)
{
	if (keyfile == NULL || group == NULL || settings == NULL ||
	        !has_text(settings->eap_type))
	{
		return FALSE;
	}

	g_key_file_set_string(keyfile, group, "Type", "wifi");
	g_key_file_set_string(keyfile, group, "Name", settings->ssid);
	g_key_file_set_string(keyfile, group, "Security", "ieee8021x");
	g_key_file_set_string(keyfile, group, "EAP", settings->eap_type);

	set_or_remove(keyfile, group, "Identity", settings->identity);
	set_or_remove(keyfile, group, "AnonymousIdentity",
	              settings->anonymous_identity);
	set_or_remove(keyfile, group, "CACertFile", settings->ca_cert_file);
	set_or_remove(keyfile, group, "DomainSuffixMatch",
	              settings->domain_suffix_match);
	/* "none" is connman's default; leave it out rather than write it. */
	set_or_remove(keyfile, group, "OCSP",
	              g_strcmp0(settings->ocsp, "none") == 0 ? NULL : settings->ocsp);
	set_or_remove(keyfile, group, "ClientCertFile", settings->client_cert_file);
	set_or_remove(keyfile, group, "PrivateKeyFile", settings->private_key_file);
	set_or_remove(keyfile, group, "PrivateKeyPassphrase",
	              settings->private_key_passphrase);
	set_or_remove(keyfile, group, "Phase2", settings->phase2);
	set_or_remove(keyfile, group, "Passphrase", settings->passphrase);

	return TRUE;
}
