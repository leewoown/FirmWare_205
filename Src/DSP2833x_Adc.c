// TI File $Revision: /main/5 $
// Checkin $Date: October 23, 2007   13:34:09 $
//###########################################################################
//
// FILE:	DSP2833x_Adc.c
//
// TITLE:	DSP2833x ADC Initialization & Support Functions.
//
//###########################################################################
// $TI Release: DSP2833x/DSP2823x C/C++ Header Files V1.31 $
// $Release Date: August 4, 2009 $
//###########################################################################

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File

#define CPU_CLOCK_SPEED      6.6667L   // for a 150MHz CPU clock speed
#define ADC_usDELAY 5000L
//#define DELAY_US(A)  DSP28x_usDelay(((((long double) A * 1000.0L) / (long double)CPU_CLOCK_SPEED) - 9.0L) / 5.0L)

/*------------------------------------------------------------------------------
 F280X Register ADCTRL1
------------------------------------------------------------------------------*/
#define ADC_SUS_MODE0         			0x0000
#define ADC_SUS_MODE1         			0X1000
#define ADC_SUS_MODE2         			0x2000
#define ADC_SUS_MODE3         			0X3000
#define ADC_RESET_FLAG        			0x4000

#define ADC_ACQ_PS_1            		0x0000
#define ADC_ACQ_PS_2            		0x0100
#define ADC_ACQ_PS_3            		0x0200
#define ADC_ACQ_PS_4            		0x0300
#define ADC_ACQ_PS_5            		0x0400
#define ADC_ACQ_PS_6            		0x0500
#define ADC_ACQ_PS_7            		0x0600
#define ADC_ACQ_PS_8            		0x0700
#define ADC_ACQ_PS_9            		0x0800
#define ADC_ACQ_PS_10         		 	0x0900
#define ADC_ACQ_PS_11          			0x0A00
#define ADC_ACQ_PS_12          			0x0B00
#define ADC_ACQ_PS_13          			0x0C00
#define ADC_ACQ_PS_14          			0x0D00
#define ADC_ACQ_PS_15          			0x0E00
#define ADC_ACQ_PS_16          			0x0F00

#define ADC_CPS_1               		0x0000
#define ADC_CPS_2               		0x0080
#define ADC_CONT_RUN           			0x0040
#define ADC_SEQ_CASC					0x0010
#define ADC_SEQ_DUAL            		0x0000

/*------------------------------------------------------------------------------
 F280X Register ADCTRL2
------------------------------------------------------------------------------*/
#define ADC_EPWM_SOCB        			0x8000
#define ADC_RST_SEQ1            		0x4000
#define ADC_SOC_SEQ1            		0x2000

#define ADC_INT_ENA_SEQ1        		0x0800
#define ADC_INT_MODE_SEQ1       		0X0400
#define ADC_EPWM_SOCA_SEQ1     			0x0100

#define ADC_EXT_SOC_SEQ1        		0x0080
#define ADC_RST_SEQ2            		0x0040
#define ADC_SOC_SEQ2            		0x0020

#define ADC_INT_ENA_SEQ2        		0x0008
#define ADC_INT_MODE_SEQ2       		0x0004
#define ADC_EPWM_SOCB_SEQ2     			0x0001

/*------------------------------------------------------------------------------
 F280X Register ADCTRL3
------------------------------------------------------------------------------*/
#define ADC_RFDN                		0x0080
#define ADC_BGDN                		0x0040
#define ADC_PWDN                		0x0020

#define ADC_CLKPS_X_1          			0x0000
#define ADC_CLKPS_X_2           		0x0002
#define ADC_CLKPS_X_4           		0x0004
#define ADC_CLKPS_X_6           		0x0006
#define ADC_CLKPS_X_8           		0x0008
#define ADC_CLKPS_X_10          		0x000A
#define ADC_CLKPS_X_12          		0x000C
#define ADC_CLKPS_X_14          		0x000E
#define ADC_CLKPS_X_16          		0x0010
#define ADC_CLKPS_X_18          		0x0012
#define ADC_CLKPS_X_20          		0x0014
#define ADC_CLKPS_X_22         			0x0016
#define ADC_CLKPS_X_24          		0x0018
#define ADC_CLKPS_X_26          		0x001A
#define ADC_CLKPS_X_28          		0x001C
#define ADC_CLKPS_X_30          		0x001E

