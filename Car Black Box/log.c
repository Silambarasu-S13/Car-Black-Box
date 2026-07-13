#include <xc.h>
#include "dashboard_page.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "eeprom.h"
#include "uart.h"

#define _XTAL_FREQ 20000000

// Number of logs stored in EEPROM
extern unsigned char log_count;

// EEPROM address for log access
unsigned short address = 0;

// Stores time data read from EEPROM
unsigned char time[9];

// Stores gear data read from EEPROM
unsigned char gear[3];

// Stores speed data read from EEPROM
unsigned char speed[3];

// Function to view stored logs on CLCD
void view_log(void)
{
    unsigned char i = 0;
    unsigned char key;

    // Check if log memory is empty
    if (log_count == 0)
    {
        CLEAR_DISP_SCREEN;
        clcd_print(" LOG IS EMPTY", LINE1(0));
        __delay_ms(2000);
        return;
    }

    CLEAR_DISP_SCREEN;
    clcd_print("# TIME     G  SP", LINE1(0));

    while (log_count)
    {
        address = i * 12;
        read_ext_eeprom_block(address + 0, time, 8);
        read_ext_eeprom_block(address + 8, gear, 2);
        read_ext_eeprom_block(address + 10, speed, 2);

        time[8] = '\0';
        gear[2] = '\0';
        speed[2] = '\0';

        clcd_putch(i + '0', LINE2(0));
        clcd_print(time, LINE2(2));
        clcd_print(gear, LINE2(11));
        clcd_print(speed, LINE2(14));

        key = read_matrix_keypad(STATE_CHANGE);

        // Scroll to next log
        if (key == MK_SW8) // SCREEN SCROLL DOWN
        {
            if (i >= 9)
                i = 9;
            else if (i < log_count && i + 1 != log_count)
                i++;
        }

        // Scroll to previous log
        if (key == MK_SW7) // SCREEN SCROLL UP
        {
            if (i <= 0)
                i = 0;
            else
                i--;
        }

        if (key == MK_SW6) // EXIT
        {
            break;
        }

    }
}

void clear_log(void)
{
    // Reset log count
    log_count = 0;

    CLEAR_DISP_SCREEN;
    clcd_print("LOG DATA CLEARED", LINE1(0));
    clcd_print("SUCCESSFULLY", LINE2(1));
    __delay_ms(2000);
}

void download_log(void)
{
    unsigned char i = 0;
    unsigned char key;

    if (log_count == 0)
    {
        puts("LOG IS EMPTY\r\n");
        __delay_ms(1000);
        return;
    }

    puts("DOWNLODING LOG...\r\n\n");
    puts("TIME      GEAR  SPEED\r\n");

    while (i < log_count)
    {
        address = i++ * 12;
        read_ext_eeprom_block(address + 0, time, 8);
        read_ext_eeprom_block(address + 8, gear, 2);
        read_ext_eeprom_block(address + 10, speed, 2);

        time[8] = '\0';
        gear[2] = '\0';
        speed[2] = '\0';


        // Transmit log data through UART COMMUNICATION
        puts(time);
        puts("   ");
        puts(gear);
        puts("   ");
        puts(speed);
        puts("\r\n");

        __delay_ms(500);

    }
    puts("LOG DOWNLOADED SUCCESSFULLY\r\n");

    // Display success message on CLCD
    CLEAR_DISP_SCREEN;
    clcd_print("LOG DOWNLOADED", LINE1(0));
    clcd_print("SUCCESSFULLY", LINE2(1));
    __delay_ms(2000);

}

