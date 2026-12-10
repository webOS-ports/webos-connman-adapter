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
 * connect's enterpriseSecurity, read into the settings and written out as
 * connman's provisioning group.
 */

#include <glib.h>
#include <string.h>

#include "wifi_enterprise.h"

#define GROUP "service_corp"

static jvalue_ref parse_json(const char *str)
{
	JSchemaInfo schemaInfo;
	jschema_info_init(&schemaInfo, jschema_all(), NULL, NULL);
	jvalue_ref obj = jdom_parse(j_cstr_to_buffer(str), DOMOPT_NOOPT,
	                            &schemaInfo);
	g_assert(!jis_null(obj));
	return obj;
}

static void settings_free(connection_settings_t *s)
{
	g_free(s->ssid);
	g_free(s->identity);
	g_free(s->anonymous_identity);
	g_free(s->eap_type);
	g_free(s->ca_cert_file);
	g_free(s->domain_suffix_match);
	g_free(s->ocsp);
	g_free(s->client_cert_file);
	g_free(s->private_key_file);
	g_free(s->private_key_passphrase);
	g_free(s->phase2);
	g_free(s->passphrase);
	g_free(s);
}

static wifi_enterprise_result_t parse(const char *json,
                                      connection_settings_t **out,
                                      const char **error)
{
	jvalue_ref obj = parse_json(json);
	connection_settings_t *s = g_new0(connection_settings_t, 1);
	wifi_enterprise_result_t r;

	s->ssid = g_strdup("corp");
	r = wifi_enterprise_parse(obj, s, error);
	j_release(&obj);

	if (out)
	{
		*out = s;
	}
	else
	{
		settings_free(s);
	}

	return r;
}

static char *stored(GKeyFile *kf, const char *key)
{
	return g_key_file_get_string(kf, GROUP, key, NULL);
}

#define assert_stored(kf, key, expected) do { \
		char *v_ = stored(kf, key); \
		g_assert_cmpstr(v_, ==, expected); \
		g_free(v_); \
	} while (0)

/* What Android's dialog sends for a typical eduroam-style PEAP network */
static void test_peap_system_ca(void)
{
	connection_settings_t *s = NULL;
	const char *error = NULL;
	GKeyFile *kf = g_key_file_new();

	g_assert_cmpint(parse("{\"eapType\":\"peap\",\"phase2\":\"MSCHAPV2\","
	                      "\"identity\":\"alice@example.org\","
	                      "\"anonymousIdentity\":\"anonymous@example.org\","
	                      "\"passphrase\":\"s3cret\",\"useSystemCertificates\":true,"
	                      "\"domainSuffixMatch\":\"radius.example.org\","
	                      "\"ocsp\":\"request\"}", &s, &error),
	                ==, WIFI_ENTERPRISE_OK);
	g_assert_null(error);
	g_assert_cmpstr(s->ca_cert_file, ==, WIFI_SYSTEM_CA_BUNDLE);

	g_assert_true(wifi_enterprise_store(kf, GROUP, s));
	assert_stored(kf, "Type", "wifi");
	assert_stored(kf, "Name", "corp");
	assert_stored(kf, "Security", "ieee8021x");
	assert_stored(kf, "EAP", "peap");
	assert_stored(kf, "Phase2", "MSCHAPV2");
	assert_stored(kf, "Identity", "alice@example.org");
	assert_stored(kf, "AnonymousIdentity", "anonymous@example.org");
	assert_stored(kf, "Passphrase", "s3cret");
	assert_stored(kf, "CACertFile", WIFI_SYSTEM_CA_BUNDLE);
	assert_stored(kf, "DomainSuffixMatch", "radius.example.org");
	assert_stored(kf, "OCSP", "request");
	assert_stored(kf, "ClientCertFile", NULL);

	g_key_file_free(kf);
	settings_free(s);
}

static void test_tls(void)
{
	connection_settings_t *s = NULL;
	GKeyFile *kf = g_key_file_new();

	g_assert_cmpint(parse("{\"eapType\":\"tls\",\"identity\":\"bob\","
	                      "\"caCertFile\":\"/media/internal/ca.pem\","
	                      "\"clientCertFile\":\"/media/internal/bob.p12\","
	                      "\"privateKeyPassphrase\":\"pw\",\"ocsp\":\"none\"}",
	                      &s, NULL),
	                ==, WIFI_ENTERPRISE_OK);

	g_assert_true(wifi_enterprise_store(kf, GROUP, s));
	assert_stored(kf, "EAP", "tls");
	assert_stored(kf, "ClientCertFile", "/media/internal/bob.p12");
	assert_stored(kf, "PrivateKeyPassphrase", "pw");
	assert_stored(kf, "CACertFile", "/media/internal/ca.pem");
	/* "none" is the default and not written */
	assert_stored(kf, "OCSP", NULL);
	assert_stored(kf, "Phase2", NULL);

	g_key_file_free(kf);
	settings_free(s);
}

