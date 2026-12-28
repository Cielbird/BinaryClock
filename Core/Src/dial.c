/*
 * dial.c
 *
 *  Created on: Dec 14, 2026
 *      Author: guilhemane
 */

#include "dial.h"
#include "bin_clock.h"
#include "main.h"

// configured as encoder mode in main.c
extern TIM_HandleTypeDef htim1;
// dial affects RTC
extern RTC_HandleTypeDef hrtc;

static DIAL_MODE mode = DIAL_MODE_NONE;

void DIAL_init() {
    HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_ALL);
}

DIAL_MODE DIAL_get_mode() {
	return mode;
}

void DIAL_update() {
	uint32_t full_count = __HAL_TIM_GET_COUNTER(&htim1);
	// we divide the count by 4: 4 ticks per physical notch
	uint32_t count = full_count / 4;
	uint32_t remaining = full_count - (count * 4);

	if (count != 0) {
		// change time
		if (mode == DIAL_MODE_NONE) {
			return;
		} else if (mode == DIAL_MODE_DAY) {
			RTC_DateTypeDef sDate = {0};
			if (HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
			{
				Error_Handler();
			}
			sDate.WeekDay += count;
			sDate.WeekDay = (sDate.WeekDay - 1) % 7 + 1;
			if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
			{
				Error_Handler();
			}
		} else {
			RTC_TimeTypeDef sTime = {0};
			if (HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
			{
				Error_Handler();
			}
			switch (mode) {
			case DIAL_MODE_SEC:
				sTime.Seconds += count;
				sTime.Seconds = sTime.Seconds % 60;
				break;
			case DIAL_MODE_MIN:
				sTime.Minutes += count;
				sTime.Minutes = sTime.Minutes % 60;
				break;
			case DIAL_MODE_HOUR:
				sTime.Hours += count;
				sTime.Hours = sTime.Hours % 24;
				break;
			default:
				break;
			}
			if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
			{
				Error_Handler();
			}
		}
	}

	// keep counter close to 0
	__HAL_TIM_SET_COUNTER(&htim1, remaining);
}

// Handle the interrupt called when the button is pushed
void DIAL_handle_button_isr() {
	mode = (mode + 1) % 5;
	BIN_CLOCK_flash_selected_row(mode);

}
