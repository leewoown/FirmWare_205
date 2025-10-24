/*
 * RTC.c
 *
 *  Created on: 2021. 6. 7.
 *      Author: user
 */
//************************************************************************************//
//                              SPI RTCC DRIVERS                                      //
//************************************************************************************//

#include "RTC.h"



void Spi_Rtcc_Clear(void)                // clear WDT timer
{
    RTC_CS;                             // START SPI COMM
    SPI_Write(SPI_RTCC_CLRRAM);         // launch the CLEAR WDT command
    RTC_DS;                             // stop SPI COMM
}
//............................................................................................
void Spi_Rtcc_Write(unsigned char rtcc_reg, unsigned char time_var)
{
    RTC_CS;      // START SPI COMM
    SPI_Write(SPI_RTCC_WRITE);        // send the SPI WRITE command
    SPI_Write(rtcc_reg);              // send the register's address
    SPI_Write(time_var);              // send SPI data
    RTC_DS;                           // stop SPI COMM
}
//...........................................................................................
unsigned char Spi_Rtcc_Read(unsigned char rtcc_reg) // SPI read from the SPI RTCC
{
    unsigned char rtcc_buf;

    RTC_CS;                        // START SPI COMM
    SPI_Write(SPI_RTCC_READ);      // send the SPI READ command
    SPI_Write(rtcc_reg);           // send the register's address
    rtcc_buf = SPI_READ();         // read the result and store it
    RTC_DS;                        // stop SPI COMM
    return rtcc_buf;
}      //  return the read result
//...........................................................................................

void Init_Rtcc(void)
{                                                    // initialization of the SPI RTCC
    unsigned char day;
    day = Spi_Rtcc_Read(RTCWKDAY);                   // read day register
    Spi_Rtcc_Write(RTCWKDAY,day|VBATEN);             // enable the battery back-up
    Spi_Rtcc_Write(CONTROL,ALM_NO+SQWEN+CLKO_01H);   // write in the general control register:
                                                     // no alarms, CLKO = SQWAVE = 1HZ
}
//......................................................................................
void Init_time(unsigned long long data)     // initialization of time/date vars on the SPI RTCC
{                                           // it initializes also START OSC.
    struct RTC_byte
    {
        unsigned int  year  :8;
        unsigned int  month :8;
        unsigned int  date  :8;
        unsigned int  hour  :8;
        unsigned int  min   :8;
        unsigned int  rsvd1 :8;
        unsigned int  rsvd2 :16;
    };
    union RTC_REG
    {
       unsigned long long     all;
       struct   RTC_byte      byte;
    }RTC;

    RTC.all = data;

    Spi_Rtcc_Write(RTCYEAR,RTC.byte.year);     // initialize YEAR  register
    Spi_Rtcc_Write(RTCMTH, RTC.byte.month);    // initialize MONTH register
    Spi_Rtcc_Write(RTCDATE,RTC.byte.date);     // initialize DATE  register
    Spi_Rtcc_Write(RTCHOUR,RTC.byte.hour);     // initialize HOUR  register
    Spi_Rtcc_Write(RTCMIN, RTC.byte.min);   // initialize MIN   register
    Spi_Rtcc_Write(RTCSEC,ST);              // initialize SEC   register, start OSC (if not already)
}

unsigned long long Read_RTC()                // DISPLAYS ALL TIME/DATE VARIABLES :
{                                            // YEAR, MONTH, DATE, HOUR, MINUTES, SECONDS
    struct RTC_byte
    {
        unsigned int  year  :8;
        unsigned int  month :8;
        unsigned int  date  :8;
        unsigned int  hour  :8;
        unsigned int  min   :8;
        unsigned int  sec   :8;
        unsigned int  rsvd1 :16;
    };
    union RTC_REG
    {
       unsigned long long     all;
       struct   RTC_byte      byte;
    }RTC;

    RTC.byte.year  =  Spi_Rtcc_Read(RTCYEAR);      // read YEAR
    RTC.byte.month =  Spi_Rtcc_Read(RTCMTH);       // read MONTH
    RTC.byte.month =  RTC.byte.month & (~LPYR);     // mask the leap year bit
    RTC.byte.date  =  Spi_Rtcc_Read(RTCDATE);      // read DATE
    RTC.byte.hour  =  Spi_Rtcc_Read(RTCHOUR);      // read HOUR
    RTC.byte.min   =  Spi_Rtcc_Read(RTCMIN);       // read MIN
    RTC.byte.sec   =  Spi_Rtcc_Read(RTCSEC);
    RTC.byte.sec   =  RTC.byte.sec & 0x7f;
    RTC.byte.rsvd1 =  0;

    return  RTC.all;
}

