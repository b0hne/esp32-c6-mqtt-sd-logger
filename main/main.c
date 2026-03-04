/*
 * SPDX-FileCopyrightText: 2021-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

// #include "ST7789.h"
#include "SD_SPI.h"
#include "RGB.h"
#include "Wireless.h"
// #include "time_sync.c"
// #include "mqtt_sub.c"
void time_sync_init_and_wait(void);
void mqtt_start(void);
void mqtt_logger_start(void);

void app_main(void)
{
    Wireless_Init();
    time_sync_init_and_wait();
    // Flash_Searching();
    // RGB_Init();
    // RGB_Example();
    SD_Init();                              // SD must be initialized behind the LCD
    // mqtt_start();
    mqtt_logger_start();
    // LCD_Init();
    // BK_Light(50);
    // LVGL_Init();                            // returns the screen object

/********************* Demo *********************/
    // Lvgl_Example1();

    // lv_demo_widgets();
    // lv_demo_keypad_encoder();
    // lv_demo_benchmark();
    // lv_demo_stress();
    // lv_demo_music();

    while (1) {
        // raise the task priority of LVGL and/or reduce the handler period can improve the performance
        vTaskDelay(pdMS_TO_TICKS(10));
        // The task running lv_timer_handler should have lower priority than that running `lv_tick_inc`
        lv_timer_handler();
    }
}
