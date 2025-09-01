/* WiFi_led_control (ESP-IDF v5.5) for Olimex ESP32-GATEWAY(-EA)
 * - Connects to Wi-Fi (STA)
 * - Starts a tiny HTTP server with / and /led?state=0|1
 * - Drives the on-board User LED (GPIO33 per Olimex pinout)
 */
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "app_wifi.h"
#include "app_httpd.h"
#include "driver/gpio.h"

#define OLIMEX_LED_GPIO 33   // ESP32-GATEWAY user LED (Rev.F and up)
#define LED_ACTIVE_HIGH 1    // Change to 0 if your board LED is active-low

void app_main(void)
{
    ESP_LOGI("app", "WiFi_led_control starting");
    ESP_ERROR_CHECK(wifi_init_sta());
    if (!wifi_wait_ip(30000)) {
        ESP_LOGE("app", "Wi-Fi failed to get IP within timeout");
        // Continue anyway to allow AP-less testing if needed
    }
    httpd_start_led_server(OLIMEX_LED_GPIO, LED_ACTIVE_HIGH);
    while (true) vTaskDelay(pdMS_TO_TICKS(1000));
}
