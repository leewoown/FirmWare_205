//###########################################################################
//
// FILE:	DSP2833x_ECan.c
//
// TITLE:	DSP2833x Enhanced CAN Initialization & Support Functions.
//
//###########################################################################
#include "DSP28x_Project.h"

//---------------------------------------------------------------------------
// InitECan:
//---------------------------------------------------------------------------
// This function initializes the eCAN module to a known state.
//
void InitECan(void)
{
    InitECana();
    InitECanb();
}

void InitECana(void)                        // Initialize eCAN-A module
{
    struct ECAN_REGS ECanaShadow;

    EALLOW;                                         // EALLOW enables access to protected bits
                                                    // Configure eCAN RX and TX pins for CAN operation using eCAN regs
    ECanaShadow.CANTIOC.all = ECanaRegs.CANTIOC.all;
    ECanaShadow.CANTIOC.bit.TXFUNC = 1;
    ECanaRegs.CANTIOC.all = ECanaShadow.CANTIOC.all;

    ECanaShadow.CANRIOC.all = ECanaRegs.CANRIOC.all;
    ECanaShadow.CANRIOC.bit.RXFUNC = 1;
    ECanaRegs.CANRIOC.all = ECanaShadow.CANRIOC.all;

    // Configure eCAN for HECC mode - (reqd to access mailboxes 16 thru 31)
    // HECC mode also enables time-stamping feature
    ECanaShadow.CANMC.all = ECanaRegs.CANMC.all;
    ECanaShadow.CANMC.bit.SCB = 1;
    ECanaShadow.CANMC.bit.ABO = 1;
    ECanaRegs.CANMC.all = ECanaShadow.CANMC.all;

    // Initialize all bits of 'Master Control Field' to zero
    // Some bits of MSGCTRL register come up in an unknown state. For proper operation,
    // all bits (including reserved bits) of MSGCTRL must be initialized to zero

    ECanaMboxes.MBOX0.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX1.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX2.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX3.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX4.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX5.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX6.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX7.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX8.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX9.MSGCTRL.all  = 0x00000000;
    ECanaMboxes.MBOX10.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX11.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX12.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX13.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX14.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX15.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX16.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX17.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX18.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX19.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX20.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX21.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX22.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX23.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX24.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX25.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX26.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX27.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX28.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX29.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX30.MSGCTRL.all = 0x00000000;
    ECanaMboxes.MBOX31.MSGCTRL.all = 0x00000000;
                                    // TAn, RMPn, GIFn bits are all zero upon reset and are cleared again
                                    // as a matter of precaution.
    ECanaRegs.CANTA.all   = 0xFFFFFFFF;             // Clear all TAn bits
    ECanaRegs.CANRMP.all  = 0xFFFFFFFF;             // Clear all RMPn bits
    ECanaRegs.CANGIF0.all = 0xFFFFFFFF;             // Clear all interrupt flag bits
    ECanaRegs.CANGIF1.all = 0xFFFFFFFF;
                                                      //Identifier
    ECanaMboxes.MBOX0.MSGID.all     = 0;
    ECanaMboxes.MBOX1.MSGID.all     = 0;
    ECanaMboxes.MBOX2.MSGID.all     = 0;
    ECanaMboxes.MBOX3.MSGID.all     = 0;
    ECanaMboxes.MBOX4.MSGID.all     = 0;
    ECanaMboxes.MBOX5.MSGID.all     = 0;
    ECanaMboxes.MBOX6.MSGID.all     = 0;
    ECanaMboxes.MBOX7.MSGID.all     = 0;
    ECanaMboxes.MBOX8.MSGID.all     = 0;
    ECanaMboxes.MBOX9.MSGID.all     = 0;
    ECanaMboxes.MBOX10.MSGID.all    = 0;
    ECanaMboxes.MBOX11.MSGID.all    = 0;
    ECanaMboxes.MBOX12.MSGID.all    = 0;
    ECanaMboxes.MBOX13.MSGID.all    = 0;
    ECanaMboxes.MBOX14.MSGID.all    = 0;
    ECanaMboxes.MBOX15.MSGID.all    = 0;
    ECanaMboxes.MBOX16.MSGID.all    = 0;
    ECanaMboxes.MBOX17.MSGID.all    = 0;
    ECanaMboxes.MBOX18.MSGID.all    = 0;
    ECanaMboxes.MBOX19.MSGID.all    = 0;
    ECanaMboxes.MBOX20.MSGID.all    = 0;
    ECanaMboxes.MBOX21.MSGID.all    = 0;
    ECanaMboxes.MBOX22.MSGID.all    = 0;
    ECanaMboxes.MBOX23.MSGID.all    = 0;
    ECanaMboxes.MBOX24.MSGID.all    = 0;
    ECanaMboxes.MBOX25.MSGID.all    = 0;
    ECanaMboxes.MBOX26.MSGID.all    = 0;
    ECanaMboxes.MBOX27.MSGID.all    = 0;
    ECanaMboxes.MBOX28.MSGID.all    = 0;
    ECanaMboxes.MBOX29.MSGID.all    = 0;
    ECanaMboxes.MBOX30.MSGID.all    = 0;
    ECanaMboxes.MBOX31.MSGID.all    = 0;


    ECanaMboxes.MBOX0.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x110);
    ECanaMboxes.MBOX1.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x120);
    ECanaMboxes.MBOX2.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x130);
    ECanaMboxes.MBOX3.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x140);
    ECanaMboxes.MBOX4.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x150);
    ECanaMboxes.MBOX5.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x160);
    ECanaMboxes.MBOX6.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x170);
    ECanaMboxes.MBOX7.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x180);
    ECanaMboxes.MBOX8.MSGID.bit.STDMSGID    = CAN_ALIGN_1BYTE(0x190);
    ECanaMboxes.MBOX9.MSGID.bit.STDMSGID    = 0x1A0;
    ECanaMboxes.MBOX10.MSGID.bit.STDMSGID   = 0x1B0;
    ECanaMboxes.MBOX11.MSGID.bit.STDMSGID   = 0x1C0;
    ECanaMboxes.MBOX12.MSGID.bit.STDMSGID   = 0x1D0;
    ECanaMboxes.MBOX13.MSGID.bit.STDMSGID   = 0x1E0;
    ECanaMboxes.MBOX14.MSGID.bit.STDMSGID   = 0x1F0;
    ECanaMboxes.MBOX15.MSGID.bit.STDMSGID   = 0x210;
    ECanaMboxes.MBOX16.MSGID.bit.STDMSGID   = 0x220;
    ECanaMboxes.MBOX17.MSGID.bit.STDMSGID   = 0x230;
    ECanaMboxes.MBOX18.MSGID.bit.STDMSGID   = 0x240;
    ECanaMboxes.MBOX19.MSGID.bit.STDMSGID   = 0x250;

    ECanaMboxes.MBOX20.MSGID.bit.STDMSGID   = 0x260;
    ECanaMboxes.MBOX21.MSGID.bit.STDMSGID   = 0x270;
    ECanaMboxes.MBOX22.MSGID.bit.STDMSGID   = 0x280;
    ECanaMboxes.MBOX23.MSGID.bit.STDMSGID   = 0x290;
    ECanaMboxes.MBOX24.MSGID.bit.STDMSGID   = 0x2A0;
    ECanaMboxes.MBOX25.MSGID.bit.STDMSGID   = 0x2B0;
    ECanaMboxes.MBOX26.MSGID.bit.STDMSGID   = 0x2C0;
    ECanaMboxes.MBOX27.MSGID.bit.STDMSGID   = 0x2D0;
    ECanaMboxes.MBOX28.MSGID.bit.STDMSGID   = 0x2E0;
    ECanaMboxes.MBOX29.MSGID.bit.STDMSGID   = 0x2F0;
    ECanaMboxes.MBOX30.MSGID.bit.STDMSGID   = 0x3C5;
    ECanaMboxes.MBOX31.MSGID.bit.STDMSGID   = 0x300;


