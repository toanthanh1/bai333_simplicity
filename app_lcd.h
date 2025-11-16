/*
 * lcd_app.h
 *
 *  Created on: Nov 4, 2024
 *      Author: Phat_Dang
 */

#ifndef APP_LCD_H_
#define APP_LCD_H_

#include <stdint.h>

/***************************************************************************//**
 * @brief
 *   Initialize LCD and start clock
 ******************************************************************************/
void memlcd_app_init(void);

/***************************************************************************//**
 * @brief
 *   Process action - update display
 ******************************************************************************/
void memlcd_app_process_action(void);

/***************************************************************************//**
 * @brief
 *   Set the clock time
 * @param[in] h Hours (0-23)
 * @param[in] m Minutes (0-59)
 * @param[in] s Seconds (0-59)
 ******************************************************************************/
void set_clock_time(uint8_t h, uint8_t m, uint8_t s);

#endif /* APP_LCD_H_ */