#define ADC_SMODE_SIMULTANEOUS  		0x0001
#define ADC_SMODE_SEQUENTIAL    		0x0000

#define ADCTRL1_INIT_STATE_BIPOLAR  ADC_SUS_MODE0+ ADC_ACQ_PS_16 + \
                                    ADC_CPS_2 + ADC_SEQ_CASC

#define ADCTRL2_INIT_STATE_BIPOLAR  ADC_SOC_SEQ1 

//---------------------------------------------------------------------------
// InitAdc:
//---------------------------------------------------------------------------
// This function initializes ADC to a known state.
//
void InitAdc(void)
{
  	  extern void DSP28x_usDelay(Uint32 Count);


   // *IMPORTANT*
	// The ADC_cal function, which  copies the ADC calibration values from TI reserved
	// OTP into the ADCREFSEL and ADCOFFTRIM registers, occurs automatically in the
	// Boot ROM. If the boot ROM code is bypassed during the debug process, the
	// following function MUST be called for the ADC to function according
	// to specification. The clocks to the ADC MUST be enabled before calling this
	// function.
	// See the device data manual and/or the ADC Reference
	// Manual for more information.

	EALLOW;

	SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 3;
	ADC_cal();

	EDIS;

	AdcRegs.ADCTRL1.all = ADC_RESET_FLAG; 		// Reset the ADC Module
	asm(" NOP ");
	asm(" NOP ");  
	asm(" NOP ");
	asm(" NOP ");  

//	AdcRegs.ADCTRL3.all = 0x00E0; // Power up bandgap/reference/ADC circuits
	AdcRegs.ADCTRL3.bit.ADCBGRFDN = 0x3;

	DELAY_US(5000L);         	  // Delay 5ms before converting ADC channels
	DELAY_US(5000L);         	  // Delay 5ms before converting ADC channels
	DELAY_US(5000L);         	  // Delay 5ms before converting ADC channels

 	AdcRegs.ADCTRL3.bit.ADCPWDN = 1;
	DELAY_US(5000L); 
	DELAY_US(5000L); 
	DELAY_US(5000L); 

	// Set ADC core clock prescaler
	// 12.5MHz = HSPCLK/((ADCTRL3.ADCCLKPS * 2)*(ADCTRL1.bit.CPS + 1)) = (150MHz/2)/6
	// 781.250 kHZ conversion rate 

	AdcRegs.ADCTRL3.bit.ADCCLKPS = 3;
//	AdcRegs.ADCTRL3.bit.ADCCLKPS = 0;
//	AdcRegs.ADCTRL3.bit.ADCCLKPS = 6;

	AdcRegs.ADCTRL1.all = ADCTRL1_INIT_STATE_BIPOLAR;	// Set up ADCTRL1 register 
    AdcRegs.ADCTRL2.all = ADCTRL2_INIT_STATE_BIPOLAR; 
	AdcRegs.ADCMAXCONV.all = 0xf;
	AdcRegs.ADCCHSELSEQ1.all = 0x3210;
	AdcRegs.ADCCHSELSEQ2.all = 0x7654;
	AdcRegs.ADCCHSELSEQ3.all = 0xBA98;
	AdcRegs.ADCCHSELSEQ4.all = 0xFEDC;
	AdcRegs.ADCREFSEL.bit.rsvd1=39;
	AdcRegs.ADCREFSEL.bit.REF_SEL = 1;                 // Set up the ADC reference select register
 	AdcRegs.ADCOFFTRIM.bit.OFFSET_TRIM = 80;
					
}

//===========================================================================
// End of file.
//===========================================================================
