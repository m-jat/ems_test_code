/*******************************************************************************
 * Copyright (C) 2020, Huada Semiconductor Co., Ltd. All rights reserved.
 *
 * This software component is licensed by HDSC under BSD 3-Clause license
 * (the "License"); You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                    opensource.org/licenses/BSD-3-Clause
 */
/******************************************************************************/
/** \file main.c
 **
 ** \brief USB custom hid example.
 **
 **   - 2021-04-16  CDT   First version for USB custom hid device demo.
 **
 ******************************************************************************/

/*******************************************************************************
 * Include files
 ******************************************************************************/
 #include "RD_BT_BSP.h"
#include <stdio.h>
#include "RD_V2_DeviceBSP.h"
#include "PrinterParType.h"
#include "macros.h"
#ifdef PSF20_EMS_TEST_CODE_V1_0
#include "yc_lpm.h"
#endif

#ifdef VALIDATION_TEST_CODE_CR1
volatile uint8_t g_K2_Event = 0; 

typedef enum {
    K2_IDLE, 								// Waiting for initial press
		K2_DEBOUNCE_PRESS, 			// filtering noise on press
		K2_WAIT_RELEASE, 				// Button confirmed down(pressed) ; Timing for tap vs hold
    K2_DEBOUNCE_RELEASE, 		// filtering noise on release
		K2_WAIT_SECOND_TAP,			// Monitoring 300ms window for double-tap detection
		K2_HOLD									// K2 button held > 500ms continous paper feed action
} K2_STATE_T;
#endif 

extern const unsigned int PrintMotoHalfStep[8];
unsigned short g_ADCValue[3];
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Provide chip ID storage in guided mode outside the BT source unit.
 * 2. Keep the existing chip ID owner for legacy builds.
 * 3. Preserve read_chipid() and its actual hardware ID contents.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
uint8_t chip_id[6] = {0};
#else
extern 	uint8_t chip_id[6];
#endif
void vcard_control(uint8_t state)
{
    if (state == 1)
    {
        SYSCTRL_HWCTRL(0) |= 0x1f;
    }
    else if (state == 2)
    {
        SYSCTRL_HWCTRL(0) &= 0xef;
        SYSCTRL_HWCTRL(0) |= 0x8;
    }
    else
    {
        SYSCTRL_HWCTRL(0) &= 0xf7;
    }
}	


Boolean GetUSBCharge(void)
{

}