static void test_pwd(void)
{
	g_assert_cmpint(parse("{\"eapType\":\"pwd\",\"identity\":\"carol\","
	                      "\"passphrase\":\"pw\"}", NULL, NULL),
	                ==, WIFI_ENTERPRISE_OK);
}

/* A file written again for the same network keeps nothing it said before */
static void test_rewrite_removes_old_keys(void)
{
	connection_settings_t *s = NULL;
	GKeyFile *kf = g_key_file_new();

	g_assert_cmpint(parse("{\"eapType\":\"ttls\",\"phase2\":\"PAP\","
	                      "\"identity\":\"dave\",\"passphrase\":\"pw\","
	                      "\"anonymousIdentity\":\"anon\","
	                      "\"domainSuffixMatch\":\"example.org\"}", &s, NULL),
	                ==, WIFI_ENTERPRISE_OK);
	g_assert_true(wifi_enterprise_store(kf, GROUP, s));
	settings_free(s);

	g_assert_cmpint(parse("{\"eapType\":\"ttls\",\"identity\":\"dave\","
	                      "\"passphrase\":\"pw\"}", &s, NULL),
	                ==, WIFI_ENTERPRISE_OK);
	g_assert_true(wifi_enterprise_store(kf, GROUP, s));
	assert_stored(kf, "AnonymousIdentity", NULL);
	assert_stored(kf, "DomainSuffixMatch", NULL);
	assert_stored(kf, "Phase2", NULL);
	assert_stored(kf, "Identity", "dave");

	g_key_file_free(kf);
	settings_free(s);
}

static void test_refused(void)
{
	static const struct
	{
		const char *json;
		wifi_enterprise_result_t result;
	} cases[] =
	{
		{ "{}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"leap\"}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":7}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"peap\",\"identity\":[\"x\"]}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"peap\",\"ocsp\":\"maybe\"}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"peap\",\"useSystemCertificates\":\"yes\"}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"peap\",\"useSystemCertificates\":true,"
		  "\"caCertFile\":\"/x.pem\"}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"tls\",\"identity\":\"x\"}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"pwd\",\"phase2\":\"MSCHAPV2\"}", WIFI_ENTERPRISE_INVALID },
		{ "{\"eapType\":\"peap\",\"pacFile\":\"/x\"}", WIFI_ENTERPRISE_NOT_IMPLEMENTED },
		{ "{\"eapType\":\"peap\",\"fastProvisioning\":1}", WIFI_ENTERPRISE_NOT_IMPLEMENTED },
		{ "[]", WIFI_ENTERPRISE_INVALID },
	};
	gsize i;

	for (i = 0; i < G_N_ELEMENTS(cases); i++)
	{
		const char *error = NULL;

		if (g_test_verbose())
		{
			g_printerr("%s\n", cases[i].json);
		}

		g_assert_cmpint(parse(cases[i].json, NULL, &error), ==, cases[i].result);
		g_assert_nonnull(error);
	}
}

static void test_store_needs_eap(void)
{
	connection_settings_t s = { 0 };
	GKeyFile *kf = g_key_file_new();

	g_assert_false(wifi_enterprise_store(kf, GROUP, &s));
	g_assert_false(wifi_enterprise_store(NULL, GROUP, &s));
	g_key_file_free(kf);
}

int main(int argc, char **argv)
{
	g_test_init(&argc, &argv, NULL);

	g_test_add_func("/enterprise/peap-system-ca", test_peap_system_ca);
	g_test_add_func("/enterprise/tls", test_tls);
	g_test_add_func("/enterprise/pwd", test_pwd);
	g_test_add_func("/enterprise/rewrite", test_rewrite_removes_old_keys);
	g_test_add_func("/enterprise/refused", test_refused);
	g_test_add_func("/enterprise/store-needs-eap", test_store_needs_eap);

	return g_test_run();
}