// Configure bit timing parameters for eCANA
    ECanaShadow.CANMC.all = ECanaRegs.CANMC.all;
    ECanaShadow.CANMC.bit.CCR = 1 ;                     // Set CCR = 1
    ECanaRegs.CANMC.all = ECanaShadow.CANMC.all;

    ECanaShadow.CANES.all = ECanaRegs.CANES.all;
    do
    {
        ECanaShadow.CANES.all = ECanaRegs.CANES.all;
    }
    while(ECanaShadow.CANES.bit.CCE != 1 );             // Wait for CCE bit to be set..
    ECanaShadow.CANBTC.all = 0;

////    // Write to the mailbox RAM field
//    ECanaShadow.CANGAM.all = ECanaRegs.CANGAM.all;
//    ECanaShadow.CANGAM.bit.AMI = 1;                 //
//    ECanaRegs.CANGAM.all   = ECanaShadow.CANGAM.all;


    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX0.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM0.bit.LAMI       = 0;                //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM0.bit.LAM_H      = CAN_LAM_1BYTE;     //1 : Don't Care
    ECanaLAMRegs.LAM0.bit.LAM_L      = 0x0000;


    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX1.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM1.bit.LAMI       = 0;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM1.bit.LAM_H      = CAN_LAM_1BYTE;
    ECanaLAMRegs.LAM1.bit.LAM_L      = 0x0000;


    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX2.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM2.bit.LAMI       = 0;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM2.bit.LAM_H      = CAN_LAM_1BYTE;     //1 : Don't Care
    ECanaLAMRegs.LAM2.bit.LAM_L      = 0x0000;


    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX3.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM3.bit.LAMI       = 0;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM3.bit.LAM_H      = CAN_LAM_1BYTE;     //1 : Don't Care
    ECanaLAMRegs.LAM3.bit.LAM_L      = 0x0000;


    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX4.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM4.bit.LAMI       = 0;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM4.bit.LAM_H      = CAN_LAM_1BYTE;     //1 : Don't Care
    ECanaLAMRegs.LAM4.bit.LAM_L      = 0x0000;

    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX5.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM5.bit.LAMI       = 0;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM5.bit.LAM_H      = CAN_LAM_1BYTE;     //1 : Don't Care
    ECanaLAMRegs.LAM5.bit.LAM_L      = 0x0000;


    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX6.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM6.bit.LAMI       = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM6.bit.LAM_H      = CAN_LAM_1BYTE;     //1 : Don't Care
    ECanaLAMRegs.LAM6.bit.LAM_L      = 0x0000;

    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX7.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM7.bit.LAMI       = 0;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM7.bit.LAM_H      = CAN_LAM_1BYTE;     //1 : Don't Care
    ECanaLAMRegs.LAM6.bit.LAM_L      = 0x0000;

    ECanaMboxes.MBOX0.MSGID.bit.IDE  = 0;
    ECanaMboxes.MBOX8.MSGID.bit.AME  = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanaLAMRegs.LAM8.bit.LAMI       = 0;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanaLAMRegs.LAM8.bit.LAM_H      = CAN_LAM_1BYTE;      //1 : Don't Care
    ECanaLAMRegs.LAM4.bit.LAM_L      = 0x0000;
    //230701
//    ECanaMboxes.MBOX29.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
//    ECanaLAMRegs.LAM29.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
//    ECanaLAMRegs.LAM29.bit.LAM_H = _LAM(MASK_2BYTE);     //1 : Don't Care
//   ECanaMboxes.MBOX5.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
//    ECanaLAMRegs.LAM5.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
//    ECanaLAMRegs.LAM5.bit.LAM_H = _LAM(MASK_1BYTE);     //1 : Don't Care
    #if (CANA_500KBPS)
    // CPU_FRQ_150MHz is defined in DSP2833x_Examples.h
    // The following block for all 150 MHz SYSCLKOUT (75 MHz CAN clock) - default. Bit rate = 1 Mbps
    //   See Note at End of File
    ECanaShadow.CANBTC.bit.BRPREG = 9;
    ECanaShadow.CANBTC.bit.TSEG2REG = 2;
    ECanaShadow.CANBTC.bit.TSEG1REG = 10;
    #endif

    #if (CANA_250KBPS)
    // CPU_FRQ_100MHz is defined in DSP2833x_Examples.h
    //The following block is only for 100 MHz SYSCLKOUT (50 MHz CAN clock). Bit rate = 1 Mbps
    // See Note at End of File
    ECanaShadow.CANBTC.bit.BRPREG = 19;
    ECanaShadow.CANBTC.bit.TSEG2REG = 2;
    ECanaShadow.CANBTC.bit.TSEG1REG = 10;
    #endif

 //   EALLOW;
    ECanaShadow.CANBTC.bit.SAM = 1;

    ECanaRegs.CANBTC.all = ECanaShadow.CANBTC.all;

    ECanaShadow.CANMC.all = ECanaRegs.CANMC.all;
    ECanaShadow.CANMC.bit.CCR = 0 ;                     // Set CCR = 0
    ECanaRegs.CANMC.all = ECanaShadow.CANMC.all;

    ECanaShadow.CANES.all = ECanaRegs.CANES.all;
    do
    {
        ECanaShadow.CANES.all = ECanaRegs.CANES.all;
    } while(ECanaShadow.CANES.bit.CCE != 0 );           // Wait for CCE bit to be  cleared..