void GPIO_Configuration(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;
		//vcard_control(1);
	read_chipid(chip_id);
	SET_L_O_LEDR;
	SET_L_O_LED_CH1;
	SET_L_O_LED_CH2;
	SET_L_O_LED_CH3;
	SET_L_O_LED_BT;
	SET_L_O_LEDG;	
	WDT_ReloadCounter();
	//MOTO
	GPIO_InitStruct.GPIO_Pin = O_MOTO1_PIN|O_MOTO2_PIN|O_MOTO3_PIN|O_MOTO4_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_MOTO1_PORT, &GPIO_InitStruct);	
	//LAT
	GPIO_InitStruct.GPIO_Pin = O_LAT_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_LAT_PORT, &GPIO_InitStruct);		
	//STB
	GPIO_InitStruct.GPIO_Pin = O_STB1_PIN|O_STB2_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_STB1_PORT, &GPIO_InitStruct);				

	//µçÔ´ Ö¸Ê¾µÆ
	GPIO_InitStruct.GPIO_Pin = O_LEDR_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_LEDR_PORT, &GPIO_InitStruct);		
	// ---- ³äµçÖ¸Ê¾µÆ
	GPIO_InitStruct.GPIO_Pin = O_LED_CH1_PIN|O_LED_CH2_PIN|O_LED_CH3_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_LED_CH1_PORT, &GPIO_InitStruct);		
	//À¶ÑÀÁ¬½ÓÖ¸Ê¾
	GPIO_InitStruct.GPIO_Pin = O_LED_BT_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_LED_BT_PORT, &GPIO_InitStruct);			
	// ---- ×´Ì¬Ö¸Ê¾µÆ
	GPIO_InitStruct.GPIO_Pin = O_LEDG_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_LEDG_PORT, &GPIO_InitStruct);				
	// USB -----¼ì²â--
	GPIO_InitStruct.GPIO_Pin = I_USB_DET_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(I_USB_DET_PORT, &GPIO_InitStruct);
	//Ö½ÕÅ¼ì²â
	GPIO_InitStruct.GPIO_Pin = I_LPS_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(I_LPS_PORT, &GPIO_InitStruct);	
	// ½º¹õ--¼ì²â---------
	GPIO_InitStruct.GPIO_Pin = I_HS_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(I_HS_PORT, &GPIO_InitStruct);	
	//°´¼ü
	GPIO_InitStruct.GPIO_Pin = I_LF_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(I_LF_PORT, &GPIO_InitStruct);		

	GPIO_InitStruct.GPIO_Pin = I_POW_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(I_POW_PORT, &GPIO_InitStruct);		



	//·äÃùÆ÷
	GPIO_InitStruct.GPIO_Pin = O_BEEP_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_BEEP_PORT, &GPIO_InitStruct);

	//Ä£ÄâÊäÈë //ÎÂ¶È¼ì²â
	GPIO_Config(A_TM_PORT, A_TM_PIN, ANALOG);  //ADCÐèÒªÊ¹ÓÃÌØ¶¨IOÊ¹ÓÃ
	GPIO_InitStruct.GPIO_Pin = A_TM_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(A_TM_PORT, &GPIO_InitStruct);	

	//SWITCH
	GPIO_InitStruct.GPIO_Pin = O_SWITCH_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_SWITCH_PORT, &GPIO_InitStruct);	
	//POWER EN
	GPIO_InitStruct.GPIO_Pin = O_POWER_EN_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_POWER_EN_PORT, &GPIO_InitStruct);	
	SET_L_O_POWER_EN;
	//FLASH CS
	GPIO_InitStruct.GPIO_Pin = O_MX25_CS_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(O_MX25_CS_PORT, &GPIO_InitStruct);		

	//³äµç
	GPIO_InitStruct.GPIO_Pin = I_CHARGE_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(I_CHARGE_PORT, &GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Pin = I_NSTDBY_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(I_NSTDBY_PORT, &GPIO_InitStruct);

	SET_L_O_LEDR;
	SET_L_O_LED_CH1;
	SET_L_O_LED_CH2;
	SET_L_O_LED_CH3;
	SET_L_O_LED_BT;
	SET_L_O_LEDG;	
	SET_L_O_BEEP;

}
void WDT_Configuration(void)
{
    WDT_SetReload(29);////(2^(26-1))/96*1000000 = 0.699(s)
    WDT_ModeConfig(WDT_CPUReset);
    WDT_Enable();
}
void WDG_ResetCounter(void)
{
	WDT_ReloadCounter();
}


unsigned short g_pow_key_Cont = 0;
/*
Function Name: unsigned short ReadLFKeyPlus(void)
Input Parameter: void
Return Type: unsigned short
Description:
-This function reads and debounces an LF key (Low-Frequency / Low-Function key) 
 and detects a new key press (edge detection).
-It finally returns 1 only when a fresh key press is detected, otherwise 0
*/
unsigned short ReadLFKeyPlus(void)
{
	unsigned short i,temp,key_Trg;
star_key:

	key_Trg = GET_I_KEY_LF;
	for(i=0;i<800;i++) //Allows key signal to settle
	{
		WDG_ResetCounter(); //Watchdog reset prevents system reset
	}
	if(GET_I_KEY_LF != key_Trg)
	{
		goto star_key;
	}
	for(i=0;i<1000;i++) //Ensures key is stable
	{
		WDG_ResetCounter(); //Watchdog reset prevents system reset
	}
	if(GET_I_KEY_LF != key_Trg) //key state is debounced and valid
	{

		goto star_key;
	}

	temp = key_Trg^0xFFFF;// 1    Invert Key Bits
	key_Trg = temp & (temp ^ g_pow_key_Cont);// 2   Detect New Key Press (g_pow_key_Cont ->previous key state)
	g_pow_key_Cont = temp;// 3  Save Current State


	if(key_Trg & I_LF_PIN) //Checks if LF key was newly pressed
	{
		return 1;
	}
	return 0;
}

void SPIPrinter_init(void)
{
    SPI_InitTypeDef SPI_InitStruct;
    SPI_InitStruct.BaudRatePrescaler = SPI_BaudRatePrescaler_4;
    SPI_InitStruct.CPHA = SPI_CPHA_First_Edge;
    SPI_InitStruct.CPOL = SPI_CPOL_Low;
    SPI_InitStruct.Mode =  SPI_Mode_Master;
    SPI_InitStruct.RW_Delay = 5;
    GPIO_Config(O_CLK_PORT, O_CLK_PIN, SPID0_SCK);
    GPIO_Config(O_DI_PORT, O_DI_PIN, SPID0_MOSI);
    SPI_Init(SPI0, &SPI_InitStruct);
}


