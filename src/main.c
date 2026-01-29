#include "RGB.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stddef.h>


void app_main(void) {
 // init_gpio();
  init_rgb_led();
 // xTaskCreate(toggle_led_task, "LED Task", 2048, NULL, 5, NULL);
  xTaskCreate(rgb_led_task, "RGB LED Task", 2048, NULL, 5, NULL);
}