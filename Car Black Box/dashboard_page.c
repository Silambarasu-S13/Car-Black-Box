#include <xc.h>
#include "main.h"
#include "dashboard_page.h"
#include "menu_page.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "adc.h"
#include "eeprom.h"
#include "time.h"

extern unsigned char screen;

// Current vehicle speed
unsigned char speed = 0;

// Current gear position
unsigned char gear_pos = 0;

// EEPROM address for log storage
unsigned short address = 0;

// Total number of logs stored
unsigned char log_count = 0;

// Used when log memory becomes full
unsigned char over_count = 0;

// Gear names
unsigned char *gear_arr[] = {"GN", "G1", "G2", "G3", "G4", "G5", "G6", "GR"};

// Speed string for display and storage
unsigned char speed_arr[3];

extern unsigned char time[9];

// Indicates EEPROM log memory is full
unsigned char log_count_over_flag = 0;

// Indicates collision event
unsigned char Collision_flag = 0;

void store_log_in_eeprom(void)
{
    // Store logs normally until 10 logs are reached
    if (log_count_over_flag == 0)
    {
        // Store gear event log
        if (Collision_flag == 0)
        {
            address = log_count * 12;

            // Store time
            write_ext_eeprom_block(address + 0, time, 8);

            // Store gear information
            write_ext_eeprom_block(address + 8, gear_arr[gear_pos], 2);

            // Store speed
            write_ext_eeprom_block(address + 10, speed_arr, 2);

            log_count++;
        }

        // Store collision event log
        else if (Collision_flag == 1)
        {
            address = log_count * 12;

            write_ext_eeprom_block(address + 0, time, 8);
            write_ext_eeprom_block(address + 8, "C ", 2);
            write_ext_eeprom_block(address + 10, speed_arr, 2);

            log_count++;
        }
    }

    // Overwrite old logs when memory becomes full
    else if (log_count_over_flag == 1)
    {
        // Store gear event
        if (Collision_flag == 0)
        {
            address = over_count * 12;

            write_ext_eeprom_block(address + 0, time, 8);
            write_ext_eeprom_block(address + 8, gear_arr[gear_pos], 2);
            write_ext_eeprom_block(address + 10, speed_arr, 2);

            over_count++;
        }

        // Store collision event
        else if (Collision_flag == 1)
        {
            address = over_count * 12;

            write_ext_eeprom_block(address + 0, time, 8);
            write_ext_eeprom_block(address + 8, "C ", 2);
            write_ext_eeprom_block(address + 10, speed_arr, 2);

            over_count++;
        }
    }

    // Enable overwrite mode after 10 logs
    if (log_count >= 10 && log_count_over_flag == 0)
    {
        log_count = 10; // Maximum log count
        log_count_over_flag = 1;
    }

    // Restart overwrite index after reaching last log
    if (over_count >= 10)
    {
        over_count = 0;
    }
}

void dashboard_page(void)
{
    // Default speed value
    speed_arr[0] = '0';
    speed_arr[1] = '\0';

    unsigned int adc_value;
    unsigned char key;
    extern unsigned char time[9];

    CLEAR_DISP_SCREEN;

    // Display heading
    clcd_print("TIME      G  SP", LINE1(0));

    while (1)
    {
        // Get current RTC time
        get_time();

        // Display current time
        clcd_print(time, LINE2(0));

        // Display gear and speed in normal mode
        if (Collision_flag == 0)
        {
            clcd_print(gear_arr[gear_pos], LINE2(10));
            clcd_print(speed_arr, LINE2(13));
        }

        // Display collision status
        else if (Collision_flag == 1)
        {
            clcd_print("C ", LINE2(10));
            clcd_print("0 ", LINE2(13));
        }

        // Read keypad input
        key = read_matrix_keypad(STATE_CHANGE);

        __delay_ms(5);

        // Gear up operation
        if (key == MK_SW1 && Collision_flag == 0)
        {
            if (gear_pos < 7)
            {
                gear_pos++;

                // Store gear change event
                store_log_in_eeprom();
            }
        }

        // Gear down operation
        else if (key == MK_SW2 && Collision_flag == 0)
        {
            if (gear_pos > 0)
            {
                gear_pos--;

                // Store gear change event
                store_log_in_eeprom();
            }
        }

        // Collision event
        else if (key == MK_SW3)
        {
            Collision_flag = 1;

            // Store collision log
            store_log_in_eeprom();
        }

        // Switch to menu screen
        else if (key == MK_SW4)
        {
            screen = !screen;
            break;
        }

        // Average 5 ADC samples for stable speed reading
        unsigned long int sum = 0;
        unsigned char i;

        for (i = 0; i < 5; i++)
        {
            sum += read_adc(SPEED_ADC_CHANNEL);
        }

        adc_value = sum / 5;

        // Convert ADC value to speed range (0-99)
        speed = (((unsigned long)adc_value * 99U) / 1023);

        // Convert speed to ASCII string
        speed_arr[0] = (speed / 10) + '0';
        speed_arr[1] = (speed % 10) + '0';
        speed_arr[2] = '\0';

    } // End of while loop
}