void SPI_Configuration(void)
{
    SPI_InitTypeDef SPI_InitStruct;

    GPIO_Config(O_MX25_SO_PORT, O_MX25_SO_PIN, SPID1_MISO);
    GPIO_Config(I_MX25_SI_PORT, I_MX25_SI_PIN, SPID1_MOSI);
    GPIO_Config(O_MX25_CS_PORT, O_MX25_CS_PIN, SPID1_NCS);
    GPIO_Config(O_MX25_SCK_PORT, O_MX25_SCK_PIN, SPID1_SCK);

    SPI_InitStruct.Mode = SPI_Mode_Master;
    SPI_InitStruct.BaudRatePrescaler = SPI_BaudRatePrescaler_2;
    SPI_InitStruct.CPHA = SPI_CPHA_First_Edge;
    SPI_InitStruct.CPOL = SPI_CPOL_Low;
    SPI_InitStruct.RW_Delay = 33;

    SPI_Init(SPI1, &SPI_InitStruct);
}

/**
  * @brief  Serial port 0 initialization function.
  * @param  None
  * @retval None
  */
void UART1_Configuration(unsigned int mBaud)
{
	
}

/**
  * @brief  UART1 interrupt service function.
  * @param  None
  * @retval None
  */

/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Exclude the external serial interrupt root in guided EMS.
 * 2. Preserve the UART1 handler exactly for legacy configurations.
 * 3. Keep shared UART0 initialization separately controlled below.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
extern void RS23_IRQ_DataRecive(void);
void UART1_IRQHandler(void)
{
    if (UART_GetITIdentity(UART1) == UART_IT_RX)
    {
       // UART_ClearIT(UART1);
     //  // MyPrintf("UART1 RX data:\n");
       // while(UART_IsRXFIFONotEmpty(UART1))
        {
					//dat = UART_ReceiveData(UART1);
					//RS23_IRQ_DataRecive();
           // // MyPrintf("%c",dat);
        }

    }
//    else if (UART_GetITIdentity(UART1) == UART_IT_TX)
//    {
//        UART_ClearIT(UART1);
//        // MyPrintf("UART1 TX INTERRUPT test successful!\n");
//    }
}




#endif

/**
  * @brief  Serial port 0 initialization function.
  * @param  None
  * @retval None
  */
void Debug_Configuration(void)
{
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Keep the PDL debug setup entry point available.
 * 2. Do not initialize UART0 debug output in guided EMS.
 * 3. Preserve the original UART setup for legacy configurations.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
    /* Debug UART setup is not used in guided mode. */
#else
	UART_InitTypeDef UART_InitStruct;

	/* Configure serial ports 0 RX and TX for IO. */
	GPIO_Config(O_TXD0_PORT, O_TXD0_PIN, UART0_TXD);
	GPIO_Config(I_RXD0_PORT, I_RXD0_PIN, UART0_RXD);

	/* USARTx configured as follow:
  - BaudRate = 115200 baud
  - Word Length = 8 Bits
  - Stop Bit = 1 Stop Bit
  - Parity = No Parity
  - Hardware flow control disabled (RTS and CTS signals)
  - Receive and transmit enabled
  */

	UART_InitStruct.BaudRate = 256000;

	UART_InitStruct.DataBits = Databits_8b;
	UART_InitStruct.StopBits = StopBits_1;
	UART_InitStruct.Parity = Parity_None;
	UART_InitStruct.FlowCtrl = FlowCtrl_None;
	UART_InitStruct.Mode = Mode_duplex;

	UART_Init(UART0, &UART_InitStruct); //UART Initialize
#endif
}


#if 1

#pragma import(__use_no_semihosting)
//±ê×¼¿âÐèÒªµÄÖ§³Öº¯Êý
struct __FILE
{
	int handle;
};
FILE __stdout;
//¶¨Òå_sys_exit()ÒÔ±ÜÃâÊ¹ÓÃ°ëÖ÷»úÄ£Ê½
int _ttywrch(int ch)
{
	ch = ch;
	return ch;
}
void _sys_exit(int x)
{
	x = x;
}
//ÖØ¶¨Òåfputcº¯Êý
int fputc(int ch, FILE *f)
{
	unsigned char dat;
	dat = ch;
	 UART_SendBuf(UART0, &dat, 1);
	return ch;
}
#endif
/**
  * @brief  TIM configuration function.
  * @param  None
  * @retval None
  */
