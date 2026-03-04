#include <stdio.h>
#include <string.h>
#include <time.h>
#include "esp_log.h"
#include "mqtt_client.h"
#include "secrets.h"

static const char *TAG = "MQTTLOG";
static esp_mqtt_client_handle_t s_client;

static FILE *s_fp = NULL;
static int s_open_hour = -1; // 0..23
static char s_path[128];

static void open_hour_file_if_needed(void)
{
    time_t now = 0;
    struct tm t = {0};
    time(&now);
    localtime_r(&now, &t);

    if (s_fp && t.tm_hour == s_open_hour) return;

    if (s_fp) {
        fflush(s_fp);
        fclose(s_fp);
        s_fp = NULL;
    }

    // /sdcard/mqtt_YYYYMMDD_HH.jsonl
    snprintf(s_path, sizeof(s_path),
             "/sdcard/mqtt_%04d%02d%02d_%02d.jsonl",
             t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour);

    s_fp = fopen(s_path, "a");
    if (!s_fp) {
        ESP_LOGE(TAG, "Failed to open %s", s_path);
        s_open_hour = -1;
        return;
    }

    s_open_hour = t.tm_hour;
    ESP_LOGI(TAG, "Logging to %s", s_path);
}

static void log_line(const char *topic, int topic_len, const char *data, int data_len)
{
    open_hour_file_if_needed();
    if (!s_fp) return;

    time_t now = 0;
    struct tm t = {0};
    time(&now);
    localtime_r(&now, &t);

    char ts[40];
    strftime(ts, sizeof(ts), "%Y-%m-%dT%H:%M:%S%z", &t);

    // NOTE: we store payload as a JSON string; it will escape quotes minimally by replacing " with '
    // (good enough for most sensor payloads; can be improved later)
    char tmp[256];
    int n = data_len < (int)sizeof(tmp) - 1 ? data_len : (int)sizeof(tmp) - 1;
    memcpy(tmp, data, n);
    tmp[n] = 0;
    for (int i = 0; i < n; i++) {
        if (tmp[i] == '"') tmp[i] = '\'';
        if (tmp[i] == '\n' || tmp[i] == '\r') tmp[i] = ' ';
    }

    fprintf(s_fp,
            "{\"ts\":\"%s\",\"topic\":\"%.*s\",\"data\":\"%s\"}\n",
            ts, topic_len, topic, tmp);

    fflush(s_fp);
}

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = (esp_mqtt_event_handle_t)event_data;

    switch ((esp_mqtt_event_id_t)event_id) {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "MQTT connected");
        esp_mqtt_client_subscribe(s_client, "#", 0);
        break;

    case MQTT_EVENT_DATA:
        log_line(event->topic, event->topic_len, event->data, event->data_len);
        break;

    default:
        break;
    }
}

void mqtt_logger_start(void)
{
    esp_mqtt_client_config_t cfg = {
        .broker.address.uri = MQTT_BROKER,
    };

    s_client = esp_mqtt_client_init(&cfg);
    esp_mqtt_client_register_event(s_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(s_client);

    ESP_LOGI(TAG, "MQTT logger starting: %s", MQTT_BROKER);
}