//    EDIS;

//    EALLOW;

    ECanaShadow.CANMD.all = ECanaRegs.CANMD.all;
    ECanaShadow.CANMD.bit.MD0=1;                    // Tx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD1=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD2=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD3=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD4=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD5=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD6=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD7=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD8=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD9=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD10=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD11=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD12=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD13=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD14=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD15=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD16=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD17=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD18=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD19=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD10=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD20=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD21=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD22=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD23=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD24=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD25=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD26=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD27=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD28=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD29=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD30=1;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaShadow.CANMD.bit.MD31=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaRegs.CANMD.all = ECanaShadow.CANMD.all;

   // Enable Mailbox under test
    ECanaShadow.CANME.all = ECanaRegs.CANME.all;
    ECanaShadow.CANME.bit.ME0  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME1  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME2  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME3  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME4  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME5  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME6  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME7  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME8  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME9  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME10 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME11 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME12 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME13 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME14 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME15 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME16 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME17 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME18 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME19 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME20 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME21 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME22 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME23 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME24 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME25 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME26 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME27 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME28 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME29 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME30 = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaShadow.CANME.bit.ME31 = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanaRegs.CANME.all = ECanaShadow.CANME.all;

    ECanaShadow.CANMIM.all = ECanaRegs.CANMIM.all;
    ECanaShadow.CANMIM.bit.MIM0 = 1;                // MailBox 0踰� :ENABLE
    ECanaShadow.CANMIM.bit.MIM1 = 1;                // MailBox1
    ECanaShadow.CANMIM.bit.MIM2 = 1;                // MailBox2
    ECanaShadow.CANMIM.bit.MIM3 = 1;                // MailBox3
    ECanaShadow.CANMIM.bit.MIM4 = 1;                // MailBox4
    ECanaShadow.CANMIM.bit.MIM5 = 1;                // MailBox5
    ECanaShadow.CANMIM.bit.MIM6 = 1;                // MailBox6
    ECanaShadow.CANMIM.bit.MIM7 = 1;                // MailBox7
    ECanaShadow.CANMIM.bit.MIM8 = 1;                // MailBox8
    ECanaShadow.CANMIM.bit.MIM9 = 0;                // MailBox9
    ECanaShadow.CANMIM.bit.MIM10 = 0;               // MailBox10
    ECanaShadow.CANMIM.bit.MIM11 = 0;               // MailBox11
    ECanaShadow.CANMIM.bit.MIM12 = 0;               // MailBox12
    ECanaShadow.CANMIM.bit.MIM13 = 0;               // MailBox13
    ECanaShadow.CANMIM.bit.MIM14 = 0;               // MailBox14
    ECanaShadow.CANMIM.bit.MIM15 = 0;               // MailBox15
    ECanaShadow.CANMIM.bit.MIM16 = 0;               // MailBox16
    ECanaShadow.CANMIM.bit.MIM17 = 0;               // MailBox17
    ECanaShadow.CANMIM.bit.MIM18 = 0;               // MailBox18
    ECanaShadow.CANMIM.bit.MIM19 = 0;               // MailBox19
    ECanaShadow.CANMIM.bit.MIM20 = 0;               // MailBox20
    ECanaShadow.CANMIM.bit.MIM21 = 0;               // MailBox21
    ECanaShadow.CANMIM.bit.MIM22 = 0;               // MailBox22
    ECanaShadow.CANMIM.bit.MIM23 = 0;               // MailBox23
    ECanaShadow.CANMIM.bit.MIM24 = 0;               // MailBox24
    ECanaShadow.CANMIM.bit.MIM25 = 0;               // MailBox25
    ECanaShadow.CANMIM.bit.MIM26 = 0;               // MailBox26
    ECanaShadow.CANMIM.bit.MIM27 = 0;               // MailBox27
    ECanaShadow.CANMIM.bit.MIM28 = 0;               // MailBox28
    ECanaShadow.CANMIM.bit.MIM29 = 1;               // MailBox29
    ECanaShadow.CANMIM.bit.MIM30 = 1;               // MailBox30
