#include "bin_clock.h"
#include "ws2812.h"
#include "ws2812_demos.h"
#include <string.h>
#include <stdbool.h>

// LED color config :
uint8_t day_color[3] = {0, 1, 1};
uint8_t hour_color[3] = {1, 0, 1};
uint8_t minute_color[3] = {1, 1, 0};
uint8_t second_color[3] = {0, 2, 0};
uint8_t selected_color[3] = {1, 1, 1};

static ws2812_handleTypeDef leds; // The WS2812s are the LEDs

// Timer 3 : Should be auto-generated in main.c
extern TIM_HandleTypeDef htim3;
extern RTC_HandleTypeDef hrtc;

typedef enum {
	BIN_LED_OFF, // LED is off
	BIN_LED_NORM, // LED is on, normal color
	BIN_LED_SELECTED // LED is on, "selected" color
} LED_STATE;

// storing current and future LED states
static LED_STATE led_states[20] = {0};
static LED_STATE new_led_states[20] = {0};

// flags used for flashing a whole collumn at once
static bool flash_day_col = false;
static bool flash_hour_col = false;
static bool flash_minutes_col = false;
static bool flash_seconds_col = false;


void BIN_CLOCK_init() {
	ws2812_init(&leds, &htim3, TIM_CHANNEL_1, 20);
	zeroLedValues(&leds);
}

void set_led(size_t idx, uint8_t is_on, uint8_t is_selected) {
	if (!is_on) {
		new_led_states[idx] = BIN_LED_OFF;
	} else {
		if (is_selected) {
			new_led_states[idx] = BIN_LED_SELECTED;
		} else {
			new_led_states[idx] = BIN_LED_NORM;

		}
	}
}

// Copy the time from RTC buffers to LED led_states
void BIN_CLOCK_read_time() {
	RTC_TimeTypeDef sTime = {0};
	RTC_DateTypeDef sDate = {0};
	if (HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_Handler();
	}
	if(HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_Handler();
	}

	DIAL_MODE mode = DIAL_get_mode();
	uint8_t is_selected;

	is_selected = mode == DIAL_MODE_DAY;
	set_led(2, sDate.WeekDay & 0x1, is_selected);
	set_led(1, (sDate.WeekDay >> 1) & 0x1, is_selected);
	set_led(0, (sDate.WeekDay >> 2) & 0x1, is_selected);

	is_selected = mode == DIAL_MODE_HOUR;
	set_led(7, sTime.Hours & 0x1, is_selected);
	set_led(6, (sTime.Hours >> 1) & 0x1, is_selected);
	set_led(5, (sTime.Hours >> 2) & 0x1, is_selected);
	set_led(4, (sTime.Hours >> 3) & 0x1, is_selected);
	set_led(3, (sTime.Hours >> 4) & 0x1, is_selected);

	is_selected = mode == DIAL_MODE_MIN;
	set_led(13, sTime.Minutes & 0x1, is_selected);
	set_led(12, (sTime.Minutes >> 1) & 0x1, is_selected);
	set_led(11, (sTime.Minutes >> 2) & 0x1, is_selected);
	set_led(10, (sTime.Minutes >> 3) & 0x1, is_selected);
	set_led(9, (sTime.Minutes >> 4) & 0x1, is_selected);
	set_led(8, (sTime.Minutes >> 5) & 0x1, is_selected);

	is_selected = mode == DIAL_MODE_SEC;
	set_led(19, sTime.Seconds & 0x1, is_selected);
	set_led(18, (sTime.Seconds >> 1) & 0x1, is_selected);
	set_led(17, (sTime.Seconds >> 2) & 0x1, is_selected);
	set_led(16, (sTime.Seconds >> 3) & 0x1, is_selected);
	set_led(15, (sTime.Seconds >> 4) & 0x1, is_selected);
	set_led(14, (sTime.Seconds >> 5) & 0x1, is_selected);
}

// Send LED commands to a bit if it needs updating
void update_bit(size_t idx, uint8_t *color) {
	if (new_led_states[idx] != led_states[idx]) {
		LED_STATE state = new_led_states[idx];
		switch (state) {
		case BIN_LED_OFF:
		    setLedValues(&leds, idx, 0, 0, 0);
		    break;
		case BIN_LED_NORM:
		    setLedValues(&leds, idx, color[0], color[1], color[2]);
		    break;
		case BIN_LED_SELECTED:
		    setLedValues(&leds, idx, selected_color[0], selected_color[1], selected_color[2]);
		    break;
		}
	}
}

// Redraws each led on the next update so that the colors are refreshed
void BIN_CLOCK_refresh_colors() {
	LED_STATE zeros[20] = {0};
	memcpy(led_states, zeros, sizeof(led_states));
}


