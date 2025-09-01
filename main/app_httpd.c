#include "app_httpd.h"
#include <stdio.h>
#include <string.h>
#include "esp_http_server.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "httpd_led";
static int s_led_gpio = 33;
static bool s_active_high = true;
static bool s_led_on = false;

static void set_led(bool on)
{
    s_led_on = on;
    int level = (s_active_high ? (on ? 1 : 0) : (on ? 0 : 1));
    gpio_set_level(s_led_gpio, level);
}

static esp_err_t root_get_handler(httpd_req_t *req)
{
    const char *tpl =
        "<!doctype html><html><head><meta charset='utf-8'><title>ESP32 LED</title></head>"
        "<body style='font-family:sans-serif'>"
        "<h1>LED is %s</h1>"
        "<p><a href='/led?state=1'>ON</a> | <a href='/led?state=0'>OFF</a></p>"
        "</body></html>";
    char buf[256];
    snprintf(buf, sizeof(buf), tpl, s_led_on ? "ON" : "OFF");
    httpd_resp_set_type(req, "text/html");
    return httpd_resp_send(req, buf, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t led_get_handler(httpd_req_t *req)
{
    char query[64] = {0};
    if (httpd_req_get_url_query_str(req, query, sizeof(query)) == ESP_OK) {
        char param[8];
        if (httpd_query_key_value(query, "state", param, sizeof(param)) == ESP_OK) {
            set_led(strcmp(param, "0") != 0);
        }
    }
    httpd_resp_set_status(req, "302 Found");
    httpd_resp_set_hdr(req, "Location", "/");
    return httpd_resp_send(req, NULL, 0);
}

void httpd_start_led_server(int led_gpio, bool active_high)
{
    s_led_gpio = led_gpio;
    s_active_high = active_high;
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << s_led_gpio,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io);
    set_led(false);

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;
    if (httpd_start(&server, &config) == ESP_OK) {
        httpd_uri_t uri_root = {
            .uri = "/",
            .method = HTTP_GET,
            .handler = root_get_handler,
            .user_ctx = NULL
        };
        httpd_register_uri_handler(server, &uri_root);

        httpd_uri_t uri_led = {
            .uri = "/led",
            .method = HTTP_GET,
            .handler = led_get_handler,
            .user_ctx = NULL
        };
        httpd_register_uri_handler(server, &uri_led);
        ESP_LOGI(TAG, "HTTP server started on port %d", config.server_port);
    } else {
        ESP_LOGE(TAG, "Failed to start HTTP server");
    }
}
