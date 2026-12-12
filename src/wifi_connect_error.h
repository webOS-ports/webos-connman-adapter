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
#ifndef WIFI_CONNECT_ERROR_H_
#define WIFI_CONNECT_ERROR_H_

#include <stdbool.h>

/*
 * What connect replies when connman puts the service in "failure": the
 * service's Error property turned into a message and an API error code.
 * Returns false, and leaves both untouched, for an error it does not know.
 */
bool wifi_connect_error(const char *connman_error, const char **message,
                        unsigned int *code);

#endif /* WIFI_CONNECT_ERROR_H_ */