void TIMER_Configuration(void)
{
    TIM_InitTypeDef TIM_InitStruct;

    TIM_InitStruct.period = 96000;

    TIM_InitStruct.TIMx = TIM0;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM1;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM2;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM3;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM4;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM5;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM6;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM7;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM8;
    TIM_Init(&TIM_InitStruct);

    /* Configure timer for counting mode */
    TIM_ModeConfig(TIM0, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM1, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM2, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM3, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM4, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM5, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM6, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM7, TIM_Mode_TIMER);
    TIM_ModeConfig(TIM8, TIM_Mode_TIMER);

    /* The last step must be enabled */
    TIM_Cmd(TIM0, DISABLE);
    TIM_Cmd(TIM1, DISABLE);
    TIM_Cmd(TIM2, DISABLE);
    TIM_Cmd(TIM3, DISABLE);
    TIM_Cmd(TIM4, DISABLE);
    TIM_Cmd(TIM5, DISABLE);
    TIM_Cmd(TIM6, DISABLE);
    TIM_Cmd(TIM7, DISABLE);
    TIM_Cmd(TIM8, DISABLE);
		
		TIM_SetPeriod(TIM0,96000);
		
		
    NVIC_EnableIRQ(TIM0_IRQn);
    NVIC_SetPriority(TIM0_IRQn, 0);

    NVIC_EnableIRQ(TIM1_IRQn);
    NVIC_SetPriority(TIM1_IRQn, 0);

    NVIC_EnableIRQ(TIM2_IRQn);
    NVIC_SetPriority(TIM2_IRQn, 0);

    NVIC_EnableIRQ(TIM3_IRQn);
    NVIC_SetPriority(TIM3_IRQn, 0);

    NVIC_EnableIRQ(TIM4_IRQn);
    NVIC_SetPriority(TIM4_IRQn, 0);

    NVIC_EnableIRQ(TIM5_IRQn);
    NVIC_SetPriority(TIM5_IRQn, 0);

    NVIC_EnableIRQ(TIM6_IRQn);
    NVIC_SetPriority(TIM6_IRQn, 0);

    NVIC_EnableIRQ(TIM7_IRQn);
    NVIC_SetPriority(TIM7_IRQn, 0);

    NVIC_EnableIRQ(TIM8_IRQn);
    NVIC_SetPriority(TIM8_IRQn, 0);		


		 TIM_Cmd(TIM0, ENABLE);
}


/**
  * @brief  TIM configuration function.
  * @param  None
  * @retval None
-Timer clock: 96 MHz   Period: 96000
-Interrupt interval = 96000 / 96,000,000 = 0.001 s = 1 ms
  */
void System_TIMER_Configuration(void)
{
    TIM_InitTypeDef TIM_InitStruct;

    TIM_InitStruct.period = 96000;

    TIM_InitStruct.TIMx = TIM0;
    TIM_Init(&TIM_InitStruct);

    /* Configure timer for counting mode */
    TIM_ModeConfig(TIM0, TIM_Mode_TIMER);
	
			
    NVIC_EnableIRQ(TIM0_IRQn);
    NVIC_SetPriority(TIM0_IRQn, 3);
	
    /* The last step must be enabled */
 		 TIM_Cmd(TIM0, ENABLE);
}


void Printer_TIMER_Configuration(void)
{
    TIM_InitTypeDef TIM_InitStruct;

    TIM_InitStruct.period = 96000;

    TIM_InitStruct.TIMx = TIM1;
    TIM_Init(&TIM_InitStruct);

    TIM_InitStruct.TIMx = TIM2;
    TIM_Init(&TIM_InitStruct);	
	
    /* Configure timer for counting mode */
		TIM_ModeConfig(TIM1, TIM_Mode_TIMER);
		TIM_ModeConfig(TIM2, TIM_Mode_TIMER);
		
			
    NVIC_EnableIRQ(TIM1_IRQn);
    NVIC_SetPriority(TIM1_IRQn, 1);

    NVIC_EnableIRQ(TIM2_IRQn);
    NVIC_SetPriority(TIM2_IRQn, 2);
	
    /* The last step must be enabled */
 		 TIM_Cmd(TIM1, DISABLE);
		 TIM_Cmd(TIM2, DISABLE);
}
void TIMER3_Configuration(void)
{
    TIM_InitTypeDef TIM_InitStruct;

    TIM_InitStruct.period = 96000;


	
    TIM_InitStruct.TIMx = TIM3;
    TIM_Init(&TIM_InitStruct);	
	
	
    /* Configure timer for counting mode */

		TIM_ModeConfig(TIM3, TIM_Mode_TIMER);
		
			

		NVIC_EnableIRQ(TIM3_IRQn);
		NVIC_SetPriority(TIM3_IRQn, 1);
		
	
    /* The last step must be enabled */

		 TIM_Cmd(TIM3, DISABLE);
		 
		 
		 
		 
}



