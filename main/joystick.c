#include "joystick.h"

#include "hal/adc_types.h"
#include "utils.h"

#include <esp_adc/adc_oneshot.h>


adc_channel_t constexpr adc_channel = ADC_CHANNEL_3; // GPIO 39
adc_unit_t constexpr adc_unit = ADC_UNIT_1;
adc_bitwidth_t constexpr adc_bit_width = ADC_BITWIDTH_12;
adc_atten_t constexpr adc_attenuation = ADC_ATTEN_DB_12;


static adc_oneshot_unit_handle_t joystick_adc;

void ttn_joystick_init(void)
{
    ESP_ERROR_CHECK(adc_oneshot_new_unit(
        &(adc_oneshot_unit_init_cfg_t) {
            .unit_id = adc_unit,
            .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
        },
        &joystick_adc
    ));

    ESP_ERROR_CHECK(adc_oneshot_config_channel(
        joystick_adc,
        adc_channel,
        &(adc_oneshot_chan_cfg_t) {
            .atten = adc_attenuation,
            .bitwidth = adc_bit_width,
        }
    ));
}

fixed ttn_joystick_read(void)
{
    int adc_value;
    ESP_ERROR_CHECK(adc_oneshot_read(joystick_adc, adc_channel, &adc_value));

    static_assert(adc_bit_width - 2 == fixed_fraction_bits);
    fixed value_normalized = adc_value >> 2;

    return 2 * value_normalized - fixed_one;
}
