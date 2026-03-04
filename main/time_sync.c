// main/time_sync.c
#include <time.h>
#include <sys/time.h>
#include "esp_log.h"
#include "esp_sntp.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "TIME";

static void time_sync_notification_cb(struct timeval *tv)
{
    ESP_LOGI(TAG, "SNTP time synced");
}

void time_sync_init_and_wait(void)
{
    // set timezone to Europe/Berlin (CET/CEST)
    setenv("TZ", "CET-1CEST,M3.5.0/02,M10.5.0/03", 1);
    tzset();

    esp_sntp_setoperatingmode(SNTP_OPMODE_POLL);
    esp_sntp_setservername(0, "pool.ntp.org");
    esp_sntp_set_time_sync_notification_cb(time_sync_notification_cb);
    esp_sntp_init();

    // wait until time is set (year >= 2024)
    for (int i = 0; i < 30; i++) {
        time_t now = 0;
        struct tm t = {0};
        time(&now);
        localtime_r(&now, &t);
        if (t.tm_year >= (2024 - 1900)) {
            char buf[64];
            strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S %Z", &t);
            ESP_LOGI(TAG, "Time: %s", buf);
            return;
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    ESP_LOGW(TAG, "Time not synced (timeout)");
}