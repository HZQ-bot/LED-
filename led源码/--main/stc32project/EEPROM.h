#ifndef __EEPROM_H__
#define __EEPROM_H__

void EEPROM_Init (void);
unsigned char EEPROM_Read (unsigned int addr);
void EEPROM_Write (unsigned int addr, unsigned char data_e);






#endif