//°´ÕÕusÎª»ù×¼½øÐÐÉèÖÃ
void EnableTimer(TIM_NumTypeDef TIMx,unsigned int mperiod)
{
	TIM_Cmd(TIMx, DISABLE);
	TIM_SetPeriod(TIMx,mperiod*96);
	TIM_Cmd(TIMx, ENABLE);
}

void DisableTimer(TIM_NumTypeDef TIMx)
{
	TIM_Cmd(TIMx, DISABLE);
}



/**
  * @brief  TIM0~TIM8 Interrupt service function.
  * @param  None
  * @retval None
  */
unsigned short g_ADContinueFlag;
extern void Pro_SysTick_IrqHandler(void);
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Guard USB and BT state used only by the legacy Timer 0 path.
 * 2. Keep shared printer and sensor state available in both modes.
 * 3. Preserve legacy transport declarations unchanged.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
extern void BT_Progress();
unsigned short g_BTCount;

unsigned short g_UsbStick;
extern void usb_last_packet(void);
extern int usb_get_buffer(uint8_t *buf);

extern unsigned short USB_IRQ_DataRecive(unsigned char *mbuff,unsigned short mlen);
uint8_t buf[65] = {0};
extern int buflen();
unsigned short g_big_buffer_have_space = 0;
#endif
unsigned int g_totaldatanum;
unsigned short g_ADValueCol[4];
unsigned short g_ADValueCount;
extern unsigned int 	Receive_count;
extern unsigned short g_Bt_Connect;

/*
Function name: void TIMER0_IRQHandler(void)
Input parameter: void
Return type: void
Description:  called by the MCU hardware whenever Timer0 generates an interrupt.
-Timer0 configured to interrupt every 1ms
-The CPU is executing normal code
-Every 1 ms, Timer0 overflows / matches
-CPU pauses current task
-TIMER0_IRQHandler() is executed
-CPU then returns to where it was interrupted

*/
void TIMER0_IRQHandler(void)
{
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Keep the common system tick active in guided mode.
 * 2. Exclude USB polling and BT flow control from the guided ISR.
 * 3. Preserve the full original transport ISR in legacy builds.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	Pro_SysTick_IrqHandler();
#else
	//1mS²ÉÑùÒ»´Î
	  uint8_t recvlen,i;   //Local variables (recvlen ? length of received USB data)
	Pro_SysTick_IrqHandler(); //System tick processing (every 1ms)

	//USB polling logic (every 2 ms)
	g_UsbStick++;  //g_UsbStick increments every 1 ms
	if(g_UsbStick&2) //g_UsbStick & 2 becomes true when bit-1 is set (i.e. roughly every 2 ms)
	{
		g_UsbStick = 0;  //Resets the counter after triggering
		usb_last_packet(); //Handles -->USB packet completion,Endpoint status updates,Protocol housekeeping
    //Check if USB data is available
		recvlen = buflen();//buflen() returns:Number of bytes currently available in USB buffer
		if (recvlen > 0)
		{  //Store USB data into big buffer
			if (g_big_buffer_have_space == 0) //Ensures big buffer has free space (Prevents overflow)
			{
				/*receive data in to big buffer*/
				recvlen = usb_get_buffer(buf); //Copies USB data into buf & Returns actual received length
				g_totaldatanum += recvlen;  //Keeps a running count of received bytes
				g_big_buffer_have_space = USB_IRQ_DataRecive(buf,recvlen); //Processes received data,Updates buffer space status
			}                           //returns: 0 --->space available  OR 1 ---> Buffer full 
		}
	}
	//Bluetooth processing (every ~3 ms)
	g_BTCount++;  // g_BTCount increments every 1 ms
	if(g_BTCount > 2) //When it exceeds 2:Roughly every 3 ms then reset g_BTCount
	{
		g_BTCount = 0; //reset g_BTCount
      //Flow control check. Prevents Bluetooth sender from overrunning printer buffers.
			if(Receive_count < PRINTER_RECEIVE_L) //Checks if printer receive buffer is not full
			{
				PrintBle_FC_Send();	//Sends flow control (FC) packets for BLE printing & SPP printing
				PrintSPP_FC_Send();
			
			}
			//Bluetooth protocol processing
				BT_Progress();	 //Advances Bluetooth state machine
		//------------------------------------------
	}
	//
#endif
}
extern void PrintRun_IrqHandler(void);
void TIMER1_IRQHandler(void)
{
	PrintRun_IrqHandler();
}
extern void Pro_LineData_IrqHandler(void);
void TIMER2_IRQHandler(void)
{
	Pro_LineData_IrqHandler();
}

