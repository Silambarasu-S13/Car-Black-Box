#include <xc.h>
#include "time.h"
#include "ds1307.h"
#include "clcd.h" 
#include "matrix_keypad.h"
#include "menu_page.h"

#define _XTAL_FREQ 20000000

extern unsigned char blink;

// Stores RTC register values (Hour, Minute, Second)
unsigned char clock_reg[3];

// Stores time string in HH:MM:SS format
unsigned char time[9];


// Display current time on CLCD

void display_time(void)
{
    clcd_print(time, LINE2(0));
}

// Read current time from DS1307 RTC

void get_time(void)
{
    clock_reg[0] = read_ds1307(HOUR_ADDR);
    clock_reg[1] = read_ds1307(MIN_ADDR);
    clock_reg[2] = read_ds1307(SEC_ADDR);

    // Convert BCD hour to ASCII
    time[0] = '0' + ((clock_reg[0] >> 4) & 0x03); // HOUR
    time[1] = '0' + (clock_reg[0] & 0x0F);
    time[2] = ':';

    // Convert BCD minute to ASCII
    time[3] = '0' + ((clock_reg[1] >> 4) & 0x0F); // MINUTE
    time[4] = '0' + (clock_reg[1] & 0x0F);
    time[5] = ':';

    // Convert BCD second to ASCII
    time[6] = '0' + ((clock_reg[2] >> 4) & 0x0F); // SECONDS
    time[7] = '0' + (clock_reg[2] & 0x0F);
    time[8] = '\0';
}

// Convert decimal value to BCD format

unsigned char dec_to_bcd(unsigned char val)
{
    return ((val / 10) << 4) | (val % 10);
}

// Convert BCD value to decimal format

unsigned char bcd_to_dec(unsigned char val)
{
    return ((val >> 4) & 0x0F) * 10 + (val & 0x0F);
}

void set_time(void)
{
    // Read current RTC time
    unsigned char hour = bcd_to_dec(read_ds1307(HOUR_ADDR));
    unsigned char minute = bcd_to_dec(read_ds1307(MIN_ADDR));
    unsigned char second = bcd_to_dec(read_ds1307(SEC_ADDR));

    // Used to select hour/minute/second field
    unsigned char field = 0;
    unsigned char value = 0;

    unsigned char key;

    get_time();

    CLEAR_DISP_SCREEN;
    clcd_print("HH MM SS  SET", LINE1(0));
    clcd_print("          TIME", LINE2(0));
    while (1)
    {
        display_time();
        key = read_matrix_keypad(STATE_CHANGE);
        __delay_ms(10);

        // EXIT
        if (key == MK_SW6)
        {
            break;
        }

        // Field Change
        if (key == MK_SW3)
        {
            value = (++value) % 3;
            field = value;
        }

        // Seconds
        if (field == 0)
        {
            time[0] = '0' + hour / 10;
            time[1] = '0' + hour % 10;
            time[3] = '0' + minute / 10;
            time[4] = '0' + minute % 10;

            if (key == MK_SW1)
            {
                second = (++second) % 60;
            }
            if (key == MK_SW2)
            {
                if (second == 0)
                    second = 59;
                else
                    second--;
            }


            if (blink)
            {
                time[6] = '0' + second / 10;
                time[7] = '0' + second % 10;
            }
            else
            {
                time[6] = ' ';
                time[7] = ' ';
            }

        }

        // Minutes
        if (field == 1)
        {
            time[0] = '0' + hour / 10;
            time[1] = '0' + hour % 10;
            time[6] = '0' + second / 10;
            time[7] = '0' + second % 10;

            if (key == MK_SW1)
            {
                minute = (++minute) % 60;
            }
            if (key == MK_SW2)
            {
                if (minute == 0)
                    minute = 59;
                else
                    minute--;
            }

            if (blink)
            {
                time[3] = '0' + minute / 10;
                time[4] = '0' + minute % 10;
            }
            else
            {
                time[3] = ' ';
                time[4] = ' ';
            }




        }

        // Hour
        if (field == 2)
        {
            time[3] = '0' + minute / 10;
            time[4] = '0' + minute % 10;
            time[6] = '0' + second / 10;
            time[7] = '0' + second % 10;

            if (key == MK_SW1)
            {
                hour = (++hour) % 24;
            }
            if (key == MK_SW2)
            {
                if (hour == 0)
                    hour = 23;
                else
                    hour--;
            }


            if (blink)
            {
                time[0] = '0' + hour / 10;
                time[1] = '0' + hour % 10;
            }
            else
            {
                time[0] = ' ';
                time[1] = ' ';
            }


        }

    } // while end


    write_ds1307(HOUR_ADDR, dec_to_bcd(hour));
    write_ds1307(MIN_ADDR, dec_to_bcd(minute));
    write_ds1307(SEC_ADDR, dec_to_bcd(second));

    CLEAR_DISP_SCREEN;
    clcd_print("SET TIME DONE", LINE1(0));
    clcd_print("SUCCESSFULLY", LINE2(1));
    __delay_ms(2000);

}
