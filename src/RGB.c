#include "RGB.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "esp_err.h"

#define BLINK_GPIO              38
#define LED_STRIP_LED_NUMBERS   1
#define LED_STRIP_RMT_RES_HZ    (10 * 1000 * 1000)
#define COLOR_DELAY_MS          500
#define BRIGHTNESS_PERCENT      40   // 🔥 Global brightness control (0–100)

static led_strip_handle_t led_strip;

/* ===================== RGB STRUCT ===================== */
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb_t;

/* ===================== COLOR TABLE ===================== */
static const rgb_t colors[] = {
    {0, 255,   0},   // Red (GRB format: G=0, R=255, B=0)
    {0,   0, 255},   // Blue (GRB format: G=0, R=0, B=255)
    {255,   0,   0},   // Green (GRB format: G=255, R=0, B=0)
    {255, 192, 203},   // Pink
};

#define COLOR_COUNT (sizeof(colors) / sizeof(colors[0]))

/* ===================== BRIGHTNESS SCALER ===================== */
static inline uint8_t scale_brightness(uint8_t value)
{
    return (value * BRIGHTNESS_PERCENT) / 100;
}

/* ===================== INIT FUNCTION ===================== */
void init_rgb_led(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = BLINK_GPIO,
        .max_leds = LED_STRIP_LED_NUMBERS,
    };

    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .flags.with_dma = false,
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));

    // Start with LEDs OFF
    ESP_ERROR_CHECK(led_strip_clear(led_strip));
    ESP_ERROR_CHECK(led_strip_refresh(led_strip));
}

/* ===================== LED TASK ===================== */
void rgb_led_task(void *pvParameter)
{
    while (1) {
        for (int i = 0; i < COLOR_COUNT; i++) {

            led_strip_set_pixel(
                led_strip,
                0,
                scale_brightness(colors[i].r),
                scale_brightness(colors[i].g),
                scale_brightness(colors[i].b)
            );

            ESP_ERROR_CHECK(led_strip_refresh(led_strip));

            vTaskDelay(pdMS_TO_TICKS(COLOR_DELAY_MS));
        }
    }
}