extern void Pro_ServiceIRQ_A_Handler(void);
void TIMER3_IRQHandler(void)
{
	Pro_ServiceIRQ_A_Handler();
}


void TIMER4_IRQHandler(void)
{

}

void TIMER5_IRQHandler(void)
{

}

void TIMER6_IRQHandler(void)
{

}

void TIMER7_IRQHandler(void)
{

}

void TIMER8_IRQHandler(void)
{

}


void HVIN_ADC_Configuration(void)
{
	ADC_InitTypeDef ADCInitStruct;
	__SETPRIMASK(); 
	g_ADContinueFlag = 0;
	ADCInitStruct.ADC_Channel = ADC_CHANNEL_0;
	ADCInitStruct.ADC_Mode = ADC_HVIN;
	ADC_Init(&ADCInitStruct);
	__RESETPRIMASK();
}

uint16_t  Get_HVIN_ADC_Value(void)
{
	uint16_t V = 0;
//	delay_ms(500);
	V = ADC_GetVoltage(ADC_CHANNEL_0);
	// MyPrintf("ADC_Result:%d mV\n", V);
	return V;
}

/**
  * @brief  ADC initialization function.
  * @param  None
  * @retval None
  */
void GPIO_ADC6_Configuration(void)
{
	ADC_InitTypeDef ADCInitStruct;
	g_ADContinueFlag = 0;
	GPIO_Config(A_TM_PORT, A_TM_PIN, ANALOG);
	ADCInitStruct.ADC_Channel = ADC_CHANNEL_6;
	ADCInitStruct.ADC_Mode = ADC_GPIO;
	ADC_Init(&ADCInitStruct);
#ifdef PSF20_EMS_TEST_CODE_V1_0
	/* NO_BT IPC setup can disable PC0, the print-head SPI clock pin. */
	enable_gpio_32();
#endif
}
			


uint16_t  Get_GPIO_ADC_Value(ADC_ChxTypeDef ADC_Channel)
{
	return ADC_GetOneVoltage(ADC_CHANNEL_0);
}


uint16_t  Get_LPS_ADC_Value(void)
{

		return g_ADCValue[0];//;


}



#if 1

/*          +50
-20		269  	1.012
-15		208 	0.967
-10		178 	0.937
-5		124 	0.855
0			100 	0.800
5			 78   0.731
10		 60   0.656 
15		47.1  0.582
20		37.5  0.514
25		30.0  0.450
30		24.2  0.391
35		19.6  0.338
40		15.9  0.290
45		13.1  0.249
50		10.8  0.213
55		8.91 	0.181
60		7.41 	0.155
65		6.2   0.132
70		5.21  0.113
75		4.4   0.097

*/

unsigned short TMDetStand[]= {97,113,132,155,181,213,249,338,391,450,514,582,656,731,800,855,937,967,1012};
unsigned short g_TMVoltage;

unsigned short GetCurrentTM(void)
{
	unsigned int data,k;

	data =  ADC_Quick_GetVoltage(ADC_CHANNEL_6,ADC_GPIO);
	
	k = 0;
	while(1)
	{
		if(data < TMDetStand[k])
		{
			break;
		}
		k++;
		if(k > 19)
		{
			k = 19;
			break;
		}
	}
	if(k)
	{
		k--;
	}
	g_TMVoltage = data;
	return k;
}

#endif



