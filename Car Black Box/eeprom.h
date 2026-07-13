#ifndef EEPROM_H
#define EEPROM_H

#define EEPROM_READ		    0xA1
#define EEPROM_WRITE		0xA0

void init_eeprom(void);

void write_external_eeprom(unsigned char address, unsigned char data);
unsigned char read_external_eeprom(unsigned char address);

void write_ext_eeprom_block(unsigned char addr, unsigned char *data, unsigned char len);
void read_ext_eeprom_block(unsigned char addr, unsigned char *data, unsigned char len);

#endif