//  ECanaShadow.CANMIM.bit.MIM31 = 1;               // MailBox31
    ECanaRegs.CANMIM.all   = ECanaShadow.CANMIM.all;

    ECanaShadow.CANMIL.all = ECanaRegs.CANMIL.all;          //
    ECanaShadow.CANMIL.all = 0x00000000;
    ECanaRegs.CANMIL.all  = ECanaShadow.CANMIL.all;

    ECanaShadow.CANGIM.all = ECanaRegs.CANGIM.all;
    ECanaShadow.CANGIM.bit.I0EN = 1;                // CAN 0 �뜝�럩逾ε뜝�럡�댉�뜝�럩�벀�뜝�럥諭� �뜝�럩�꽎�뜝�럡�뎽�뜝�럩�꼨  �뜝�럥六삣뜝�럡��
    ECanaRegs.CANGIM.all   = ECanaShadow.CANGIM.all;

    // Write to DLC field in Master Control reg
    ECanaMboxes.MBOX0.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX1.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX2.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX3.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX4.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX5.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX6.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX7.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX8.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX9.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX10.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX11.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX12.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX13.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX14.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX15.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX16.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX17.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX18.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX19.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX20.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX21.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX22.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX23.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX24.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX25.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX26.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX27.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX28.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX29.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX30.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanaMboxes.MBOX31.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�

    ECanaMboxes.MBOX0.MDL.all = 0x00000000;
    ECanaMboxes.MBOX0.MDH.all = 0x00000000;
    ECanaMboxes.MBOX1.MDL.all = 0x00000000;
    ECanaMboxes.MBOX1.MDH.all = 0x00000000;
    ECanaMboxes.MBOX2.MDL.all = 0x00000000;
    ECanaMboxes.MBOX2.MDH.all = 0x00000000;
    ECanaMboxes.MBOX3.MDL.all = 0x00000000;
    ECanaMboxes.MBOX3.MDH.all = 0x00000000;
    ECanaMboxes.MBOX4.MDL.all = 0x00000000;
    ECanaMboxes.MBOX4.MDH.all = 0x00000000;
    ECanaMboxes.MBOX5.MDL.all = 0x00000000;
    ECanaMboxes.MBOX5.MDH.all = 0x00000000;
    ECanaMboxes.MBOX6.MDL.all = 0x00000000;
    ECanaMboxes.MBOX6.MDH.all = 0x00000000;
    ECanaMboxes.MBOX7.MDL.all = 0x00000000;
    ECanaMboxes.MBOX7.MDH.all = 0x00000000;
    ECanaMboxes.MBOX8.MDL.all = 0x00000000;
    ECanaMboxes.MBOX8.MDH.all = 0x00000000;
    ECanaMboxes.MBOX9.MDL.all = 0x00000000;
    ECanaMboxes.MBOX9.MDH.all = 0x00000000;
    ECanaMboxes.MBOX10.MDL.all = 0x00000000;
    ECanaMboxes.MBOX10.MDH.all = 0x00000000;
    ECanaMboxes.MBOX11.MDL.all = 0x00000000;
    ECanaMboxes.MBOX11.MDH.all = 0x00000000;
    ECanaMboxes.MBOX12.MDL.all = 0x00000000;
    ECanaMboxes.MBOX12.MDH.all = 0x00000000;
    ECanaMboxes.MBOX13.MDL.all = 0x00000000;
    ECanaMboxes.MBOX13.MDH.all = 0x00000000;
    ECanaMboxes.MBOX14.MDL.all = 0x00000000;
    ECanaMboxes.MBOX14.MDH.all = 0x00000000;
    ECanaMboxes.MBOX15.MDL.all = 0x00000000;
    ECanaMboxes.MBOX15.MDH.all = 0x00000000;
    ECanaMboxes.MBOX16.MDL.all = 0x00000000;
    ECanaMboxes.MBOX16.MDH.all = 0x00000000;
    ECanaMboxes.MBOX17.MDL.all = 0x00000000;
    ECanaMboxes.MBOX17.MDH.all = 0x00000000;
    ECanaMboxes.MBOX18.MDL.all = 0x00000000;
    ECanaMboxes.MBOX18.MDH.all = 0x00000000;
    ECanaMboxes.MBOX19.MDL.all = 0x00000000;
    ECanaMboxes.MBOX19.MDH.all = 0x00000000;
    ECanaMboxes.MBOX20.MDL.all = 0x00000000;
    ECanaMboxes.MBOX20.MDH.all = 0x00000000;
    ECanaMboxes.MBOX21.MDL.all = 0x00000000;
    ECanaMboxes.MBOX21.MDH.all = 0x00000000;
    ECanaMboxes.MBOX22.MDL.all = 0x00000000;
    ECanaMboxes.MBOX22.MDH.all = 0x00000000;
    ECanaMboxes.MBOX23.MDL.all = 0x00000000;
    ECanaMboxes.MBOX23.MDH.all = 0x00000000;
    ECanaMboxes.MBOX24.MDL.all = 0x00000000;
    ECanaMboxes.MBOX24.MDH.all = 0x00000000;
    ECanaMboxes.MBOX25.MDL.all = 0x00000000;
    ECanaMboxes.MBOX25.MDH.all = 0x00000000;
    ECanaMboxes.MBOX26.MDL.all = 0x00000000;
    ECanaMboxes.MBOX26.MDH.all = 0x00000000;
    ECanaMboxes.MBOX27.MDL.all = 0x00000000;
    ECanaMboxes.MBOX27.MDH.all = 0x00000000;
    ECanaMboxes.MBOX28.MDL.all = 0x00000000;
    ECanaMboxes.MBOX28.MDH.all = 0x00000000;
    ECanaMboxes.MBOX29.MDL.all = 0x00000000;
    ECanaMboxes.MBOX29.MDH.all = 0x00000000;
    ECanaMboxes.MBOX30.MDL.all = 0x00000000;
    ECanaMboxes.MBOX30.MDH.all = 0x00000000;
    ECanaMboxes.MBOX31.MDL.all = 0x00000000;
    ECanaMboxes.MBOX31.MDH.all = 0x00000000;

    ECanaRegs.CANMC.bit.DBO = 0;
    EDIS;

}

