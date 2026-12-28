/*
 * clock_leds.h
 *
 *  Created on: Dec 13, 2026
 *      Author: guilhemane
 */

#ifndef INC_BIN_CLOCK_H_
#define INC_BIN_CLOCK_H_

#include "dial.h"

void BIN_CLOCK_init();
void BIN_CLOCK_read_time();
void BIN_CLOCK_flash_selected_row(DIAL_MODE mode);
void BIN_CLOCK_update_leds();
void BIN_CLOCK_startup_animation();

#endif /* INC_BIN_CLOCK_H_ */
