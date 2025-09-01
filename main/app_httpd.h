#pragma once
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void httpd_start_led_server(int led_gpio, bool active_high);

#ifdef __cplusplus
}
#endif