void Power_off_test(void)
{
    uint8_t ret;

    if (TRUE == Power_Keyscan())
    {
        /* Èç¹ûpower_keyÐèÒª×ö¶ÀÁ¢°´¼ü¿É½øÐÐ³¤¶Ì°´Éè¼Æ */
        delay_ms(1000);
		
        if (TRUE == Power_Keyscan())
        {
						
            // MyPrintf("poweroff\n");
            /* ²Ù×÷Power_offº¯ÊýÖ®Ç°ÏÈ½øÐÐ¹Ø±ÕLCDµÈÍâÉèµÄ²Ù×÷ */
            ret = Power_off(); //Èç¹û²åÈëÍâµç£¬Ôò²»»á¹Ø»ú£¬·µ»ØFALSE
					if(ret == FALSE)
					{
						 // MyPrintf("poweroff failed\n");
					}
        }
    }
}


void SetMotoPWM(unsigned int value,unsigned short ParTime)
{
	if(value & O_MOTO1_PIN)
	{
		SET_H_O_MOTO1;
	}
	else
	{
		SET_L_O_MOTO1;
		
	}
	
	if(value & O_MOTO2_PIN)
	{
		SET_H_O_MOTO2;
	}
	else
	{
		SET_L_O_MOTO2;
		
	}
	
	
	if(value & O_MOTO3_PIN)
	{
		SET_H_O_MOTO3;
	}
	else
	{
		SET_L_O_MOTO3;

	}
	

	if(value & O_MOTO4_PIN)
	{
		SET_H_O_MOTO4;
	}
	else
	{
		SET_L_O_MOTO4;
		
	}
	
}

void SetMotoPWM_A(unsigned int value)
{
	if(value & O_MOTO1_PIN)  //1&1 = 1
	{
		SET_H_O_MOTO1; // Set MOTO1 i.e PB5 HIGH
	}
	else
	{
		SET_L_O_MOTO1; 
		
	}
	
	if(value & O_MOTO2_PIN)
	{
		SET_H_O_MOTO2;
	}
	else
	{
		SET_L_O_MOTO2;
		
	}
	
	
	if(value & O_MOTO3_PIN)
	{
		SET_H_O_MOTO3;
	}
	else
	{
		SET_L_O_MOTO3;
		
	}
	

	if(value & O_MOTO4_PIN)  //Set also PB10 as HIGH
	{
		SET_H_O_MOTO4;
	}
	else
	{
		SET_L_O_MOTO4;
		
	}
	
}


void ClearMoto(void)
{
	SET_L_O_MOTO1;
	SET_L_O_MOTO2;
	SET_L_O_MOTO3;
	SET_L_O_MOTO4;
}



void MOTORUN(unsigned short * p_g_MotoAll,unsigned short mRunStep)
{
	int i,j;
	for(i=0;i<mRunStep;i++)
	{
//		ClearMoto();
		WDG_ResetCounter(); //reload the watchdog ÖØ×°ÔØ¿´ÃÅ¹·¶¨Ê±Æ÷  Prevents system reset during motor run
		//SetMotoPWM(PrintMotoHalfStep[*p_g_MotoAll  & 7],100);
		SetMotoPWM_A(PrintMotoHalfStep[(*p_g_MotoAll)  & 7]);//  PrintMotoHalfStep[(*p_g_MotoAll)  & 7] contains the 8-step sequence of a half-step stepper motor.(*p_g_MotoAll) & 7 gives value between 0–7, selecting the correct microstep.
		//So SetMotoPWM_A function set MOTO1 pin i.e AIN1 (PB5) & BIN2 (PB10) to HIGH for 1st step
		(*p_g_MotoAll)++;  //Moves to the next step by incrementing step index
		for(j=0;j<0x3000;j++);  //For delay purpose which controls stepper speed (Smaller delay = faster motor speed)
		
		// MyPrintf("%02X %02X ",g_ADCValue[0]&0xFF,(g_ADCValue[0] >>8)&0xFF ); //added for debugging which prints 2 bytes in hex
		
	}  //this for loop runs for 50 times
	ClearMoto(); //Clear MOTOR AIN1, AIN2, AIN3,AIN4 pins after 50 steps completed
}



