#include <string.h>
#include "esp_log.h"
#include "mqtt_client.h"
#include "secrets.h"

static const char *TAG = "MQTT";
static esp_mqtt_client_handle_t s_client;

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = (esp_mqtt_event_handle_t)event_data;

    switch ((esp_mqtt_event_id_t)event_id) {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "Connected");
        // subscribe to everything under your local tree (change later)
        esp_mqtt_client_subscribe(s_client, "#", 0);
        ESP_LOGI(TAG, "Subscribed to #");
        break;

    case MQTT_EVENT_DATA: {
        // topic/data are NOT null-terminated
        ESP_LOGI(TAG, "topic=%.*s data=%.*s",
                 event->topic_len, event->topic,
                 event->data_len, event->data);
        break;
    }

    case MQTT_EVENT_ERROR:
        ESP_LOGE(TAG, "MQTT_EVENT_ERROR");
        break;

    default:
        break;
    }
}

void mqtt_start(void)
{
    esp_mqtt_client_config_t cfg = {
        .broker.address.uri = MQTT_BROKER,
    };

    s_client = esp_mqtt_client_init(&cfg);
    esp_mqtt_client_register_event(s_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(s_client);

    ESP_LOGI(TAG, "Starting client: %s", MQTT_BROKER);
}