// Immediately set a row of led_states to the "selected" color
// This creates a "flash" on the row of the corresponding mode
void BIN_CLOCK_flash_selected_row(DIAL_MODE mode) {
	if (mode == DIAL_MODE_DAY) {
		flash_day_col = true;
	} else if (mode == DIAL_MODE_HOUR) {
		flash_hour_col = true;
	} else if (mode == DIAL_MODE_MIN) {
		flash_minutes_col = true;
	} else if (mode == DIAL_MODE_SEC) {
		flash_seconds_col = true;
	}
}

// Update LEDs according to the current time
void BIN_CLOCK_update_leds() {
	// read time
	BIN_CLOCK_read_time();

	if (flash_day_col) {
		new_led_states[0] = BIN_LED_SELECTED;
		new_led_states[1] = BIN_LED_SELECTED;
		new_led_states[2] = BIN_LED_SELECTED;
		flash_day_col = false;
	} else if (flash_hour_col) {
		new_led_states[3] = BIN_LED_SELECTED;
		new_led_states[4] = BIN_LED_SELECTED;
		new_led_states[5] = BIN_LED_SELECTED;
		new_led_states[6] = BIN_LED_SELECTED;
		new_led_states[7] = BIN_LED_SELECTED;
		flash_hour_col = false;
	} else if (flash_minutes_col) {
		new_led_states[8] = BIN_LED_SELECTED;
		new_led_states[9] = BIN_LED_SELECTED;
		new_led_states[10] = BIN_LED_SELECTED;
		new_led_states[11] = BIN_LED_SELECTED;
		new_led_states[12] = BIN_LED_SELECTED;
		new_led_states[13] = BIN_LED_SELECTED;
		flash_minutes_col = false;
	} else if (flash_seconds_col) {
		new_led_states[14] = BIN_LED_SELECTED;
		new_led_states[15] = BIN_LED_SELECTED;
		new_led_states[16] = BIN_LED_SELECTED;
		new_led_states[17] = BIN_LED_SELECTED;
		new_led_states[18] = BIN_LED_SELECTED;
		new_led_states[19] = BIN_LED_SELECTED;
		flash_seconds_col = false;
	}

	update_bit(0, day_color);
	update_bit(1, day_color);
	update_bit(2, day_color);

	update_bit(3, hour_color);
	update_bit(4, hour_color);
	update_bit(5, hour_color);
	update_bit(6, hour_color);
	update_bit(7, hour_color);

	update_bit(8, minute_color);
	update_bit(9, minute_color);
	update_bit(10, minute_color);
	update_bit(11, minute_color);
	update_bit(12, minute_color);
	update_bit(13, minute_color);

	update_bit(14, second_color);
	update_bit(15, second_color);
	update_bit(16, second_color);
	update_bit(17, second_color);
	update_bit(18, second_color);
	update_bit(19, second_color);

	// store current state to avoid unnecessary LED updates
	memcpy(led_states, new_led_states, sizeof(led_states));
}

void BIN_CLOCK_startup_animation() {
	uint8_t white[3] = {1, 1, 1};
	uint8_t cyan[3] = {0, 1, 1};
	uint8_t magenta[3] = {1, 0, 1};
	uint8_t yellow[3] = {1, 1,0};
	uint8_t black[3] = {0, 0, 0};

	static uint8_t led_steps[20] = {
			        10, 9, 8,
			  11,10, 9, 8, 7,
		   11,10, 9, 8, 7, 6,
		   10, 9, 8, 7, 6, 5};

	void step_led(size_t idx) {
		uint8_t current = led_steps[idx];
	    if (current > 0) {
			uint8_t *color = black;
			switch (current) {
			case 1:
				color = black;
				break;
			case 2:
				color = magenta;
				break;
			case 3:
				color = yellow;
				break;
			case 4:
				color = cyan;
				break;
			case 5:
				color = white;
				break;
			}
			setLedValues(&leds, idx, color[0], color[1], color[2]);
		    led_steps[idx] = current - 1;
	    }
	}

	for (int i = 0; i< 15; i++) {
		for (size_t idx = 0; idx<20; idx++) {
			step_led(idx);
		}
	    HAL_Delay(100);
	}
}

// --- TIM3 interupts, for DMA stuff ---

// Done sending first half of the DMA buffer - this can now safely be updated
void HAL_TIM_PWM_PulseFinishedHalfCpltCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM3) {
        ws2812_update_buffer(&leds, &leds.dma_buffer[0]);
    }

}

// Done sending the second half of the DMA buffer - this can now be safely updated
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM3) {
        ws2812_update_buffer(&leds, &leds.dma_buffer[BUFFER_SIZE]);
    }

}
