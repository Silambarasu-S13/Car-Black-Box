#include <xc.h>
#include "eeprom.h"
#include "i2c.h"
#define _XTAL_FREQ 20000000

void init_eeprom(void)
{
    TRISC3 = 1;   // SCL
    TRISC4 = 1;   // SDA
}
void write_external_eeprom(unsigned char address, unsigned char data)
{
    i2c_start();
    i2c_write(EEPROM_WRITE);
    i2c_write(address);
    i2c_write(data);
    i2c_stop();

    __delay_ms(5);
}

unsigned char read_external_eeprom(unsigned char address)
{
    unsigned char data;

    i2c_start();

    i2c_write(EEPROM_WRITE);
    i2c_write(address);

    i2c_rep_start();

    i2c_write(EEPROM_READ);

    data = i2c_read();

    i2c_stop();

    return data;
}



void write_ext_eeprom_block(unsigned char addr, unsigned char *data, unsigned char len)
{
    unsigned char i;

    for(i = 0; i < len; i++)
    {
        write_external_eeprom(addr + i, data[i]);
    }
}

void read_ext_eeprom_block(unsigned char addr, unsigned char *data, unsigned char len)
{
    unsigned char i;

    for(i = 0; i < len; i++)
    {
        data[i] = read_external_eeprom(addr + i);
    }
	data[i] = '\0';
}