void MOTORUN_FX(unsigned short * p_g_MotoAll,unsigned short mRunStep)
{
	int i,j;
//	GPIO_ADC5_Configuration();
//	WDG_ResetCounter(); //reload the watchdog ÖØ×°ÔØ¿´ÃÅ¹·¶¨Ê±Æ÷
//	delay_ms(200);
//WDG_ResetCounter(); //reload the watchdog ÖØ×°ÔØ¿´ÃÅ¹·¶¨Ê±Æ÷
		SetMotoPWM_A(PrintMotoHalfStep[(*p_g_MotoAll)  & 7]);
		

		for(j=0;j<0x2000;j++)
		{
			WDG_ResetCounter(); //reload the watchdog ÖØ×°ÔØ¿´ÃÅ¹·¶¨Ê±Æ÷
		}		
	for(i=0;i<mRunStep;i++)
	{
//		ClearMoto();
		WDG_ResetCounter(); //reload the watchdog ÖØ×°ÔØ¿´ÃÅ¹·¶¨Ê±Æ÷
		//SetMotoPWM(PrintMotoHalfStep[*p_g_MotoAll  & 7],100);
				(*p_g_MotoAll)--;
		SetMotoPWM_A(PrintMotoHalfStep[(*p_g_MotoAll)  & 7]);
		

		for(j=0;j<0x2000;j++);
//		j = 1200 - g_ADCValue[0];
//		// MyPrintf("%02X %02X ",j&0xFF,(j >>8)&0xFF );
	}
	
		SetMotoPWM_A(PrintMotoHalfStep[(*p_g_MotoAll)  & 7]);
		for(j=0;j<0x1000;j++)
		{
			WDG_ResetCounter(); //reload the watchdog ÖØ×°ÔØ¿´ÃÅ¹·¶¨Ê±Æ÷
		}	
	
	for(i=0;i<16;i++)
	{
		WDG_ResetCounter(); //reload the watchdog ÖØ×°ÔØ¿´ÃÅ¹·¶¨Ê±Æ÷
		(*p_g_MotoAll)++;
		SetMotoPWM_A(PrintMotoHalfStep[(*p_g_MotoAll)  & 7]);
		for(j=0;j<0x2000;j++);
	}	
	
	
	ClearMoto();
}
 #define RFID_Flash_Dat (0x1080000 - 0x1000)


void SaveCOnfigtoFlash (unsigned char * pbuf,unsigned short mplen)
{
	unsigned short m_pag,k;
	unsigned char mbuf[128];
	memset(mbuf,0,mplen);
	memcpy(mbuf,pbuf,mplen);
#ifdef DEBUG	//5th log
	MyPrintf("WriteData to mbuf flash \r\n");
	Before_PrinterCOnfig();
	
	for(int i=0;i<128;i++)
	   MyPrintf("mbuf:%X ",mbuf[i]);
	
#endif	
	m_pag = (mplen + 31)/32;
	for(k=0;k<m_pag;k++)
	{
		 enc_erase_flash_32byte((unsigned int)RFID_Flash_Dat + k*32);
		 enc_write_flash((unsigned int)RFID_Flash_Dat + k*32, (unsigned char *)&mbuf[k*32], 32);		
	}
	
}



void ReadCOnfigFromFlash (unsigned char * pbuf,unsigned short mplen)
{
	
	enc_read_flash((unsigned int)RFID_Flash_Dat, pbuf,mplen);
}


#ifdef VALIDATION_TEST_CODE_CR1
void K2_Driver_Update(void) {
    static K2_STATE_T state = K2_IDLE;
    static uint16_t timer = 0;
    
    // PC9 is Active LOW
    uint8_t pressed = (GET_I_KEY_LF == 0); 

    switch (state) {
        case K2_IDLE:
            if (pressed) { timer = 0; state = K2_DEBOUNCE_PRESS; }
            break;

        case K2_DEBOUNCE_PRESS:
            if (++timer >= 20) { state = pressed ? K2_WAIT_RELEASE : K2_IDLE; timer = 0; }
            break;

        case K2_WAIT_RELEASE:
            timer++;
            if (!pressed) { timer = 0; state = K2_DEBOUNCE_RELEASE; }
            else if (timer >= 500) { g_K2_Event = K2_EVT_HOLDING; state = K2_HOLD; }
            break;

        case K2_DEBOUNCE_RELEASE:
            if (++timer >= 20) { timer = 0; state = K2_WAIT_SECOND_TAP; }
            break;

        case K2_WAIT_SECOND_TAP:
            if (pressed) { g_K2_Event = K2_EVT_DOUBLE_TAP; state = K2_DEBOUNCE_PRESS; timer = 0; }
            else if (++timer >= 300) { g_K2_Event = K2_EVT_SINGLE_TAP; state = K2_IDLE; }
            break;

        case K2_HOLD:
            if (!pressed) { g_K2_Event = K2_EVT_NONE; state = K2_IDLE; }
            break;
    }
}
#endif