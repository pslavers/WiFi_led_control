#pragma once
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t wifi_init_sta(void);
/* Blocks until IP acquired or timeout_ms elapsed. timeout_ms=0 waits forever. */
bool wifi_wait_ip(uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif
