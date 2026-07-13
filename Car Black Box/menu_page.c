#include <xc.h>
#include "main.h"
#include "menu_page.h"
#include "matrix_keypad.h"
#include "clcd.h"
#include "log.h"
#include "time.h"
#include "timer0.h"

unsigned char attempts = 0;
unsigned char blink = 0;
volatile unsigned short blink_count = 0;

// Timer0 Interrupt Service Routine

void __interrupt() isr(void)
{
    if (TMR0IF)
    {
        TMR0IF = 0;
        TMR0 = TMR0 + 8;

        if (blink_count++ >= 10000) // 0.5 second blink
        {
            blink_count = 0;
            blink = !blink;
        }
    }
}

extern unsigned char screen;

char original_password[] = "11112222";

char new_password[10];
char reenter_new_password[10];

// Change password menu

void change_password()
{
    unsigned char key;
    unsigned char pass_count = 0;

    CLEAR_DISP_SCREEN;
    clcd_print("ENTER NEW PASS", LINE1(0));
    pass_count = 0;
    while (pass_count < 8)
    {
        if (blink)
            clcd_print(" ", LINE2(pass_count));
        else
            clcd_print("_", LINE2(pass_count));

        key = read_matrix_keypad(STATE_CHANGE);
        __delay_ms(5);

        if (key == MK_SW1)
        {
            clcd_putch('*', LINE2(pass_count));
            new_password[pass_count] = '1';
            pass_count++;
        }
        else if (key == MK_SW2)
        {
            clcd_putch('*', LINE2(pass_count));
            new_password[pass_count] = '2';
            pass_count++;
        }
    }
    new_password[8] = '\0';

    CLEAR_DISP_SCREEN;
    clcd_print("REENTER NEW PASS", LINE1(0));
    pass_count = 0;
    while (pass_count < 8)
    {
        if (blink)
            clcd_print(" ", LINE2(pass_count));
        else
            clcd_print("_", LINE2(pass_count));

        key = read_matrix_keypad(STATE_CHANGE);
        __delay_ms(5);

        if (key == MK_SW1)
        {
            clcd_putch('*', LINE2(pass_count));
            reenter_new_password[pass_count] = '1';
            pass_count++;
        }
        else if (key == MK_SW2)
        {
            clcd_putch('*', LINE2(pass_count));
            reenter_new_password[pass_count] = '2';
            pass_count++;
        }
    }
    reenter_new_password[8] = '\0';

    int i = 0;
    unsigned char matches = 1;

    for (i = 0; i < 8; i++)
    {
        if (new_password[i] != reenter_new_password[i])
        {
            matches = 0;
            break;
        }
    }
    if (matches)
    {
        char *s = new_password;
        int i = 0;

        while (s[i])
        {
            original_password[i] = s[i];
            i++;
        }
        original_password[i] = '\0';

        CLEAR_DISP_SCREEN;
        clcd_print("PASSWORD CHANGED", LINE1(0));
        clcd_print("SUCCESSFULLY", LINE2(1));
        __delay_ms(2000);
    }
    else
    {
        CLEAR_DISP_SCREEN;
        clcd_print("PASSWORD MISMATCH", LINE1(0));
        clcd_print("TRY AGAIN...", LINE2(2));
        __delay_ms(2500);
    }
}

// Password protected menu page

void menu_page(void)
{
    if (attempts >= 3)
    {
        CLEAR_DISP_SCREEN;
        clcd_print("RESET THE BOARD", LINE1(0));
        clcd_print("TO LOGIN AGAIN...", LINE2(0));
        __delay_ms(2000);

        screen = 0;
        return;
    }

    unsigned char key;
    unsigned char count = 0;
    unsigned char pass_count = 0;

    unsigned char change_flag = 1;

    char entered_password[10] = {0};

    CLEAR_DISP_SCREEN;
    clcd_print("ENTER PASSWORD", LINE1(0));

    while (1)
    {
        key = read_matrix_keypad(STATE_CHANGE);
        __delay_ms(5);

        if (key == MK_SW4) // SCREEN TOGGLE
        {
            screen = !screen;
            return;
        }

        if (attempts >= 3) // only 3 attempts
        {
            CLEAR_DISP_SCREEN;
            clcd_print("RESET THE BOARD", LINE1(0));
            clcd_print("TO LOGIN AGAIN...", LINE2(0));
            __delay_ms(2000);

            screen = 0;
            return;
        }

        CLEAR_DISP_SCREEN;
        clcd_print("ENTER PASSWORD", LINE1(0));
        pass_count = 0;
        while (pass_count < 8)
        {
            if (blink)
                clcd_print(" ", LINE2(pass_count));
            else
                clcd_print("_", LINE2(pass_count));

            key = read_matrix_keypad(STATE_CHANGE);
            __delay_ms(5);

            if (key == MK_SW1)
            {
                clcd_putch('*', LINE2(pass_count));
                entered_password[pass_count] = '1';
                pass_count++;
            }
            else if (key == MK_SW2)
            {
                clcd_putch('*', LINE2(pass_count));
                entered_password[pass_count] = '2';
                pass_count++;
            }
            else if (key == MK_SW6 || key == MK_SW4)
            {
                screen = !screen;
                return;
            }
        }
        entered_password[8] = '\0';

        int i = 0;
        unsigned char password_matches = 1;

        for (i = 0; i < 8; i++)
        {
            if (original_password[i] != entered_password[i])
            {
                password_matches = 0;
                break;
            }
        }

        if (password_matches == 0) // WRONG PASSWORD
        {
            attempts++;

            CLEAR_DISP_SCREEN;
            clcd_print("WRONG PASSWORD", LINE1(0));
            clcd_putch((3 - attempts) + '0', LINE2(0));
            clcd_print("ATTEMPTS LEFT", LINE2(2));
            __delay_ms(2000);

            CLEAR_DISP_SCREEN;
        }
        else if (password_matches == 1) // CORRECT PASSWORD
        {
            count = 0;
            attempts = 0;

            while (1)
            {
                key = read_matrix_keypad(STATE_CHANGE);
                __delay_ms(5);

                if (key == MK_SW6 || key == MK_SW4) // EXIT
                {
                    screen = !screen;
                    return;
                }

                if (key == MK_SW8) // SCREEN DOWN DISPLAY
                {
                    if (count >= 7)
                        count = 7;
                    else
                        count++;

                    change_flag = 1;
                }

                if (key == MK_SW7) // SCREEN UP DISPLAY
                {
                    if (count <= 0)
                        count = 0;
                    else
                        count--;

                    change_flag = 1;
                }

                if (key == MK_SW5) // ENTER
                {
                    switch (count)
                    {
                    case 0:
                        view_log();
                        change_flag = 1;
                        break;

                    case 1:
                    case 2:
                        clear_log();
                        change_flag = 1;
                        break;

                    case 3:
                    case 4:
                        download_log();
                        change_flag = 1;
                        break;

                    case 5:
                    case 6:
                        set_time();
                        change_flag = 1;
                        break;

                    case 7:
                        change_password();
                        change_flag = 1;
                        break;
                    }
                }
                if (change_flag)
                {

                    if (count == 0)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("-> 1.VIEW LOG", LINE1(0));
                        clcd_print("   2.CLEAR LOG", LINE2(0));
                        change_flag = 0;
                    }
                    else if (count == 1)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("   1.VIEW LOG", LINE1(0));
                        clcd_print("-> 2.CLEAR LOG", LINE2(0));
                        change_flag = 0;
                    }
                    else if (count == 2)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("-> 2.CLEAR LOG", LINE1(0));
                        clcd_print("   3.DOWNLOAD LOG", LINE2(0));
                        change_flag = 0;
                    }
                    else if (count == 3)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("   2.CLEAR LOG", LINE1(0));
                        clcd_print("-> 3.DOWNLOAD LOG", LINE2(0));
                        change_flag = 0;
                    }
                    else if (count == 4)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("-> 3.DOWNLOAD LOG", LINE1(0));
                        clcd_print("   4.SET TIME", LINE2(0));
                        change_flag = 0;
                    }
                    else if (count == 5)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("   3.DOWNLOAD LOG", LINE1(0));
                        clcd_print("-> 4.SET TIME", LINE2(0));
                        change_flag = 0;
                    }
                    else if (count == 6)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("-> 4.SET TIME", LINE1(0));
                        clcd_print("   5.CHANGE PASS", LINE2(0));
                        change_flag = 0;
                    }
                    else if (count == 7)
                    {
                        CLEAR_DISP_SCREEN;
                        clcd_print("   4.SET TIME", LINE1(0));
                        clcd_print("-> 5.CHANGE PASS", LINE2(0));
                        change_flag = 0;
                    }
                }

            } // inside while

        } // if pass_match

    } //  While END
}
