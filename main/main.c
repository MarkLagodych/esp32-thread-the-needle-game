#include "freertos/FreeRTOS.h"

#include <esp_adc/adc_oneshot.h>
#include <esp_log.h>
#include <font8x8_basic.h>
#include <freertos/task.h>
#include <ssd1306.h>

int16_t constexpr displayI2cSda = 21; // GPIO pins
int16_t constexpr displayI2cScl = 22;
int16_t constexpr displayI2cRst = 15;

int constexpr displayWidth = 128;
int constexpr displayHeight = 64;

// static char const *const tag = "pong";

adc_channel_t constexpr adcChannel = ADC_CHANNEL_3; // GPIO 39
adc_unit_t constexpr adcUnit = ADC_UNIT_1;
adc_bitwidth_t constexpr adcBitWidth = ADC_BITWIDTH_12;
adc_atten_t constexpr adcAttenuation = ADC_ATTEN_DB_12;

int constexpr adcMax = (1 << adcBitWidth) - 1;

void app_main(void)
{
    adc_oneshot_unit_handle_t adc;

    ESP_ERROR_CHECK(adc_oneshot_new_unit(
        &(adc_oneshot_unit_init_cfg_t) {
            .unit_id = adcUnit,
            .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
        },
        &adc
    ));

    ESP_ERROR_CHECK(adc_oneshot_config_channel(
        adc,
        adcChannel,
        &(adc_oneshot_chan_cfg_t) {
            .atten = adcAttenuation,
            .bitwidth = adcBitWidth,
        }
    ));

    SSD1306_t display;
    i2c_master_init(&display, displayI2cSda, displayI2cScl, displayI2cRst);
    ssd1306_init(&display, displayWidth, displayHeight);

    ssd1306_clear_screen(&display, false);
    ssd1306_contrast(&display, 0xff);

    int constexpr page = 1;
    uint8_t const *const image = font8x8_basic_tr[1];
    uint8_t const *const clearImage = font8x8_basic_tr[0];
    int constexpr imageWidth = 8;
    int constexpr maxX = displayWidth - imageWidth;

    for (;;)
    {
        int adcValue;
        ESP_ERROR_CHECK(adc_oneshot_read(adc, adcChannel, &adcValue));

        int x = (maxX * adcValue) / adcMax;

        ssd1306_display_image(&display, page, x, image, imageWidth);
        vTaskDelay(16 / portTICK_PERIOD_MS);

        ssd1306_display_image(&display, page, x, clearImage, imageWidth);
    }


    esp_restart();
}