void InitECanb(void)        // Initialize eCAN-B module
{
    struct ECAN_REGS ECanbShadow;

    EALLOW;                                         // EALLOW enables access to protected bits
                                                    // Configure eCAN RX and TX pins for CAN operation using eCAN regs
    ECanbShadow.CANTIOC.all = ECanbRegs.CANTIOC.all;
    ECanbShadow.CANTIOC.bit.TXFUNC = 1;
    ECanbRegs.CANTIOC.all = ECanbShadow.CANTIOC.all;

    ECanbShadow.CANRIOC.all = ECanbRegs.CANRIOC.all;
    ECanbShadow.CANRIOC.bit.RXFUNC = 1;
    ECanbRegs.CANRIOC.all = ECanbShadow.CANRIOC.all;

    // Configure eCAN for HECC mode - (reqd to access mailboxes 16 thru 31)
    // HECC mode also enables time-stamping feature
    ECanbShadow.CANMC.all = ECanbRegs.CANMC.all;
    ECanbShadow.CANMC.bit.SCB = 1;
    ECanbShadow.CANMC.bit.ABO = 1;
    ECanbRegs.CANMC.all = ECanbShadow.CANMC.all;

    // Initialize all bits of 'Master Control Field' to zero
    // Some bits of MSGCTRL register come up in an unknown state. For proper operation,
    // all bits (including reserved bits) of MSGCTRL must be initialized to zero

    ECanbMboxes.MBOX0.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX1.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX2.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX3.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX4.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX5.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX6.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX7.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX8.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX9.MSGCTRL.all  = 0x00000000;
    ECanbMboxes.MBOX10.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX11.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX12.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX13.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX14.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX15.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX16.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX17.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX18.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX19.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX20.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX21.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX22.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX23.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX24.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX25.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX26.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX27.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX28.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX29.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX30.MSGCTRL.all = 0x00000000;
    ECanbMboxes.MBOX31.MSGCTRL.all = 0x00000000;
                                    // TAn, RMPn, GIFn bits are all zero upon reset and are cleared again
                                    // as a matter of precaution.
    ECanbRegs.CANTA.all   = 0xFFFFFFFF;             // Clear all TAn bits
    ECanbRegs.CANRMP.all  = 0xFFFFFFFF;             // Clear all RMPn bits
    ECanbRegs.CANGIF0.all = 0xFFFFFFFF;             // Clear all interrupt flag bits
    ECanbRegs.CANGIF1.all = 0xFFFFFFFF;
                                                      //Identifier
    ECanbMboxes.MBOX0.MSGID.all     = 0;
    ECanbMboxes.MBOX1.MSGID.all     = 0;
    ECanbMboxes.MBOX2.MSGID.all     = 0;
    ECanbMboxes.MBOX3.MSGID.all     = 0;
    ECanbMboxes.MBOX4.MSGID.all     = 0;
    ECanbMboxes.MBOX5.MSGID.all     = 0;
    ECanbMboxes.MBOX6.MSGID.all     = 0;
    ECanbMboxes.MBOX7.MSGID.all     = 0;
    ECanbMboxes.MBOX8.MSGID.all     = 0;
    ECanbMboxes.MBOX9.MSGID.all     = 0;
    ECanbMboxes.MBOX10.MSGID.all    = 0;
    ECanbMboxes.MBOX11.MSGID.all    = 0;
    ECanbMboxes.MBOX12.MSGID.all    = 0;
    ECanbMboxes.MBOX13.MSGID.all    = 0;
    ECanbMboxes.MBOX14.MSGID.all    = 0;
    ECanbMboxes.MBOX15.MSGID.all    = 0;
    ECanbMboxes.MBOX16.MSGID.all    = 0;
    ECanbMboxes.MBOX17.MSGID.all    = 0;
    ECanbMboxes.MBOX18.MSGID.all    = 0;
    ECanbMboxes.MBOX19.MSGID.all    = 0;
    ECanbMboxes.MBOX20.MSGID.all    = 0;
    ECanbMboxes.MBOX21.MSGID.all    = 0;
    ECanbMboxes.MBOX22.MSGID.all    = 0;
    ECanbMboxes.MBOX23.MSGID.all    = 0;
    ECanbMboxes.MBOX24.MSGID.all    = 0;
    ECanbMboxes.MBOX25.MSGID.all    = 0;
    ECanbMboxes.MBOX26.MSGID.all    = 0;
    ECanbMboxes.MBOX27.MSGID.all    = 0;
    ECanbMboxes.MBOX28.MSGID.all    = 0;
    ECanbMboxes.MBOX29.MSGID.all    = 0;
    ECanbMboxes.MBOX30.MSGID.all    = 0;
    ECanbMboxes.MBOX31.MSGID.all    = 0;


    ECanbMboxes.MBOX0.MSGID.bit.STDMSGID    = 0x600;
    ECanbMboxes.MBOX1.MSGID.bit.STDMSGID    = 0x700;
    ECanbMboxes.MBOX2.MSGID.bit.STDMSGID    = 0x701;
    ECanbMboxes.MBOX3.MSGID.bit.STDMSGID    = 0x003;
    ECanbMboxes.MBOX4.MSGID.bit.STDMSGID    = 0x003;
    ECanbMboxes.MBOX5.MSGID.bit.STDMSGID    = 0x004;
    ECanbMboxes.MBOX6.MSGID.bit.STDMSGID    = 0x006;
    ECanbMboxes.MBOX7.MSGID.bit.STDMSGID    = 0x007;
    ECanbMboxes.MBOX8.MSGID.bit.STDMSGID    = 0x008;
    ECanbMboxes.MBOX9.MSGID.bit.STDMSGID    = 0x009;
    ECanbMboxes.MBOX10.MSGID.bit.STDMSGID   = 0x00A;
    ECanbMboxes.MBOX11.MSGID.bit.STDMSGID   = 0x00B;
    ECanbMboxes.MBOX12.MSGID.bit.STDMSGID   = 0x00C;
    ECanbMboxes.MBOX13.MSGID.bit.STDMSGID   = 0x00D;
    ECanbMboxes.MBOX14.MSGID.bit.STDMSGID   = 0x00E;
    ECanbMboxes.MBOX15.MSGID.bit.STDMSGID   = 0x00F;
    ECanbMboxes.MBOX16.MSGID.bit.STDMSGID   = 0x010;
    ECanbMboxes.MBOX17.MSGID.bit.STDMSGID   = 0x011;
    ECanbMboxes.MBOX18.MSGID.bit.STDMSGID   = 0x012;
    ECanbMboxes.MBOX19.MSGID.bit.STDMSGID   = 0x013;

    ECanbMboxes.MBOX20.MSGID.bit.STDMSGID   = 0x014;
    ECanbMboxes.MBOX21.MSGID.bit.STDMSGID   = 0x015;
    ECanbMboxes.MBOX22.MSGID.bit.STDMSGID   = 0x016;
    ECanbMboxes.MBOX23.MSGID.bit.STDMSGID   = 0x017;
    ECanbMboxes.MBOX24.MSGID.bit.STDMSGID   = 0x018;
    ECanbMboxes.MBOX25.MSGID.bit.STDMSGID   = 0x019;
    ECanbMboxes.MBOX26.MSGID.bit.STDMSGID   = 0x020;
    ECanbMboxes.MBOX27.MSGID.bit.STDMSGID   = 0x021;
    ECanbMboxes.MBOX28.MSGID.bit.STDMSGID   = 0x022;
    ECanbMboxes.MBOX29.MSGID.bit.STDMSGID   = 0x022;
    ECanbMboxes.MBOX30.MSGID.bit.STDMSGID   = 0x023;
    ECanbMboxes.MBOX31.MSGID.bit.STDMSGID   = 0x300;


// Configure bit timing parameters for eCANA
    ECanbShadow.CANMC.all = ECanbRegs.CANMC.all;
    ECanbShadow.CANMC.bit.CCR = 1 ;                     // Set CCR = 1
    ECanbRegs.CANMC.all = ECanbShadow.CANMC.all;

    ECanbShadow.CANES.all = ECanbRegs.CANES.all;
    do
    {
        ECanbShadow.CANES.all = ECanbRegs.CANES.all;
    }
    while(ECanbShadow.CANES.bit.CCE != 1 );             // Wait for CCE bit to be set..
    ECanbShadow.CANBTC.all = 0;

    // Write to the mailbox RAM field
    ECanbShadow.CANGAM.all = ECanbRegs.CANGAM.all;
    ECanbShadow.CANGAM.bit.AMI = 0;                 //
    ECanbRegs.CANGAM.all   = ECanbShadow.CANGAM.all;
/*
    //EMS占쎌뒠 RX MBOX00 Setting 0x000~0x00F
    ECanbMboxes.MBOX0.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanbLAMRegs.LAM0.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanbLAMRegs.LAM0.bit.LAM_H = _LAM(MASK_2BYTE);     //1 : Don't Care

    //EMS占쎌뒠 RX MBOX00 Setting 0x000~0x00F
    ECanbMboxes.MBOX1.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanbLAMRegs.LAM1.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanbLAMRegs.LAM1.bit.LAM_H = _LAM(MASK_2BYTE);     //1 : Don't Care

    //EMS占쎌뒠 RX MBOX00 Setting 0x000~0x00F
    ECanbMboxes.MBOX2.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanbLAMRegs.LAM2.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanbLAMRegs.LAM2.bit.LAM_H = _LAM(MASK_2BYTE);     //1 : Don't Care

    //EMS占쎌뒠 RX MBOX00 Setting 0x000~0x00F
    ECanbMboxes.MBOX3.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanbLAMRegs.LAM3.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanbLAMRegs.LAM3.bit.LAM_H = _LAM(MASK_2BYTE);     //1 : Don't Care

    //220207 占쎈땾占쎌젟 �빊遺쏙옙
    //EMS占쎌뒠 RX MBOX00 Setting 0x000~0x00F
    ECanbMboxes.MBOX4.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanbLAMRegs.LAM4.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanbLAMRegs.LAM4.bit.LAM_H = _LAM(MASK_2BYTE);     //1 : Don't Care
    //230701
    ECanbMboxes.MBOX29.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
    ECanbLAMRegs.LAM29.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
    ECanbLAMRegs.LAM29.bit.LAM_H = _LAM(MASK_2BYTE);     //1 : Don't Care
//   ECanaMboxes.MBOX5.MSGID.bit.AME = 1;                //Acceptance Mask 占쎄텢占쎌뒠. 域밸챶�봺�⑨옙 占쎄돌占쎄퐣 LAM0 占쎈퓠占쎄퐣 筌뤴뫀諭� bit Don't care
//    ECanaLAMRegs.LAM5.bit.LAMI = 1;                     //Standard Identifier 揶쏉옙占쎈뮟
//    ECanaLAMRegs.LAM5.bit.LAM_H = _LAM(MASK_1BYTE);     //1 : Don't Care

 */
    ECanbMboxes.MBOX0.MSGID.bit.AME = 0;
    ECanbMboxes.MBOX1.MSGID.bit.AME = 0;



    #if (CANB_500KBPS)
    // CPU_FRQ_150MHz is defined in DSP2833x_Examples.h
    // The following block for all 150 MHz SYSCLKOUT (75 MHz CAN clock) - default. Bit rate = 1 Mbps
    //   See Note at End of File
    ECanbShadow.CANBTC.bit.BRPREG = 9;
    ECanbShadow.CANBTC.bit.TSEG2REG = 2;
    ECanbShadow.CANBTC.bit.TSEG1REG = 10;
    #endif

    #if (CANB_250KBPS)
    // CPU_FRQ_100MHz is defined in DSP2833x_Examples.h
    //The following block is only for 100 MHz SYSCLKOUT (50 MHz CAN clock). Bit rate = 1 Mbps
    // See Note at End of File
    ECanbShadow.CANBTC.bit.BRPREG = 19;
    ECanbShadow.CANBTC.bit.TSEG2REG = 2;
    ECanbShadow.CANBTC.bit.TSEG1REG = 10;
    #endif

    ECanbShadow.CANBTC.bit.SAM = 1;

    ECanbRegs.CANBTC.all = ECanbShadow.CANBTC.all;
    ECanbShadow.CANMC.all = ECanbRegs.CANMC.all;
    ECanbShadow.CANMC.bit.CCR = 0 ;                     // Set CCR = 0
    ECanbRegs.CANMC.all = ECanbShadow.CANMC.all;
    ECanbShadow.CANES.all = ECanbRegs.CANES.all;
    do
    {
        ECanbShadow.CANES.all = ECanbRegs.CANES.all;
    } while(ECanbShadow.CANES.bit.CCE != 0 );           // Wait for CCE bit to be  cleared..
    /* Disable all Mailboxes  */
    ECanbRegs.CANME.all = 0;        // Required before writing the MSGIDs
    EDIS;

    EALLOW;

    ECanbShadow.CANMIL.all = ECanbRegs.CANMIL.all;                  // 1 이면 해당 MailBox 인트럽트 Generateon 1 선언함 ; 0 이면 해당 MailBox 인트럽트 Generateon 0 선언함
    ECanbShadow.CANMIL.all = 0x00000000;                            //ByCHOO 0이면 interrupt 0에 연결. 나중에 Main에서  PieVectTable.ECAN0INTA    = &ISR_CANRXINTA; 이런 식으로 연계
    ECanbRegs.CANMIL.all  = ECanbShadow.CANMIL.all;

    ECanbShadow.CANMD.all = ECanbRegs.CANMD.all;
    ECanbShadow.CANMD.bit.MD0=1;                    // Tx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD1=1;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD2=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD3=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD4=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD5=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD6=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD7=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD8=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD9=0;                    // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD10=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD11=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD12=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD13=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD14=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD15=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD16=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD17=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD18=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD19=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD10=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD20=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD21=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD22=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD23=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD24=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD25=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD26=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD27=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD28=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD29=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD30=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbShadow.CANMD.bit.MD31=0;                   // rx�뜝�럩紐드슖�댙�삕 �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbRegs.CANMD.all = ECanbShadow.CANMD.all;

   // Enable Mailbox under test
    ECanbShadow.CANME.all = ECanbRegs.CANME.all;
    ECanbShadow.CANME.bit.ME0  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME1  = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME2  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME3  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME4  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME5  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME6  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME7  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME8  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME9  = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME10 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME11 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME12 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME13 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME14 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME15 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME16 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME17 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME18 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME19 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME20 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME21 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME22 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME23 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME24 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME25 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME26 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME27 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME28 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME29 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME30 = 0;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbShadow.CANME.bit.ME31 = 1;                // �뜝�럥�돵�뜝�럥堉� MailBox占쎈ご�뜝占� CAN Enable �뜝�럥六삣뜝�럡��
    ECanbRegs.CANME.all = ECanbShadow.CANME.all;

    ECanbShadow.CANMIM.all = ECanbRegs.CANMIM.all;
    ECanbShadow.CANMIM.bit.MIM0 = 1;                // MailBox 0踰� :ENABLE
    ECanbShadow.CANMIM.bit.MIM1 = 1;                // MailBox1
    ECanbShadow.CANMIM.bit.MIM2 = 0;                // MailBox2
    ECanbShadow.CANMIM.bit.MIM3 = 0;                // MailBox3
    ECanbShadow.CANMIM.bit.MIM4 = 0;                // MailBox4
    ECanbShadow.CANMIM.bit.MIM5 = 0;                // MailBox5
    ECanbShadow.CANMIM.bit.MIM6 = 0;                // MailBox6
    ECanbShadow.CANMIM.bit.MIM7 = 0;                // MailBox7
    ECanbShadow.CANMIM.bit.MIM8 = 0;                // MailBox8
    ECanbShadow.CANMIM.bit.MIM9 = 0;                // MailBox9
    ECanbShadow.CANMIM.bit.MIM10 = 0;               // MailBox10
    ECanbShadow.CANMIM.bit.MIM11 = 0;               // MailBox11
    ECanbShadow.CANMIM.bit.MIM12 = 0;               // MailBox12
    ECanbShadow.CANMIM.bit.MIM13 = 0;               // MailBox13
    ECanbShadow.CANMIM.bit.MIM14 = 0;               // MailBox14
    ECanbShadow.CANMIM.bit.MIM15 = 0;               // MailBox15
    ECanbShadow.CANMIM.bit.MIM16 = 0;               // MailBox16
    ECanbShadow.CANMIM.bit.MIM17 = 0;               // MailBox17
    ECanbShadow.CANMIM.bit.MIM18 = 0;               // MailBox18
    ECanbShadow.CANMIM.bit.MIM19 = 0;               // MailBox19
    ECanbShadow.CANMIM.bit.MIM20 = 0;               // MailBox20
    ECanbShadow.CANMIM.bit.MIM21 = 0;               // MailBox21
    ECanbShadow.CANMIM.bit.MIM22 = 0;               // MailBox22
    ECanbShadow.CANMIM.bit.MIM23 = 0;               // MailBox23
    ECanbShadow.CANMIM.bit.MIM24 = 0;               // MailBox24
    ECanbShadow.CANMIM.bit.MIM25 = 0;               // MailBox25
    ECanbShadow.CANMIM.bit.MIM26 = 0;               // MailBox26
    ECanbShadow.CANMIM.bit.MIM27 = 0;               // MailBox27
    ECanbShadow.CANMIM.bit.MIM28 = 0;               // MailBox28
    ECanbShadow.CANMIM.bit.MIM29 = 0;               // MailBox29
    ECanbShadow.CANMIM.bit.MIM30 = 0;               // MailBox30
//  ECanaShadow.CANMIM.bit.MIM31 = 1;               // MailBox31


    ECanbRegs.CANMIM.all   = ECanbShadow.CANMIM.all;
    ECanbRegs.CANMIM.all   = ECanbShadow.CANMIM.all;

    ECanbShadow.CANMIL.all = ECanbRegs.CANMIL.all;          //
    ECanbShadow.CANMIL.all = 0x00000000;
    ECanbRegs.CANMIL.all  = ECanbShadow.CANMIL.all;

    ECanbShadow.CANGIM.all = ECanbRegs.CANGIM.all;
    ECanbShadow.CANGIM.bit.I0EN = 1;                // CAN 0 �뜝�럩逾ε뜝�럡�댉�뜝�럩�벀�뜝�럥諭� �뜝�럩�꽎�뜝�럡�뎽�뜝�럩�꼨  �뜝�럥六삣뜝�럡��
    ECanbRegs.CANGIM.all   = ECanbShadow.CANGIM.all;

    // Write to DLC field in Master Control reg
    ECanbMboxes.MBOX0.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX1.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX2.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX3.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX4.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX5.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX6.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX7.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX8.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX9.MSGCTRL.bit.DLC = 8;              // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX10.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX11.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX12.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX13.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX14.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX15.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX16.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX17.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX18.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX19.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX20.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX21.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX22.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX23.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX24.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX25.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX26.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX27.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX28.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX29.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX30.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�
    ECanbMboxes.MBOX31.MSGCTRL.bit.DLC = 8;             // Data  �뜝�럡�뀬�뜝�럩逾좂춯�빖�쐞�뜝�룞�삕 8Byte �뜝�럡�맖�뜝�럥�꽘�뜝�럥留�

    ECanbMboxes.MBOX0.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX1.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX2.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX3.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX4.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX5.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX6.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX7.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX8.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX9.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX10.MSGID.bit.IDE = 0;

    ECanbMboxes.MBOX11.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX12.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX13.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX14.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX15.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX16.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX17.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX18.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX19.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX20.MSGID.bit.IDE = 0;

    ECanbMboxes.MBOX21.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX22.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX23.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX24.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX25.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX26.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX27.MSGID.bit.IDE = 0;
    ECanaMboxes.MBOX28.MSGID.bit.IDE = 0;
    ECanaMboxes.MBOX29.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX30.MSGID.bit.IDE = 0;
    ECanbMboxes.MBOX31.MSGID.bit.IDE = 0;

    //Message Box 값을 모두 초기화
    ECanbMboxes.MBOX0.MDL.all = 0x00000000;
    ECanbMboxes.MBOX0.MDH.all = 0x00000000;
    ECanbMboxes.MBOX1.MDL.all = 0x00000000;
    ECanbMboxes.MBOX1.MDH.all = 0x00000000;
    ECanbMboxes.MBOX2.MDL.all = 0x00000000;
    ECanbMboxes.MBOX2.MDH.all = 0x00000000;
    ECanbMboxes.MBOX3.MDL.all = 0x00000000;
    ECanbMboxes.MBOX3.MDH.all = 0x00000000;
    ECanbMboxes.MBOX4.MDL.all = 0x00000000;
    ECanbMboxes.MBOX4.MDH.all = 0x00000000;
    ECanbMboxes.MBOX5.MDL.all = 0x00000000;
    ECanbMboxes.MBOX5.MDH.all = 0x00000000;
    ECanbMboxes.MBOX6.MDL.all = 0x00000000;
    ECanbMboxes.MBOX6.MDH.all = 0x00000000;
    ECanbMboxes.MBOX7.MDL.all = 0x00000000;
    ECanbMboxes.MBOX7.MDH.all = 0x00000000;
    ECanbMboxes.MBOX8.MDL.all = 0x00000000;
    ECanbMboxes.MBOX8.MDH.all = 0x00000000;
    ECanbMboxes.MBOX9.MDL.all = 0x00000000;
    ECanbMboxes.MBOX9.MDH.all = 0x00000000;
    ECanbMboxes.MBOX10.MDL.all = 0x00000000;
    ECanbMboxes.MBOX10.MDH.all = 0x00000000;
    ECanbMboxes.MBOX11.MDL.all = 0x00000000;
    ECanbMboxes.MBOX11.MDH.all = 0x00000000;
    ECanbMboxes.MBOX12.MDL.all = 0x00000000;
    ECanbMboxes.MBOX12.MDH.all = 0x00000000;
    ECanbMboxes.MBOX13.MDL.all = 0x00000000;
    ECanbMboxes.MBOX13.MDH.all = 0x00000000;
    ECanbMboxes.MBOX14.MDL.all = 0x00000000;
    ECanbMboxes.MBOX14.MDH.all = 0x00000000;
    ECanbMboxes.MBOX15.MDL.all = 0x00000000;
    ECanbMboxes.MBOX15.MDH.all = 0x00000000;
    ECanbMboxes.MBOX16.MDL.all = 0x00000000;
    ECanbMboxes.MBOX16.MDH.all = 0x00000000;
    ECanbMboxes.MBOX17.MDL.all = 0x00000000;
    ECanbMboxes.MBOX17.MDH.all = 0x00000000;
    ECanbMboxes.MBOX18.MDL.all = 0x00000000;
    ECanbMboxes.MBOX18.MDH.all = 0x00000000;
    ECanbMboxes.MBOX19.MDL.all = 0x00000000;
    ECanbMboxes.MBOX19.MDH.all = 0x00000000;
    ECanbMboxes.MBOX20.MDL.all = 0x00000000;
    ECanbMboxes.MBOX20.MDH.all = 0x00000000;
    ECanbMboxes.MBOX21.MDL.all = 0x00000000;
    ECanbMboxes.MBOX21.MDH.all = 0x00000000;
    ECanbMboxes.MBOX22.MDL.all = 0x00000000;
    ECanbMboxes.MBOX22.MDH.all = 0x00000000;
    ECanbMboxes.MBOX23.MDL.all = 0x00000000;
    ECanbMboxes.MBOX23.MDH.all = 0x00000000;
    ECanbMboxes.MBOX24.MDL.all = 0x00000000;
    ECanbMboxes.MBOX24.MDH.all = 0x00000000;
    ECanbMboxes.MBOX25.MDL.all = 0x00000000;
    ECanbMboxes.MBOX25.MDH.all = 0x00000000;
    ECanbMboxes.MBOX26.MDL.all = 0x00000000;
    ECanbMboxes.MBOX26.MDH.all = 0x00000000;
    ECanbMboxes.MBOX27.MDL.all = 0x00000000;
    ECanbMboxes.MBOX27.MDH.all = 0x00000000;
    ECanbMboxes.MBOX28.MDL.all = 0x00000000;
    ECanbMboxes.MBOX28.MDH.all = 0x00000000;
    ECanbMboxes.MBOX29.MDL.all = 0x00000000;
    ECanbMboxes.MBOX29.MDH.all = 0x00000000;
    ECanbMboxes.MBOX30.MDL.all = 0x00000000;
    ECanbMboxes.MBOX30.MDH.all = 0x00000000;
    ECanbMboxes.MBOX31.MDL.all = 0x00000000;
    ECanbMboxes.MBOX31.MDH.all = 0x00000000;

    ECanbRegs.CANMC.bit.DBO = 0;
    EDIS;
}
//---------------------------------------------------------------------------
// InitECanGpio:
//---------------------------------------------------------------------------
void InitECanGpio(void)
{
   	InitECanaGpio();
   	InitECanbGpio();
}

