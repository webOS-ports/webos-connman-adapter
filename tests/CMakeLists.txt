# Unit tests. Built as part of the normal build; run them with
# `ctest` (or execute the binaries directly / on the target device).

add_executable(test-ssid-conversion test-ssid-conversion.c
            ${CMAKE_SOURCE_DIR}/src/utils.c)
target_link_libraries(test-ssid-conversion ${GLIB2_LDFLAGS})
add_test(NAME ssid-conversion COMMAND test-ssid-conversion)

add_executable(test-bss-info test-bss-info.c
            ${CMAKE_SOURCE_DIR}/src/bss_info.c)
target_link_libraries(test-bss-info ${GLIB2_LDFLAGS})
add_test(NAME bss-info COMMAND test-bss-info)

add_executable(test-utils test-utils.c
            ${CMAKE_SOURCE_DIR}/src/utils.c)
target_link_libraries(test-utils ${GLIB2_LDFLAGS})
add_test(NAME utils COMMAND test-utils)

add_executable(test-json-utils test-json-utils.c
            ${CMAKE_SOURCE_DIR}/src/json_utils.c)
target_link_libraries(test-json-utils ${GLIB2_LDFLAGS} ${PBNJSON_C_LDFLAGS})
add_test(NAME json-utils COMMAND test-json-utils)

add_executable(test-wifi-hwaddr test-wifi-hwaddr.c
            ${CMAKE_SOURCE_DIR}/src/wifi_hwaddr.c)
target_link_libraries(test-wifi-hwaddr ${GLIB2_LDFLAGS})
add_test(NAME wifi-hwaddr COMMAND test-wifi-hwaddr)

add_executable(test-wifi-secret test-wifi-secret.c
            ${CMAKE_SOURCE_DIR}/src/wifi_secret.c)
target_link_libraries(test-wifi-secret ${GLIB2_LDFLAGS})
add_test(NAME wifi-secret COMMAND test-wifi-secret)

add_executable(test-wifi-enterprise test-wifi-enterprise.c
            ${CMAKE_SOURCE_DIR}/src/wifi_enterprise.c)
target_link_libraries(test-wifi-enterprise ${GLIB2_LDFLAGS} ${PBNJSON_C_LDFLAGS})
add_test(NAME wifi-enterprise COMMAND test-wifi-enterprise)

add_executable(test-wifi-connect-error test-wifi-connect-error.c
            ${CMAKE_SOURCE_DIR}/src/wifi_connect_error.c)
target_link_libraries(test-wifi-connect-error ${GLIB2_LDFLAGS})
add_test(NAME wifi-connect-error COMMAND test-wifi-connect-error)

add_executable(test-wifi-config-file test-wifi-config-file.c
            ${CMAKE_SOURCE_DIR}/src/wifi_config_file.c)
target_link_libraries(test-wifi-config-file ${GLIB2_LDFLAGS})
add_test(NAME wifi-config-file COMMAND test-wifi-config-file)
