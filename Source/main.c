
/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "PDL.h"
#include <stdio.h>
#include "ReceiveBufferPro.h"
#include "macros.h"
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Include the EMS interface only for guided builds.
 * 2. Keep production preprocessing independent of the module header.
 * 3. Provide the startup integration API to the authorized caller.
 */

extern _PDL		PRINTER_PDL ;
extern void ServiceIRQ_A_Handler(void);
extern int Handler_main(void);
extern void ProcessMotoLineData(void);
extern void OneLinePrintDataSend(void);
extern void SysTickProFun(void);
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Declare external receiver callbacks only in legacy builds.
 * 2. Avoid guided references to transport-only interfaces.
 * 3. Preserve the existing declarations for production and vendor builds.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
extern unsigned short PUSB_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) ;
extern unsigned short BT_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) ;
extern void RS232_USART_Handler(void);
extern void TTL_USART_Handler(void); 
#endif
extern unsigned short g_PowerFlag;

extern unsigned int gPowerOFFCount;
extern unsigned int g_totaldatanum;
#ifdef VALIDATION_TEST_CODE_CR1
uint32_t g_Flash_Calculated_Checksum;
extern const uint32_t golden_checksum;
volatile uint32_t g_Stored_Checksum;
uint8_t g_Checksum_Flag;
int temp;
#endif	

int main (void)
{ 

	//重新映射中断
	//-重新映射打印机中断函数
		SYSCTRL_HCLKConfig(SYSCTRL_HCLK_Div_None);
	gPowerOFFCount = 0; //Reset power off counter
	PRINTER_PDL.SYS._SystemSysTickIRQHandler = SysTickProFun;//Timer0  //This called when Timer0 Initialize for 1mSec//explain charge indication status and power ON detection state
	PRINTER_PDL.SYS._SystemPrintIRQHandler = ProcessMotoLineData;  //Timer1 (Process motor line data)
	PRINTER_PDL.SYS._SystemPrintLineDatIRQHandler = OneLinePrintDataSend; //Timer2 (print 1 line)

	PRINTER_PDL.SERVICE._ServiceIRQ_A_Handler = ServiceIRQ_A_Handler;	 //ProcessStbSingle() called from this function
	
	
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Keep external receive callbacks in legacy configurations.
 * 2. Preserve the legacy assignment order and printer callbacks exactly.
 * 3. Prevent serial, USB and BT input from entering the guided flow.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	g_PowerFlag = 0;
#else
	PRINTER_PDL.RS232._RxInterruptIRQHandler = RS232_USART_Handler;
	PRINTER_PDL.TTL._RxInterruptIRQHandler = TTL_USART_Handler;
	g_PowerFlag = 0;
	PRINTER_PDL.USB._ReceiveNBytes = PUSB_ReceiveNBytes;
	
	#ifndef EMS_VENDOR_TEST_CODE   ////Modification for EMS vendor Test Code (Kajal: 06/12/2025)
     	PRINTER_PDL.BT._ReceiveNBytes = BT_ReceiveNBytes;   //This buffer is used to receive data from BT to print (Need to add above this for Regular code)
  #endif
#endif
		
	
	//初始化系统模块
	PRINTER_PDL.SYS._SystemInit();	
	//初始化系统IO
	PRINTER_PDL.SYS._SystemIOInit();
#ifdef VALIDATION_TEST_CODE_CR1	
	g_Stored_Checksum = golden_checksum;
	g_Flash_Calculated_Checksum = Flash_Checksum_Calculation();
//	g_Flash_Calculated_Checksum+=1;  //To create faluty condition of checksum calculation
	if(g_Flash_Calculated_Checksum == g_Stored_Checksum)
			g_Checksum_Flag = 1;
#endif	
		__RESETPRIMASK();
	//ADC功能模块初始化
	//BT功能模块初始化
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Skip Bluetooth stack startup in guided EMS.
 * 2. Preserve the original startup call for legacy builds.
 * 3. Keep shared GPIO setup immediately after this branch.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	/* Guided EMS does not start the radio stack. */
#else
	PRINTER_PDL.BT._Init_Fun(0); 	
		enable_gpio_32();
#endif
	
//	PRINTER_PDL.ADC._GPIO_Init_Fun(4);	
	//打印中断初始化
	PRINTER_PDL.SYS._SystemPrintIRQInit();    //Timer1 & Timer2 Initialization
	
	//处理一行打印数据中断初始化
	PRINTER_PDL.SYS._SystemPrintLineDatInit();
	

	PRINTER_PDL.SERVICE._Init_Fun();
	
	//初始化系统时钟
	PRINTER_PDL.SYS._SystemSysTickInit(); //Timer0 Initialization

	//电机功能初始化 
	PRINTER_PDL.MOTO._Init_Fun();
	
	//蓝牙串口初始化
//	PRINTER_PDL.RS232._Init_Fun(0x06);
	//BT功能模块初始化
//	PRINTER_PDL.BT._Init_Fun(0);
	//初始化打印头数据发送


#ifndef PSF20_EMS_TEST_CODE_V1_0
	PRINTER_PDL.SDTH._Init_Fun();
#endif
	
	//RFID模块功能初始化
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Skip RFID startup in guided mode.
 * 2. Avoid calling the unused driver slot.
 * 3. Retain print head and SPI setup.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
	PRINTER_PDL.RFID._Init_Fun();
#endif

	//flash spi读取功能初始化
	PRINTER_PDL.SPI._Init_Fun();

	//USB 功能模块
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Skip USB data initialization in guided EMS.
 * 2. Preserve the original USB initialization for legacy builds.
 * 3. Keep shared printer and power initialization active.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	/* USB data service is excluded in guided mode. */
#else
	PRINTER_PDL.USB._Init_Fun();	
#endif

//	PRINTER_PDL.SYS._POWER_EN();//开启电源
	PRINTER_PDL.ADC._GPIO_Init_Fun(4);
#ifdef PSF20_EMS_TEST_CODE_V1_0
	/* ADC setup enables GPIO32 before the head SPI clock is routed to it. */
	PRINTER_PDL.SDTH._Init_Fun();
#endif
#ifdef VALIDATION_TEST_CODE_CR1	

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)
	//	MyPrintf("g_Stored_Checksum=%X\r\n",g_Stored_Checksum);
	//	MyPrintf("CalcCRC=%X\r\n",g_Flash_Calculated_Checksum);
    MyPrintf("g_Checksum_Flag=%d\r\n",g_Checksum_Flag);
#endif
	g_totaldatanum = 0;	
	if(g_Checksum_Flag == 1)
	{
			Handler_main();
	}
	else
	{
//		// MyPrintf("\r\nChecksum Failed\r\n");
    g_PowerFlag = 0;
    Flash_Checksum_Failed();
	}
#else 
		Handler_main();
#endif	
}

	//
//	PRINTER_PDL.SYS._POWER_EN();//开启电源
//	while(1)
//	{
//		PRINTER_PDL.SYS._LED_Charge_ON();
//		PRINTER_PDL.SYS._LED_Stauts_ON();		
//		PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog 重装载看门狗定时器
//	}
