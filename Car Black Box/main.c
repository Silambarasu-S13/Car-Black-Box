  /*
Documentation:-

Name        : 	Silambarasu S
Roll No     : 	25036B_085
Start Date  : 	12/06/2026
End Date    : 	19/06/2026
Description :   The Car Black Box System is an embedded project based on the PIC18F4580 microcontroller that records important vehicle data 
                such as speed, gear position, and critical events along with the current time from the DS1307 RTC. The data is stored in external 
                EEPROM for future reference. The system provides a password-protected menu with options to View Log, Clear Log, Download Log 
                through UART, Set Time, and Change Password. This project demonstrates real-time monitoring, event logging, data storage, and user 
                interaction using peripherals such as RTC, EEPROM, ADC, UART, CLCD, and a matrix keypad.

                MKSW1 -> GEAR UP ,  TIME UP ,  PASSWORD KEY 1
                MKSW2 -> GEAR DOWN, TIME DOWN, PASSWORD KEY 2
                MKSW3 -> COLLISION MODE

                MKSW4 -> TOGGLE SCREEN
                MKSW5 -> ENTER
                MKSW6 -> EXIT

                MKSW7 -> SCROLL UP DISPLAY
                MKSW8 -> SCROLL DOWN DISPLAY
 */

#include <xc.h>
#include "main.h"


#include "i2c.h"
#include "uart.h"
#include "clcd.h"
#include "ds1307.h"
#include "adc.h"
#include "eeprom.h"
#include "timer0.h"
#include "matrix_keypad.h"

#include "dashboard_page.h"
#include "menu_page.h"



void init_config(void)
{
  init_i2c();
  init_uart();
  init_clcd();
  init_ds1307();
  init_adc();
  init_eeprom();
  init_timer0();
  init_matrix_keypad();
}

unsigned char screen = 0;

void main(void)
{
  init_config();
  while (1)
  {
    // DASHBOARD SCREEN
    if (screen == 0)
    {
      dashboard_page();
    }
    // MENU SCREEN
    else if (screen == 1)
    {
      menu_page();
    }

  }

}
