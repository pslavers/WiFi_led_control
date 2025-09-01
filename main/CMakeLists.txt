idf_component_register(
    SRCS
        "main.c"
        "app_wifi.c"
        "app_httpd.c"
    INCLUDE_DIRS "."
    REQUIRES
        esp_wifi
        esp_netif
        esp_event
        nvs_flash
        esp_http_server
        driver
        log
)
