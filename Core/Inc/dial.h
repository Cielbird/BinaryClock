/*
 * dial.h
 *
 *  Created on: Dec 14, 2026
 *      Author: guilhemane
 */

#ifndef INC_DIAL_H_
#define INC_DIAL_H_

enum {
	DIAL_MODE_NONE,
	DIAL_MODE_SEC,
	DIAL_MODE_MIN,
	DIAL_MODE_HOUR,
	DIAL_MODE_DAY,
} typedef DIAL_MODE;

void DIAL_init();
DIAL_MODE DIAL_get_mode();
void DIAL_update();
void DIAL_handle_button_isr();


#endif /* INC_DIAL_H_ */