void InitECanaGpio(void)
{
   	EALLOW;

	GpioCtrlRegs.GPAPUD.bit.GPIO30   = Default;	    // Enable pull-up for GPIO30 (CANRXA)
	GpioCtrlRegs.GPAPUD.bit.GPIO31   = Default;	    // Enable pull-up for GPIO31 (CANTXA)

    GpioCtrlRegs.GPAQSEL2.bit.GPIO30 = 3;       	// Asynch qual for GPIO30 (CANRXA)

	GpioCtrlRegs.GPAMUX2.bit.GPIO30  = FUNCTION;	// Configure GPIO30 for CANRXA operation
	GpioCtrlRegs.GPAMUX2.bit.GPIO31  = FUNCTION;	// Configure GPIO31 for CANTXA operation

	EDIS;
}

void InitECanbGpio(void)
{
   	EALLOW;

    GpioCtrlRegs.GPAPUD.bit.GPIO8   = Default;   	// Enable pull-up for GPIO20 (CANTXB)
  	GpioCtrlRegs.GPAPUD.bit.GPIO10  = Default;   	// Enable pull-up for GPIO21 (CANRXB)

    GpioCtrlRegs.GPAQSEL1.bit.GPIO8 = 3;   	        // Asynch qual for GPIO21 (CANRXB)

  	GpioCtrlRegs.GPAMUX1.bit.GPIO8  = 2;
  	GpioCtrlRegs.GPAMUX1.bit.GPIO10 = 2;   	        // Configure GPIO20 for CANTXB operation

    EDIS;
}

