/*
 * lcd.c
 */
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "sl_board_control.h"
#include "em_assert.h"
#include "sl_sleeptimer.h"  // ← Thêm lại sleeptimer để dùng delay
#include "glib.h"
#include "dmd.h"

#ifndef LCD_MAX_LINES
#define LCD_MAX_LINES      11
#endif

/*******************************************************************************
 ***************************  LOCAL VARIABLES   ********************************
 ******************************************************************************/
static GLIB_Context_t glibContext;

/* Clock variables */
static uint8_t hours = 0;
static uint8_t minutes = 0;
static uint8_t seconds = 0;

/* Flag to track if this is first display */
static bool first_display = true;

/*******************************************************************************
 **************************  LOCAL FUNCTIONS   *********************************
 ******************************************************************************/

/***************************************************************************//**
 * @brief
 *   Update clock time (increment seconds, minutes, hours)
 ******************************************************************************/
static void update_clock_time(void)
{
  /* Increment seconds */
  seconds++;
  
  /* Handle minutes overflow */
  if (seconds >= 60) {
    seconds = 0;
    minutes++;
    
    /* Handle hours overflow */
    if (minutes >= 60) {
      minutes = 0;
      hours++;
      
      /* Handle 24-hour format */
      if (hours >= 24) {
        hours = 0;
      }
    }
  }
}

/***************************************************************************//**
 * @brief
 *   Display the current time on LCD
 ******************************************************************************/
static void display_time(void)
{
  char time_str[32];
  
  /* Only clear screen on first display */
  if (first_display) {
    /* Clear the screen */
    GLIB_clear(&glibContext);
    
    /* Draw title */
    GLIB_setFont(&glibContext, (GLIB_Font_t *) &GLIB_FontNarrow6x8);
    GLIB_drawStringOnLine(&glibContext,
                          "22200188 22200128",
                          3,
                          GLIB_ALIGN_CENTER,
                          0,
                          0,
                          true);
    
    first_display = false;
  }
  
  /* Format time string HH:MM:SS */
  snprintf(time_str, sizeof(time_str), "%02d:%02d:%02d", hours, minutes, seconds);
  
  /* Use narrow font for fast display update */
  GLIB_setFont(&glibContext, (GLIB_Font_t *) &GLIB_FontNarrow6x8);
  
  /* Draw time */
  GLIB_drawStringOnLine(&glibContext,
                        time_str,
                        6,
                        GLIB_ALIGN_CENTER,
                        0,
                        0,
                        true);
  
  /* Update display */
  DMD_updateDisplay();
}

/***************************************************************************//**
 * @brief
 *   Set the clock time
 ******************************************************************************/
void set_clock_time(uint8_t h, uint8_t m, uint8_t s)
{
  if (h < 24) hours = h;
  if (m < 60) minutes = m;
  if (s < 60) seconds = s;
}

/*******************************************************************************
 **************************   GLOBAL FUNCTIONS   *******************************
 ******************************************************************************/

/***************************************************************************//**
 * Initialize LCD and clock application.
 ******************************************************************************/
void memlcd_app_init(void)
{
  uint32_t status;

  /* Enable the memory lcd */
  status = sl_board_enable_display();
  EFM_ASSERT(status == SL_STATUS_OK);

  /* Initialize the DMD support for memory lcd display */
  status = DMD_init(0);
  EFM_ASSERT(status == DMD_OK);

  /* Initialize the glib context */
  status = GLIB_contextInit(&glibContext);
  EFM_ASSERT(status == GLIB_OK);

  glibContext.backgroundColor = White;
  glibContext.foregroundColor = Black;

  /* Fill lcd with background color */
  GLIB_clear(&glibContext);
  
  /* Set initial time - you can change this */
  hours = 0;      // 00:00:00
  minutes = 0;
  seconds = 0;
  
  /* Display initial time */
  display_time();
}

/***************************************************************************//**
 * Update clock using DELAY method (BLOCKING approach)
 * 
 * WARNING: This is a BLOCKING approach - CPU will be stuck during delay!
 * - Cannot process buttons during delay
 * - Cannot receive UART data during delay
 * - Wastes power - CPU running idle
 * - Less accurate timing
 ******************************************************************************/
void memlcd_app_process_action(void)
{
  /* 
   * DELAY 1 SECOND - BLOCKING!
   * CPU will do nothing for 1 second
   */
  sl_sleeptimer_delay_millisecond(1000);  // ← BLOCKING DELAY!
  
  /* Update clock time */
  update_clock_time();
  
  /* Display updated time */
  display_time();
}