void Spi_Rtcc_EEWRITE_Enable(int enable)
{
    RTC_CS;

    if(enable)
    {
        SPI_Write(SPI_RTCC_EEWREN);
    }
    else
    {
        SPI_Write(SPI_RTCC_EEWRDI);
    }

    RTC_DS;
}

void Spi_Rtcc_EE_WR(unsigned int addr,unsigned long data)
{
    struct EEPROM_byte
    {
        unsigned int  data0L  :8;
        unsigned int  data0H  :8;
        unsigned int  data1L  :8;
        unsigned int  data1H  :8;
    };
    union EEPROM_REG
    {
       unsigned long         all;
       struct   EEPROM_byte  byte;
    }Eeprom;

    Eeprom.all = data;

    Spi_Rtcc_EEWRITE_Enable(1);

    RTC_CS;

    SPI_Write(SPI_RTCC_EEWRITE);        // CMD
    SPI_Write(addr);                    // Addr
    SPI_Write(Eeprom.byte.data0H);      // Data 0
    SPI_Write(Eeprom.byte.data0L);
    SPI_Write(Eeprom.byte.data1H);      // Data 1
    SPI_Write(Eeprom.byte.data1L);

    RTC_DS;

    Spi_Rtcc_EEWRITE_Enable(0);
}

unsigned long Eeprom_RD(unsigned int addr) // SPI read from the SPI RTCC
{
    struct EEPROM_byte
    {
        unsigned int  data0L  :8;
        unsigned int  data0H  :8;
        unsigned int  data1L  :8;
        unsigned int  data1H  :8;
    };
    union EEPROM_REG
    {
       unsigned long         all;
       struct   EEPROM_byte  byte;
    }Eeprom;

    RTC_CS;                          // START SPI COMM

    SPI_Write(SPI_RTCC_EEREAD);      // send the SPI READ command
    SPI_Write(addr);                 // send the register's address
    Eeprom.byte.data0H = SPI_READ(); // read the result and store it
    Eeprom.byte.data0L = SPI_READ();
    Eeprom.byte.data1H = SPI_READ();
    Eeprom.byte.data1L = SPI_READ();

    RTC_DS;                          // stop SPI COMM

    return Eeprom.all;
}      //  return the read result

void Spi_EE_Reset(unsigned int addr,unsigned long long data)
{
    struct EEPROM_byte
    {
        unsigned int  data0L  :8;
        unsigned int  data0H  :8;
        unsigned int  data1L  :8;
        unsigned int  data1H  :8;
        unsigned int  data2L  :8;
        unsigned int  data2H  :8;
        unsigned int  data3L  :8;
        unsigned int  data3H  :8;
    };
    union EEPROM_REG
    {
       unsigned long long    all;
       struct   EEPROM_byte  byte;
    }Eeprom;

    Eeprom.all = data;
    addr = addr*8;

    Spi_Rtcc_EEWRITE_Enable(1);

    RTC_CS;

    SPI_Write(SPI_RTCC_EEWRITE);        // CMD
    SPI_Write(addr);                    // Addr
    SPI_Write(Eeprom.byte.data0H);      // Data 0
    SPI_Write(Eeprom.byte.data0L);
    SPI_Write(Eeprom.byte.data1H);      // Data 1
    SPI_Write(Eeprom.byte.data1L);
    SPI_Write(Eeprom.byte.data2H);      // Data 0
    SPI_Write(Eeprom.byte.data2L);
    SPI_Write(Eeprom.byte.data3H);      // Data 1
    SPI_Write(Eeprom.byte.data3L);

    RTC_DS;

    Spi_Rtcc_EEWRITE_Enable(0);
}
