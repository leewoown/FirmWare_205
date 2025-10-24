// TI File $Revision: /main/1 $
// Checkin $Date: August 18, 2006   13:46:25 $
//###########################################################################
//
// FILE:	DSP2833x_Gpio.c
//
// TITLE:	DSP2833x General Purpose I/O Initialization & Support Functions.
//
//###########################################################################
// $TI Release: DSP2833x/DSP2823x C/C++ Header Files V1.31 $
// $Release Date: August 4, 2009 $
//###########################################################################

#include "DSP2833x_Device.h"     // DSP2833x Headerfile Include File
#include "DSP2833x_Examples.h"   // DSP2833x Examples Include File

//---------------------------------------------------------------------------
// InitGpio: 
//---------------------------------------------------------------------------
// This function initializes the Gpio to a known (default) state.
//
// For more details on configuring GPIO's as peripheral functions,
// refer to the individual peripheral examples and/or GPIO setup example. 

void InitGpio(void)
{
   EALLOW;
   
   // Each GPIO pin can be: 
   // a) a GPIO input/output
   // b) peripheral function 1
   // c) peripheral function 2
   // d) peripheral function 3
   // By default, all are GPIO Inputs
//  General purpose I/O 선택 및 Function  초기화 
    GpioCtrlRegs.GPAMUX1.all = 0x0000;     			// GPIO functionality GPIO0-GPIO15
    GpioCtrlRegs.GPAMUX2.all = 0x0000;    			// GPIO functionality GPIO16-GPIO31
    GpioCtrlRegs.GPBMUX1.all = 0x0000;     			// GPIO functionality GPIO32-GPIO39
    GpioCtrlRegs.GPBMUX2.all = 0x0000;     			// GPIO functionality GPIO48-GPIO63
    GpioCtrlRegs.GPCMUX1.all = 0x0000;     			// GPIO functionality GPIO64-GPIO79
    GpioCtrlRegs.GPCMUX2.all = 0x0000;     			// GPIO functionality GPIO80-GPIO95

//  General purpose I/O 선택 및 Function 설정 
	GpioCtrlRegs.GPAMUX1.bit.GPIO0  = PORT; 		// PWW
	GpioCtrlRegs.GPAMUX1.bit.GPIO1  = PORT;			//DSP TEST H14
	GpioCtrlRegs.GPAMUX1.bit.GPIO2  = PORT; 		// PWW
	GpioCtrlRegs.GPAMUX1.bit.GPIO3  = PORT;			//DSP TEST H15
	GpioCtrlRegs.GPAMUX1.bit.GPIO4  = FUNCTION;		// PWW
	GpioCtrlRegs.GPAMUX1.bit.GPIO5  = PORT;			//DSP TEST H16
	GpioCtrlRegs.GPAMUX1.bit.GPIO6  = FUNCTION;    	// PWW
    GpioCtrlRegs.GPAMUX1.bit.GPIO7  = PORT;			//DSP TEST H17

	GpioCtrlRegs.GPAMUX1.bit.GPIO8  = 3; 		  	// ADC A
	GpioCtrlRegs.GPAMUX1.bit.GPIO9  = 2;   	        // BOOST 사용하지 않음
	GpioCtrlRegs.GPAMUX1.bit.GPIO10 = 3; 		 	// ADC B
	GpioCtrlRegs.GPAMUX1.bit.GPIO11 = 2; 		    // DSP TEST H18
	GpioCtrlRegs.GPAMUX1.bit.GPIO12 = PORT; 		// SPI ENABLE1(74LS139)
	GpioCtrlRegs.GPAMUX1.bit.GPIO13 = PORT;  		// SPI ENABLE2(74LS139)
	GpioCtrlRegs.GPAMUX1.bit.GPIO14 = 2;			// SCIB TX
	GpioCtrlRegs.GPAMUX1.bit.GPIO15 = 2;			// SCIB RX

	GpioCtrlRegs.GPAMUX2.bit.GPIO16 = 2;			//SPISMOA
	GpioCtrlRegs.GPAMUX2.bit.GPIO17 = 2;			//SPISOMIA
	GpioCtrlRegs.GPAMUX2.bit.GPIO18 = 2;			//SPICLKA
	GpioCtrlRegs.GPAMUX2.bit.GPIO19 = 2;			//SPISTEA
	GpioCtrlRegs.GPAMUX2.bit.GPIO20 = 3;			//CANTXB
	GpioCtrlRegs.GPAMUX2.bit.GPIO21 = PORT;			//CANRXB
	GpioCtrlRegs.GPAMUX2.bit.GPIO22 = PORT;		    // INT1
	GpioCtrlRegs.GPAMUX2.bit.GPIO23 = PORT;		    // INT2

	GpioCtrlRegs.GPAMUX2.bit.GPIO24 = PORT;		    // SCI CON
	GpioCtrlRegs.GPAMUX2.bit.GPIO25 = PORT;		    // CAN CON
	GpioCtrlRegs.GPAMUX2.bit.GPIO26 = PORT;		    // EEPROM CON W/P
	GpioCtrlRegs.GPAMUX2.bit.GPIO27 = PORT;		    // EEPROM CON W/P
	GpioCtrlRegs.GPAMUX2.bit.GPIO28 = FUNCTION;		// SCI RXA

	GpioCtrlRegs.GPAMUX2.bit.GPIO29 = FUNCTION;  	// XA19
	GpioCtrlRegs.GPAMUX2.bit.GPIO30 = 3;  			// XA18
	GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 3;  			// XA17

	GpioCtrlRegs.GPBMUX1.bit.GPIO32 = FUNCTION;	    //I2C DATA
	GpioCtrlRegs.GPBMUX1.bit.GPIO33 = FUNCTION;	    //I2C CLK
	GpioCtrlRegs.GPBMUX1.bit.GPIO34 = 3;  			// XREADY
	GpioCtrlRegs.GPBMUX1.bit.GPIO35 = 1; 			// XRNW
	GpioCtrlRegs.GPBMUX1.bit.GPIO36 = 3;  			// XZCS0
	GpioCtrlRegs.GPBMUX1.bit.GPIO37 = 1;  			// SCIA CON
	GpioCtrlRegs.GPBMUX1.bit.GPIO38 = 3;  			// XWE0
	GpioCtrlRegs.GPBMUX1.bit.GPIO39 = 3;  			// XA16

	GpioCtrlRegs.GPBMUX1.bit.GPIO40 = PORT;  		// XA0/XWE1n   :: DRIVE D
	GpioCtrlRegs.GPBMUX1.bit.GPIO41 = PORT;     	// XA1
	GpioCtrlRegs.GPBMUX1.bit.GPIO42 = PORT;  		// XA2
	GpioCtrlRegs.GPBMUX1.bit.GPIO43 = PORT;  		// XA3
	GpioCtrlRegs.GPBMUX1.bit.GPIO44 = PORT; 		// XA4
	GpioCtrlRegs.GPBMUX1.bit.GPIO45 = PORT; 		// XA5
	GpioCtrlRegs.GPBMUX1.bit.GPIO46 = PORT;  		// XA6
	GpioCtrlRegs.GPBMUX1.bit.GPIO47 = PORT;  		// XA7

	
	GpioCtrlRegs.GPBMUX2.bit.GPIO48 = PORT;		    //CANB CON
	GpioCtrlRegs.GPBMUX2.bit.GPIO49 = PORT;		    //DSP TEST13
	GpioCtrlRegs.GPBMUX2.bit.GPIO50 = PORT;		    //DSP TEST12
	GpioCtrlRegs.GPBMUX2.bit.GPIO51 = PORT;		    //DSP TEST11
	GpioCtrlRegs.GPBMUX2.bit.GPIO52 = PORT;		    //DSP TEST10
	GpioCtrlRegs.GPBMUX2.bit.GPIO53 = PORT;		    //DSP TEST09
	GpioCtrlRegs.GPBMUX2.bit.GPIO54 = PORT;		    //DSP TEST08
 	GpioCtrlRegs.GPBMUX2.bit.GPIO55 = PORT;		    //DSP TEST07

	GpioCtrlRegs.GPBMUX2.bit.GPIO56 = PORT;		    //DSP TEST06
	GpioCtrlRegs.GPBMUX2.bit.GPIO57 = PORT;		    //DSP TEST05
	GpioCtrlRegs.GPBMUX2.bit.GPIO58 = PORT;		    //DSP TEST04
	GpioCtrlRegs.GPBMUX2.bit.GPIO59 = PORT;		    //DSP TEST03
	GpioCtrlRegs.GPBMUX2.bit.GPIO60 = PORT;		    //DSP TEST02
	GpioCtrlRegs.GPBMUX2.bit.GPIO61 = PORT;		    //DSP TEST01
	GpioCtrlRegs.GPBMUX2.bit.GPIO62 = FUNCTION;	    //SCI RXC
	GpioCtrlRegs.GPBMUX2.bit.GPIO63 = FUNCTION;	    //SCI TXC

	
	GpioCtrlRegs.GPCMUX1.bit.GPIO64 = 3;			// XD15
	GpioCtrlRegs.GPCMUX1.bit.GPIO65 = PORT;  		// XD14 :: DRIVE R
	GpioCtrlRegs.GPCMUX1.bit.GPIO66 = 3;  		   	// XD13
	GpioCtrlRegs.GPCMUX1.bit.GPIO67 = PORT;  		// XD12
	GpioCtrlRegs.GPCMUX1.bit.GPIO68 = 3;  		   	// XD11
	GpioCtrlRegs.GPCMUX1.bit.GPIO69 = 3;  		   	// XD10
	GpioCtrlRegs.GPCMUX1.bit.GPIO70 = 3;  		   	// XD19
	GpioCtrlRegs.GPCMUX1.bit.GPIO71 = 3;  		   	// XD8
	GpioCtrlRegs.GPCMUX1.bit.GPIO72 = 3;  		   	// XD7
	GpioCtrlRegs.GPCMUX1.bit.GPIO73 = 3;  		   	// XD6
	GpioCtrlRegs.GPCMUX1.bit.GPIO74 = 3;  		   	// XD5
	GpioCtrlRegs.GPCMUX1.bit.GPIO75 = 3;  		   	// XD4
	GpioCtrlRegs.GPCMUX1.bit.GPIO76 = 3;  		   	// XD3
	GpioCtrlRegs.GPCMUX1.bit.GPIO77 = PORT;  		// XD2 ::
	GpioCtrlRegs.GPCMUX1.bit.GPIO78 = 3;  		   	// XD1
	GpioCtrlRegs.GPCMUX1.bit.GPIO79 = PORT;  		// XD0

	GpioCtrlRegs.GPCMUX2.bit.GPIO80 = 3;  		   	// XA8
	GpioCtrlRegs.GPCMUX2.bit.GPIO81 = 3;  		   	// XA9
	GpioCtrlRegs.GPCMUX2.bit.GPIO82 = 3;  		   	// XA10
	GpioCtrlRegs.GPCMUX2.bit.GPIO83 = 3;  		   	// XA11
	GpioCtrlRegs.GPCMUX2.bit.GPIO84 = 3;  		   	// XA12
	GpioCtrlRegs.GPCMUX2.bit.GPIO85 = 3;  		   	// XA13
	GpioCtrlRegs.GPCMUX2.bit.GPIO86 = 3;  		   	// XA14
	GpioCtrlRegs.GPCMUX2.bit.GPIO87 = 3;  		   	// XA15
	


// Configures the GPIO pin as an input or output


//////////////////////////////////////////////////////////////////////////
	GpioCtrlRegs.GPADIR.all = 0x0000;      // GPIO0-GPIO31 초기화 
    GpioCtrlRegs.GPBDIR.all = 0x0000;      // GPIO32-GPIO63 초기화
    GpioCtrlRegs.GPCDIR.all = 0x0000;      // GPI064-GPIO95 초기화

	GpioCtrlRegs.GPADIR.bit.GPIO0=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO1=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO2=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO3=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO4=OUTPUT;	
	GpioCtrlRegs.GPADIR.bit.GPIO5=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO6=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO7=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO8=INPUT;
	
	GpioCtrlRegs.GPADIR.bit.GPIO9 =OUTPUT;      // SCI-B Tx
	GpioCtrlRegs.GPADIR.bit.GPIO10=INPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO11=INPUT;       // SCI-B Rx
	GpioCtrlRegs.GPADIR.bit.GPIO12=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO13=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO14=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO15=INPUT;
	
	GpioCtrlRegs.GPADIR.bit.GPIO16=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO17=INPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO18=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO19=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO20=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO21=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO22=INPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO23=INPUT;

	GpioCtrlRegs.GPADIR.bit.GPIO24=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO25=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO26=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO27=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO28=INPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO29=OUTPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO30=INPUT;
	GpioCtrlRegs.GPADIR.bit.GPIO31=OUTPUT; 

	GpioCtrlRegs.GPBDIR.bit.GPIO32=OUTPUT;
	GpioCtrlRegs.GPBDIR.bit.GPIO33=OUTPUT;
	GpioCtrlRegs.GPBDIR.bit.GPIO34=OUTPUT;	    //XREADY
	GpioCtrlRegs.GPBDIR.bit.GPIO35=OUTPUT;
	GpioCtrlRegs.GPBDIR.bit.GPIO36=OUTPUT;	    // XZCS0
	GpioCtrlRegs.GPBDIR.bit.GPIO37=OUTPUT; 
	GpioCtrlRegs.GPBDIR.bit.GPIO38=OUTPUT;	    //XWE0
	GpioCtrlRegs.GPBDIR.bit.GPIO39=OUTPUT;	    //ADD16
	
	GpioCtrlRegs.GPBDIR.bit.GPIO40=INPUT;	    //ADD00
	GpioCtrlRegs.GPBDIR.bit.GPIO41=OUTPUT;	    //ADD01
	GpioCtrlRegs.GPBDIR.bit.GPIO42=OUTPUT;	    //ADD02
	GpioCtrlRegs.GPBDIR.bit.GPIO43=OUTPUT;	    //ADD03
	GpioCtrlRegs.GPBDIR.bit.GPIO44=OUTPUT;	    //ADD04
	GpioCtrlRegs.GPBDIR.bit.GPIO45=OUTPUT;	    //ADD05
	GpioCtrlRegs.GPBDIR.bit.GPIO46=OUTPUT;	    //ADD06
	GpioCtrlRegs.GPBDIR.bit.GPIO47=OUTPUT;	    //ADD07

	GpioCtrlRegs.GPBDIR.bit.GPIO48=OUTPUT;
	GpioCtrlRegs.GPBDIR.bit.GPIO49=INPUT;		// DSP TEST13
	GpioCtrlRegs.GPBDIR.bit.GPIO50=INPUT;		// MMI 노브 카운터 
	GpioCtrlRegs.GPBDIR.bit.GPIO51=INPUT;		// MMI 노브 카운터
	GpioCtrlRegs.GPBDIR.bit.GPIO52=INPUT;		// DSP TEST10
	GpioCtrlRegs.GPBDIR.bit.GPIO53=INPUT;		// DSP TEST09
	GpioCtrlRegs.GPBDIR.bit.GPIO54=OUTPUT;	    // DSP TEST08
	GpioCtrlRegs.GPBDIR.bit.GPIO55=OUTPUT;	    // DSP TEST07
	
	GpioCtrlRegs.GPBDIR.bit.GPIO56=OUTPUT;	    // DSP TEST06
	GpioCtrlRegs.GPBDIR.bit.GPIO57=OUTPUT;	    // DSP TEST05
	GpioCtrlRegs.GPBDIR.bit.GPIO58=OUTPUT;	    // DSP TEST04
	GpioCtrlRegs.GPBDIR.bit.GPIO59=OUTPUT;	    // DSP TEST03
	GpioCtrlRegs.GPBDIR.bit.GPIO60=OUTPUT;	    // DSP TEST02
	GpioCtrlRegs.GPBDIR.bit.GPIO61=OUTPUT;	    // DSP TEST01
	GpioCtrlRegs.GPBDIR.bit.GPIO62=INPUT;	    // SCI RXC
	GpioCtrlRegs.GPBDIR.bit.GPIO63=OUTPUT;	    // SCI TXC

	GpioCtrlRegs.GPCDIR.bit.GPIO64=INPUT;		// DATA15
	GpioCtrlRegs.GPCDIR.bit.GPIO65=INPUT;		// DATA14
	GpioCtrlRegs.GPCDIR.bit.GPIO66=INPUT;		// DATA13
	GpioCtrlRegs.GPCDIR.bit.GPIO67=INPUT;		// DATA12
	GpioCtrlRegs.GPCDIR.bit.GPIO68=INPUT;		// DATA11
	GpioCtrlRegs.GPCDIR.bit.GPIO69=INPUT;		// DATA10
	GpioCtrlRegs.GPCDIR.bit.GPIO70=INPUT;		// DATA09
	GpioCtrlRegs.GPCDIR.bit.GPIO71=INPUT;		// DATA08

	GpioCtrlRegs.GPCDIR.bit.GPIO72=INPUT;		// DATA07
	GpioCtrlRegs.GPCDIR.bit.GPIO73=INPUT;		// DATA06
	GpioCtrlRegs.GPCDIR.bit.GPIO74=INPUT;		// DATA05
	GpioCtrlRegs.GPCDIR.bit.GPIO75=INPUT;		// DATA04
	GpioCtrlRegs.GPCDIR.bit.GPIO76=INPUT;		// DATA03
	GpioCtrlRegs.GPCDIR.bit.GPIO77=INPUT;		// DATA02
	GpioCtrlRegs.GPCDIR.bit.GPIO78=INPUT;		// DATA01
	GpioCtrlRegs.GPCDIR.bit.GPIO79=INPUT;		// DATA00

	GpioCtrlRegs.GPCDIR.bit.GPIO80=OUTPUT;		// ADD08
	GpioCtrlRegs.GPCDIR.bit.GPIO81=OUTPUT;		// ADD09
	GpioCtrlRegs.GPCDIR.bit.GPIO82=OUTPUT;		// ADD10
	GpioCtrlRegs.GPCDIR.bit.GPIO83=OUTPUT;		// ADD11
	GpioCtrlRegs.GPCDIR.bit.GPIO84=OUTPUT;		// ADD12
	GpioCtrlRegs.GPCDIR.bit.GPIO85=OUTPUT;		// ADD13
	GpioCtrlRegs.GPCDIR.bit.GPIO86=OUTPUT;		// ADD14
	GpioCtrlRegs.GPCDIR.bit.GPIO87=OUTPUT;		// ADD15
	
    GpioCtrlRegs.GPAQSEL1.all = 0x0000;    // GPIO0-GPIO15 Synch to SYSCLKOUT
    GpioCtrlRegs.GPAQSEL2.all = 0x0000;    // GPIO16-GPIO31 Synch to SYSCLKOUT
    GpioCtrlRegs.GPBQSEL1.all = 0x0000;    // GPIO32-GPIO39 Synch to SYSCLKOUT
    GpioCtrlRegs.GPBQSEL2.all = 0x0000;    // GPIO48-GPIO63 Synch to SYSCLKOUT
  
    GpioCtrlRegs.GPAPUD.all = 0x0000;      // Pullup's enabled GPIO0-GPIO31
    GpioCtrlRegs.GPBPUD.all = 0x0000;      // Pullup's enabled GPIO32-GPIO63

    GpioCtrlRegs.GPBPUD.bit.GPIO40 = 1;      // Pullup's enabled GPIO32-GPIO63
    GpioCtrlRegs.GPBPUD.bit.GPIO42 = 1;      // Pullup's enabled GPIO32-GPIO63

    GpioCtrlRegs.GPCPUD.all = 0x0000;      // Pullup's enabled GPIO64-GPIO79
   	
	GpioDataRegs.GPCSET.bit.GPIO64=1;
	GpioDataRegs.GPCSET.bit.GPIO65=1;
	GpioDataRegs.GPCSET.bit.GPIO66=1;



   EDIS;

}	
	
//===========================================================================
// End of file.
//===========================================================================
