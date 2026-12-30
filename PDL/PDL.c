/* ******************************************************************************
´òÓ¡»úÇý¶¯²ã£¬Ö÷ÒªÓÃÓÚÏÎ½Ó´òÓ¡»úÓ¦ÓÃ²ãÓëÐ¾Æ¬Ó²¼þ


****************************************************************************** */
/*******************************************************************************
 * Include files
 ******************************************************************************/

#include "PDL.h"
#include "macros.h"

const unsigned int PrintMotoHalfStep[8]={MOTO_RUN_HALF_1_CODR,MOTO_RUN_HALF_2_CODR,MOTO_RUN_HALF_3_CODR,MOTO_RUN_HALF_4_CODR,MOTO_RUN_HALF_5_CODR,MOTO_RUN_HALF_6_CODR,MOTO_RUN_HALF_7_CODR,MOTO_RUN_HALF_8_CODR};
_PDL		PRINTER_PDL =
{
	{
		PDL_SYS_SystemInit , 
		PDL_SYS_SystemIOInit , 
		PDL_SYS_SystemPrintIRQInit , //Tim 1& tim 2 configure -->Printer Timer
		PDL_SYS_SystemPrintLineDatInit ,
		PDL_SYS_SystemSysTickInit ,  //Timer 0 configure ---> System Timer
		PDL_SYS_SystemPrintIRQ_EN ,  //TIM1 Enable function
		PDL_SYS_SystemPrintIRQ_DIS , //TIM1 Disable function
		PDL_SYS_SystemPrintLineDat_EN , //TIM2 Enable function
		PDL_SYS_SystemPrintLineDat_DIS , //TIM2 Disable function 
		PDL_SYS_SystemPrintIRQHandler , //_SystemPrintIRQHandler is a function pointer, not a normal function as this is used to assigns the function ProcessMotoLineData
		PDL_SYS_SystemPrintLineDatIRQHandler , //This is also a function pointer 
		PDL_SYS_SystemSysTickIRQHandler ,  //This is also a function pointer 
		PDL_SYS_LAT_L , 
		PDL_SYS_LAT_H , 
		PDL_SYS_STB_ALL_CLEAR , 
		PDL_SYS_STB_ALL_SET , 
		PDL_SYS_STB_A_EN , 
		PDL_SYS_STB_A_DIS , 
		PDL_SYS_STB_B_EN , 
		PDL_SYS_STB_B_DIS , 
		PDL_SYS_Charge_LED1_ON , 
		PDL_SYS_Charge_LED1_OFF , 
		PDL_SYS_Charge_LED2_ON , 
		PDL_SYS_Charge_LED2_OFF , 
		PDL_SYS_Charge_LED3_ON , 
		PDL_SYS_Charge_LED3_OFF , 
		PDL_SYS_BEEP_EN , 
		PDL_SYS_BEEP_DIS , 
		PDL_SYS_LED_Power_ON , 
		PDL_SYS_LED_Power_OFF , 
		PDL_SYS_LED_Power_Trig , 
		PDL_SYS_GET_LED_Power,		
		PDL_SYS_LED_Stauts_ON , 
		PDL_SYS_LED_Stauts_OFF , 
		PDL_SYS_LED_Stauts_Trig , 
		PDL_SYS_GET_LED_Stauts,
		PDL_SYS_LED_Charge_ON , //No use of this function (can be remove from this struct) 
		PDL_SYS_LED_Charge_OFF , 
		PDL_SYS_LED_Charge_Trig , 
		PDL_SYS_GET_GET_Charge_LED1,
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Exclude unused wireless status callbacks.
 * 2. Retain physical control of the BT test LED.
 * 3. Keep the original system driver offsets.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
		0, 0, 0, 0,
#else
		PDL_SYS_LED_WIFI_Link_ON , 
		PDL_SYS_LED_WIFI_Link_OFF , 
		PDL_SYS_LED_WIFI_Link_Trig , 
		PDL_SYS_GET_LED_WIFI_Link,
#endif
		PDL_SYS_LED_BT_Link_ON ,
		PDL_SYS_LED_BT_Link_OFF , 
		PDL_SYS_LED_BT_Link_Trig ,
		PDL_SYS_GET_LED_BT_Link,
		PDL_SYS_GetDIPswitchStatus , 
		PDL_SYS_POWER_EN , 
		PDL_SYS_POWER_DIS , 
		PDL_SYS_PeripheralVcc_EN , 
		PDL_SYS_PeripheralVcc_DIS , 
		PDL_SYS_GetKey_POW , 
		PDL_SYS_GetKey_LF , 
		PDL_SYS_GetKey_SEL , 
		PDL_SYS_Get_Plus_POW , 
		PDL_SYS_Get_Plus_LF ,
		PDL_SYS_Get_Plus_SEL , 
		PDL_SYS_Drive_Power_EN , 
		PDL_SYS_Drive_Power_DIS , 
		PDL_SYS_Drive_Power_Trig , 
		PDL_SYS_WDG_ReloadCounter,
		PDL_SYS_GetHSStatus,
		PDL_SYS_GetChargeNCHRG,
		PDL_SYS_GetChargeNSTDBY,
		PDL_SYS_Charge_EN ,
		PDL_SYS_Charge_DIS,
		PDL_SYS_GetCurVoltageLevel,
		PDL_SYS_GetCurTemperatureLevel,
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Leave configuration storage callbacks disconnected.
 * 2. Keep both slots in the system table.
 * 3. Retain the independent flash checksum and font access.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
		0, 0,
#else
		PDL_SYS_SavePrinterConfig,
		PDL_SYS_ReadPrinterConfig,
#endif
		PDL_SYS_DelayNus,
		PDL_SYS_PaperOutDet,
		PDL_SYS_PaperGapDet				
	},
	{
		PDL_MOTO_Init_Fun , 
		PDL_MOTO_MotoDisable , 
		PDL_MOTO_SetMotoOutputPWM , 
		PDL_MOTO_SetMotoOutputIO ,
		PDL_MOTO_MotoRun_FX,
		PDL_MOTO_MotoRun_RW
	},
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Disconnect parallel, TTL, RS232, Bluetooth and Wi-Fi.
 * 2. Preserve the five driver table positions.
 * 3. Retain ADC and head control below.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	{0}, {0}, {0}, {0}, {0},
#else
	{
		PDL_PARAL_Init_Fun , 
		PDL_PARAL_SetBusy , 
		PDL_PARAL_ClearBusy , 
		PDL_PARAL_SetACK , 
		PDL_PARAL_ClearACK , 
		PDL_PARAL_SetPE , 
		PDL_PARAL_ClearPE , 
		PDL_PARAL_ReadChar , 
		PDL_PARAL_EXTInterruptStatus , 
		PDL_PARAL_EXTInterruptIRQHandler 
	},
	{
		PDL_TTL_Init_Fun , 
		PDL_TTL_GetBusy , 
		PDL_TTL_SetBusy , 
		PDL_TTL_ClearBusy , 
		PDL_TTL_WriteChar,
		PDL_TTL_SendChar , 
		PDL_TTL_SendBuf,
		PDL_TTL_ReceivedChar , 
		PDL_TTL_RxInterruptStatus , 
		PDL_TTL_IsRXFIFONotEmpty , 
		PDL_TTL_RxInterruptIRQHandler 
	},
	{
		PDL_RS232_Init_Fun , 
		PDL_RS232_GetBusy , 
		PDL_RS232_SetBusy , 
		PDL_RS232_ClearBusy , 
		PDL_RS232_WriteChar,
		PDL_RS232_SendChar , 
		PDL_RS232_SendBuf,
		PDL_RS232_ReceivedChar , 
		PDL_RS232_RxInterruptStatus , 
		PDL_RS232_IsRXFIFONotEmpty , 
		PDL_RS232_RxInterruptIRQHandler 
	},
	{
		PDL_BT_Init_Fun , 
		PDL_BT_SetBTName,
		PDL_BT_SetBTKEY,
		PDL_BT_GetConnect , 
		PDL_BT_GetBusy , 
		PDL_BT_SetBusy ,
		PDL_BT_ClearBusy ,
		PDL_BT_WriteChar,		
		PDL_BT_SendChar , 
		PDL_BT_ReceivedChar , 
		PDL_BT_RxInterruptStatus , 
		PDL_BT_RxInterruptIRQHandler,
		PDL_BT_ReceiveNBytes,
		PDL_BT_ReturnNBytes,
		PDL_BT_DisConnect
	},	
	{
		PDL_WIFI_Init_Fun , 
		PDL_WIFI_GetBusy , 
		PDL_WIFI_SetBusy , 
		PDL_WIFI_ClearBusy , 
		PDL_WIFI_SetRest , 
		PDL_WIFI_ClearRest , 
		PDL_WIFI_GetLink , 
		PDL_WIFI_WriteChar,
		PDL_WIFI_SendChar , 
		PDL_WIFI_ReceivedChar , 
		PDL_WIFI_RxInterruptStatus , 
		PDL_WIFI_RxInterruptIRQHandler
	},	
#endif
	{
		PDL_ADC_Init_Fun , 
		PDL_ADC_HVIN_Init_Fun	,	
		PDL_ADC_GPIO_Init_Fun	,	
		PDL_ADC_GetDriveVoltage , 
		PDL_ADC_GetRefPhotoelectric , 
		PDL_ADC_GetCorPhotoelectric ,
		PDL_ADC_GetPTemperature 
	},	
	{
		PDL_SDTH_Init_Fun , 
		PDL_SDTH_SendToHead_u16 , 
		PDL_SDTH_SendToHead_u32 ,
		PDL_SDTH_DMA_SendToHead_u16 ,
		PDL_SDTH_DMA_SendToHead_u32 ,
		PDL_SDTH_IS_Send_Empty ,
		PDL_SDTH_DMA_SendToHead_u8
	},	
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Remove RFID and network hooks from the guided driver table.
 * 2. Keep slot offsets and shared SPI functions unchanged.
 * 3. Preserve all original callbacks in production.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	{0}, {0},
#else
	{
		PDL_RFID_Init_Fun , 
		PDL_RFID_VCC_EN , 
		PDL_RFID_VCC_DIS , 
		PDL_RFID_CS_EN , 
		PDL_RFID_CS_DIS , 
		PDL_RFID_SetRest , 
		PDL_RFID_ClearRest , 
		PDL_RFID_WriteByte , 
		PDL_RFID_ReadByte  	
	},
	{
		PDL_NET_Init_Fun , 
		PDL_NET_CS_EN , 
		PDL_NET_CS_DIS , 
		PDL_NET_SetRest , 
		PDL_NET_ClearRest , 
		PDL_NET_WriteByte , 
		PDL_NET_ReadByte  
	},
#endif
	{
		PDL_SPI_Init_Fun , 
		PDL_SPI_CS_EN , 
		PDL_SPI_CS_DIS , 
		PDL_SPI_CS_E1_EN , 
		PDL_SPI_CS_E1_DIS , 
		PDL_SPI_SendDat_u32 , 
		PDL_SPI_SendDat_u16 , 
		PDL_SPI_SendDat_u8  ,
		PDL_SPI_SendData,
		PDL_SPI_SendBuff,
		PDL_SPI_SendAndReceiveData
	},
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Zero unused guided communication tables and callback roots.
 * 2. Keep charger detection in the original sixth slot.
 * 3. Preserve every original table for non-guided firmware.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	{
		0,
		0,
		0,
		0,
		0,
		PDL_USB_GetUSBDet ,
		0,
		0,
		0,
		0
	},
#else
	{
		PDL_USB_Init_Fun , 
		PDL_USB_POWER_EN , 
		PDL_USB_POWER_DIS , 
		PDL_USB_Connect , 
		PDL_USB_DisConnect , 
		PDL_USB_GetUSBDet , 
		PDL_USB_ReceiveNBytes , 
		PDL_USB_ReturnNBytes,
		PDL_USB_ReceiveEPValid , 
		PDL_USB_Judge_EN_EPValid 
	},
#endif
	{
		PDL_SERVICE_Init_Fun,
		PDL_SERVICE_ServiceIRQ_A_EN,
		PDL_SERVICE_ServiceIRQ_A_DIS,
		PDL_SERVICE_ServiceIRQ_A_Handler,
		PDL_SERVICE_ServiceIRQ_B_EN,
		PDL_SERVICE_ServiceIRQ_B_DIS,
		PDL_SERVICE_ServiceIRQ_B_Handler,
		PDL_SERVICE_ServiceIRQ_C_EN,
		PDL_SERVICE_ServiceIRQ_C_DIS,
		PDL_SERVICE_ServiceIRQ_C_Handler,
		PDL_SERVICE_ServiceIRQ_D_EN,
		PDL_SERVICE_ServiceIRQ_D_DIS,
		PDL_SERVICE_ServiceIRQ_D_Handler,
		PDL_SERVICE_PrinterIdle,
		PDL_SERVICE_PrinterBusy		
	}

};


//=============================================================

 /****************************************************************************
 * º¯ÊýÃû£ºRAMAIC_EndISR()
 * ¹¦  ÄÜ£º·´×ªÒ»¸ö×Ö
  ****************************************************************************/
unsigned int RevInt(unsigned int x) {
   x = ((x & 0x55555555) <<  1) | ((x >>  1) & 0x55555555);
   x = ((x & 0x33333333) <<  2) | ((x >>  2) & 0x33333333);
   x = ((x & 0x0F0F0F0F) <<  4) | ((x >>  4) & 0x0F0F0F0F);
   x = (x << 24) | ((x & 0xFF00) << 8) |
       ((x >> 8) & 0xFF00) | (x >> 24);
   return x;
}
 /****************************************************************************
 * º¯ÊýÃû£ºCalintCount()
 * ¹¦  ÄÜ£º¼ÆËãÒ»¸ö×ÖÖÐ1µÄ¸öÊý
  ****************************************************************************/
int CalintCount(unsigned int x) {
   x = x - ((x >> 1) & 0x55555555);
   x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
   x = (x + (x >> 4)) & 0x0F0F0F0F;
   x = x + (x >> 8);
   x = x + (x >> 16);
   return x & 0x0000003F;
}
 /****************************************************************************
 * º¯ÊýÃû£ºTranspose32()
 * ¹¦  ÄÜ£ºÐý×ª32X32Î»µÄÍ¼ÐÎ
  ****************************************************************************/
void Transpose32(unsigned int a[32])
{
   int j, k;
   unsigned int m, t;
   for (j = 16, m = 0x0000FFFF; j; j >>= 1, m ^= m << j)
   {
      for (k = 0; k < 32; k = ((k | j) + 1) & ~j)
      {
         t = (a[k] ^ (a[k|j] >> j)) & m;
         a[k] ^= t;
         a[k|j] ^= (t << j);
      }
   }
}
 /****************************************************************************
 * º¯ÊýÃû£ºTranspose16()
 * ¹¦  ÄÜ£ºÐý×ª16X16Î»µÄÍ¼ÐÎ
  ****************************************************************************/
void Transpose16(unsigned short a[16])
{
   int j, k;
   unsigned int m, t;
   for (j = 8, m = 0x00FF; j; j >>= 1, m ^= m << j)
   {
      for (k = 0; k < 16; k = ((k | j) + 1) & ~j)
      {
         t = (a[k] ^ (a[k|j] >> j)) & m;
         a[k] ^= t;
         a[k|j] ^= (t << j);
      }
   }
}
 /****************************************************************************
 * º¯ÊýÃû£ºTranspose16()
 * ¹¦  ÄÜ£ºÐý×ª64X64Î»µÄÍ¼ÐÎ
  ****************************************************************************/
void Transpose64(unsigned long long a[64])
{
   unsigned long long j, k;
   unsigned long long m, t;
   for (j = 32, m = 0x00000000FFFFFFFF; j; j >>= 1, m ^= m << j)
   {
      for (k = 0; k < 64; k = ((k | j) + 1) & ~j)
      {
         t = (a[k] ^ (a[k|j] >> j)) & m;
         a[k] ^= t;
         a[k|j] ^= (t << j);
      }
   }
}

//=============================================================
//=============================================================
//=============================================================
//=============================================================
//=============================================================
//=============================================================
//=============================================================
//=============================================================
//=============================================================
//===============ÏµÍ³¶¨Ê±Æ÷ÖÐ¶Ï==============================================
//extern uint16_t m_au16Adc1SaValue[ADC1_CH_COUNT];
void Pro_SysTick_IrqHandler(void)
{
	//µ÷ÓÃ¿Í»§¶Ë¶¨Ê±Æ÷´¦ÀíÖÐ¶Ï
	PRINTER_PDL.SYS._SystemSysTickIRQHandler();
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Keep the common system tick callback active for guided EMS.
 * 2. Exclude the validation-only K2 detector from guided timing.
 * 3. Retain the original detector in every other build.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
#else
	#ifdef VALIDATION_TEST_CODE_CR1
	K2_Driver_Update();
	#endif
#endif
}

//==============´òÓ¡ÔËÐÐºËÐÄÖÐ¶Ï==============================================
void PrintRun_IrqHandler(void)
{
	//µ÷ÓÃ¿Í»§¶Ë¶¨Ê±Æ÷´¦ÀíÖÐ¶Ï
	PRINTER_PDL.SYS._SystemPrintIRQ_DIS();
	PRINTER_PDL.SYS._SystemPrintIRQHandler();
}
//==============´¦ÀíÒ»ÐÐ´òÓ¡Êý¾ÝÖÐ¶Ï==============================================
void Pro_LineData_IrqHandler(void)
{
	//µ÷ÓÃ¿Í»§¶Ë¶¨Ê±Æ÷´¦ÀíÖÐ¶Ï
	PRINTER_PDL.SYS._SystemPrintLineDat_DIS();
	PRINTER_PDL.SYS._SystemPrintLineDatIRQHandler();
}
//=============USBÖÐ¶Ï´¦ÀíÖÐµ÷ÓÃ=½ÓÊÕUSBÊý¾Ý=======================================
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Deletion
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Exclude unused USB data setup and receive callbacks in guided EMS.
 * 2. Keep USB power and physical detection implementations available.
 * 3. Preserve each original definition in non-guided firmware.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
unsigned short USB_IRQ_DataRecive(unsigned char *mbuff,unsigned short mlen)
{
	return PRINTER_PDL.USB._ReceiveNBytes(mbuff,mlen);
}
#endif


//=============USBÖÐ¶Ï´¦ÀíÖÐµ÷ÓÃ=½ÓÊÕUSBÊý¾Ý=======================================
unsigned short BT_IRQ_ReceiveNBytes(unsigned char *mbuff,unsigned short mlen)
{
	return PRINTER_PDL.BT._ReceiveNBytes(mbuff,mlen);
}


//=============À¶ÑÀ´®¿ÚÖÐ¶Ï´¦ÀíÖÐµ÷ÓÃ=======================================
void BT_IRQ_DataRecive(void)
{
	PRINTER_PDL.BT._RxInterruptIRQHandler();
}
//=============232´®¿ÚÖÐ¶Ï´¦ÀíÖÐµ÷ÓÃ=======================================
void RS23_IRQ_DataRecive(void)
{
	PRINTER_PDL.RS232._RxInterruptIRQHandler();
}
//=============TTL´®¿ÚÖÐ¶Ï´¦ÀíÖÐµ÷ÓÃ=======================================
void TTL_IRQ_DataRecive(void)
{
	PRINTER_PDL.TTL._RxInterruptIRQHandler();
}

//=============EXTIÍâ²¿ioÖÐ¶Ï´¦ÀíÖÐµ÷ÓÃ=======================================
void PARALLEL_IRQ_DataRecive(void)
{
	PRINTER_PDL.PARALLEL._EXTInterruptIRQHandler ();
}


//==============·þÎñÖÐ¶Ï»Øµ÷´¦Àíº¯Êý==============================================
void Pro_ServiceIRQ_A_Handler(void)
{
	//ÏÈ¹Ø±ÕÔÙµ÷ÓÃ´¦Àíº¯Êý
	PRINTER_PDL.SERVICE._ServiceIRQ_A_DIS();
	PRINTER_PDL.SERVICE._ServiceIRQ_A_Handler();
}

void Pro_ServiceIRQ_B_Handler(void)
{
	PRINTER_PDL.SERVICE._ServiceIRQ_B_DIS();
	PRINTER_PDL.SERVICE._ServiceIRQ_B_Handler();
}

void Pro_ServiceIRQ_C_Handler(void)
{
	PRINTER_PDL.SERVICE._ServiceIRQ_C_DIS();
	PRINTER_PDL.SERVICE._ServiceIRQ_C_Handler();
}

void Pro_ServiceIRQ_D_Handler(void)
{
	PRINTER_PDL.SERVICE._ServiceIRQ_C_DIS();
	PRINTER_PDL.SERVICE._ServiceIRQ_D_Handler();
}

/*==================================================================
													ÏµÍ³·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemInit()
* ¹¦ÄÜ: ÆôÓÃÏµÍ³¹¤ÄÜ£¬Ê±ÖÓ£¬¿´ÃÅ¹·.......
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: ÏµÍ³³õÊ¼»¯,¿´ÃÅ¹· £¬ÖÐ¶Ï£¬ÄÚºË¹¦ÄÜ
****************************************************************************/
void PDL_SYS_SystemInit (void) 
{
	WDT_Configuration();
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Prevent guided EMS startup from enabling debug output.
 * 2. Keep watchdog setup active in both configurations.
 * 3. Preserve the original setup for non-guided builds.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	/* Guided EMS keeps the watchdog and omits debug initialization. */
#else
	Debug_Configuration();
#endif
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemIOInit()
* ¹¦ÄÜ: ÏµÍ³io³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemIOInit (void) 
{
	GPIO_Configuration();
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintIRQInit()
* ¹¦ÄÜ: ´òÓ¡ÖÐ¶Ï³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQInit (void)
{
	Printer_TIMER_Configuration();
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintLineDatInit()
* ¹¦ÄÜ: ´¦ÀíÒ»ÐÐ´òÓ¡Êý¾ÝÖÐ¶Ï³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDatInit (void)
{
	//Ò»Æð³õÊ¼»¯
	//Printer_TIMER_Configuration();
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemSysTickInit()
* ¹¦ÄÜ: ÏµÍ³¶¨Ê±Æ÷³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemSysTickInit (void)
{
	System_TIMER_Configuration();
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintIRQ_EN()
* ¹¦ÄÜ: ´òÓ¡ÖÐ¶Ï³õÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQ_EN (unsigned short mTimeLen)
{
	EnableTimer(TIM1,mTimeLen);
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintIRQ_DIS()
* ¹¦ÄÜ: ´òÓ¡ÖÐ¶Ï½ûÖ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQ_DIS (void) 
{
	DisableTimer(TIM1);
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintLineDat_EN()
* ¹¦ÄÜ: ´¦ÀíÒ»ÐÐ´òÓ¡Êý¾ÝÖÐ¶ÏÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDat_EN (unsigned short mTimeLen) 
{
	EnableTimer(TIM2,mTimeLen);
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintLineDat_DIS()
* ¹¦ÄÜ: ´¦ÀíÒ»ÐÐ´òÓ¡Êý¾ÝÖÐ¶Ï½ûÖ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDat_DIS (void) 
{
	DisableTimer(TIM2);
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintIRQHandler()
* ¹¦ÄÜ: ´òÓ¡ÖÐ¶Ï´¦Àí
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQHandler (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemPrintLineDatIRQHandler()
* ¹¦ÄÜ: ´¦ÀíÒ»ÐÐ´òÓ¡Êý¾ÝÖÐ¶Ï´¦Àí
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDatIRQHandler (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SystemSysTickIRQHandler()
* ¹¦ÄÜ: ÏµÍ³¶¨Ê±Æ÷´¦ÀíÖÐ¶Ï
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SystemSysTickIRQHandler (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LAT_L()   
* ¹¦ÄÜ: Ëø´æÐÅºÅµÍ 
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
Description: 
SET_L_O_LAT is being repeatedly executed to generate a narrow repeating pulse.
-On some low-cost microcontrollers, repeatedly writing the GPIO output register generates a precise timing pulse
-Repetitive writes can create delay without using a for loop or function call
-Used to strobe “LAT” lines of printers or stepper motor drivers
for (int i = 0; i < 72; i++){      // 72 = total original repetitions
        Set_L_O_LAT_Low();}  //Logic Modification

****************************************************************************/
void PDL_SYS_LAT_L (void) 
{
	SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;
	SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;
	SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;
	SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;
	SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;
	SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;SET_L_O_LAT;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LAT_H()
* ¹¦ÄÜ: Ëø´æÐÅºÅ¸ß
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LAT_H (void) 
{
	SET_H_O_LAT;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_ALL_CLEAR()
* ¹¦ÄÜ: ËùÓÐ¼ÓÈÈÏßÇå³ý¼ÓÈÈ×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_STB_ALL_CLEAR (void) 
{
	SET_L_O_STB1;
	SET_L_O_STB2;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_ALL_SET()
* ¹¦ÄÜ: ËùÓÐ¼ÓÈÈÏßÉèÖÃ¼ÓÈÈ×´Ì¬ 
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_STB_ALL_SET (void) 
{
	SET_H_O_STB1;
	SET_H_O_STB2;

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_A_EN()
* ¹¦ÄÜ: ¼ÓÈÈÏßA×é Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_STB_A_EN (void) 
{

	SET_H_O_STB1;

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_A_DIS()
* ¹¦ÄÜ: ¼ÓÈÈÏßA×é Çå³ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_STB_A_DIS (void) 
{

	SET_L_O_STB1;

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_B_EN()
* ¹¦ÄÜ: ¼ÓÈÈÏßB×é Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_STB_B_EN (void) 
{

	SET_H_O_STB2;

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_B_DIS()
* ¹¦ÄÜ: ¼ÓÈÈÏßB×é Çå³ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_STB_B_DIS (void) 
{

	SET_L_O_STB2;

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_C_EN()
* ¹¦ÄÜ: ¼ÓÈÈÏßC×é Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Charge_LED1_ON (void) 
{
	SET_H_O_LED_CH1;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_C_DIS()
* ¹¦ÄÜ: ¼ÓÈÈÏßC×é Çå³ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Charge_LED1_OFF (void) 
{
	SET_L_O_LED_CH1;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_D_EN()
* ¹¦ÄÜ: ¼ÓÈÈÏßD×é Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Charge_LED2_ON (void) 
{
	SET_H_O_LED_CH2;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_D_DIS()
* ¹¦ÄÜ: ¼ÓÈÈÏßB×é Çå³ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Charge_LED2_OFF (void) 
{
	SET_L_O_LED_CH2;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_E_EN()
* ¹¦ÄÜ: ¼ÓÈÈÏßE×é Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/


void PDL_SYS_Charge_LED3_ON (void) 
{
	SET_H_O_LED_CH3;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_E_DIS()
* ¹¦ÄÜ:  ¼ÓÈÈÏßE×é Çå³ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Charge_LED3_OFF (void) 
{
	SET_L_O_LED_CH3;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_BEEP_EN()
* ¹¦ÄÜ: ¼ÓÈÈÏßF×é Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_BEEP_EN (void) 
{
	SET_H_O_BEEP;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_STB_F_DIS()
* ¹¦ÄÜ:¼ÓÈÈÏßF×é Çå³ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_BEEP_DIS (void) 
{
	SET_L_O_BEEP;
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Power_ON()
* ¹¦ÄÜ: ×´Ì¬Ö¸Ê¾µÆ ON
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Power_ON (void) 
{

	SET_H_O_LEDR;

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Power_OFF()
* ¹¦ÄÜ: ×´Ì¬Ö¸Ê¾µÆ OFF
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Power_OFF (void) 
{
	SET_L_O_LEDR;

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Power_Trig()
* ¹¦ÄÜ:  ×´Ì¬Ö¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Power_Trig (void) 
{
	#ifdef POWER_LED_EN
	if(GET_LEDR_OUT)
	{
		SET_L_O_LEDR;
	}
	else
	{
		SET_H_O_LEDR;
	}
	#endif	
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_GET_LED_Power()
* ¹¦ÄÜ:  ×´Ì¬Ö¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_Power (void) 
{
	#ifdef POWER_LED_EN
	return GET_LEDR_OUT;
	#endif
	return 0;

}

/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Stauts_ON()
* ¹¦ÄÜ: ×´Ì¬Ö¸Ê¾µÆ ON
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Stauts_ON (void) 
{
	SET_H_O_LEDG;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Stauts_OFF()
* ¹¦ÄÜ: ×´Ì¬Ö¸Ê¾µÆ OFF
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Stauts_OFF (void) 
{
	SET_L_O_LEDG;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Stauts_Trig()
* ¹¦ÄÜ:  ×´Ì¬Ö¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Stauts_Trig (void) 
{
	if(GET_LEDG_OUT)
	{
		SET_L_O_LEDG;
	}
	else
	{
		SET_H_O_LEDG;
	}
	
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_GET_LED_Stauts()
* ¹¦ÄÜ:  ×´Ì¬Ö¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_Stauts (void) 
{
	return GET_LEDG_OUT;
}



/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Charge_ON()
* ¹¦ÄÜ: ³äµçÖ¸Ê¾µÆ ON
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Charge_ON (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Charge_OFF()
* ¹¦ÄÜ: ³äµçÖ¸Ê¾µÆ ON
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Charge_OFF (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_Charge_Trig()
* ¹¦ÄÜ: ³äµçÖ¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_Charge_Trig (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_GET_GET_Charge_LED1()
* ¹¦ÄÜ:  ×´Ì¬Ö¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GET_GET_Charge_LED1 (void) 
{
	return GET_LED_CH1_OUT;
}


/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_WIFI_Link_ON()
* ¹¦ÄÜ: wifi Á´½Ó Ö¸Ê¾µÆ ON
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_WIFI_Link_ON (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_WIFI_Link_OFF()
* ¹¦ÄÜ: wifi Á´½Ó Ö¸Ê¾µÆ OFF
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_WIFI_Link_OFF (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_WIFI_Link_Trig()
* ¹¦ÄÜ: wifi Á´½Ó Ö¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_WIFI_Link_Trig (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_GET_LED_WIFI_Link()
* ¹¦ÄÜ:  wifi ×´Ì¬Ö¸Ê¾µÆ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_WIFI_Link (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_BT_Link_ON()
* ¹¦ÄÜ: BT Á´½Ó Ö¸Ê¾µÆ ON
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_BT_Link_ON (void)
{
	SET_H_O_LED_BT;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_BT_Link_OFF()
* ¹¦ÄÜ: BT Á´½Ó Ö¸Ê¾µÆ OFF
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_BT_Link_OFF (void) 
{
	SET_L_O_LED_BT;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_LED_BT_Link_Trig()
* ¹¦ÄÜ: BT Á´½Ó Ö¸Ê¾µÆ Trig
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_LED_BT_Link_Trig (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_SYS_GET_LED_BT_Link()
* ¹¦ÄÜ:  BT ×´Ì¬Ö¸Ê¾µÆ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_BT_Link (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_GetDIPswitchStatus()
* ¹¦ÄÜ: µÃµ½²¦Âë¿ª¹Ø×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: ²¦Âë¿ª¹Ø×´Ì¬ÐèÒª×ö¶¨Òå
****************************************************************************/
unsigned int PDL_SYS_GetDIPswitchStatus (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_POWER_EN()
* ¹¦ÄÜ: ×ÜµçÔ´Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_POWER_EN (void) 
{
	SET_H_O_POWER_EN;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_POWER_DIS()
* ¹¦ÄÜ: ×ÜµçÔ´²»Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_POWER_DIS (void) 
{
	SET_L_O_POWER_EN;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_PeripheralVcc_EN()
* ¹¦ÄÜ: ÍâÎ§µçÔ´Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_PeripheralVcc_EN (void) 
{
	
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_PeripheralVcc_DIS()
* ¹¦ÄÜ: ÍâÎ§µçÔ´²»Ê¹ÄÜ		
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_PeripheralVcc_DIS (void) 
{
	
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_GetKey_POW()
* ¹¦ÄÜ: µÃµ½µçÔ´¿ª¹Ø µ±Ç°ÊäÈë×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GetKey_POW (void) 
{
	
	return GET_I_KEY_POW;
	
	
 if (TRUE == Power_Keyscan())
 {
	return 0; 
 }
	else
	{
		return 1;
	}
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_GetKey_LF()
* ¹¦ÄÜ: µÃµ½×ßÖ½¿ª¹Ø µ±Ç°ÊäÈë×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GetKey_LF (void) 
{
	return GET_I_KEY_LF;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_GetKey_SEL()
* ¹¦ÄÜ: ×Ô¼ì¿ª¹Ø µ±Ç°ÊäÈë×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GetKey_SEL (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_Get_Plus_POW()
* ¹¦ÄÜ: µÃµ½ µçÔ´°´¼ü ´ÎÊýÂö³å
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_Get_Plus_POW (void) 
{
	
	return 0;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_Get_Plus_LF()
* ¹¦ÄÜ: µÃµ½×ßÖ½°´¼ü´ÎÊýÂö³å
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_Get_Plus_LF (void)
{
	return ReadLFKeyPlus();
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_Get_Plus_SEL()
* ¹¦ÄÜ: µÃµ½×Ô¼ì°´¼ü´ÎÊýÂö³å
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_Get_Plus_SEL (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_Drive_Power_EN()
* ¹¦ÄÜ: Çý¶¯µçÔ´Êä³ö
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Drive_Power_EN (void) 
{
	SET_H_O_SWITCH;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_Drive_Power_DIS()
* ¹¦ÄÜ: Çý¶¯½ûÖ¹Êä³ö
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Drive_Power_DIS (void) 
{
	SET_L_O_SWITCH;
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_Drive_Power_Trig()
* ¹¦ÄÜ: Çý¶¯¿ØÖÆÊä³öÂö³å
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Drive_Power_Trig (void) 
{
	SET_H_O_SWITCH;
//	if(GET_SWITCH_OUT)
//	{
//		SET_L_O_SWITCH;
//	}
//	else
//	{
//		SET_H_O_SWITCH;
//	}
} 
/****************************************************************************
* Ãû³Æ: PDL_SYS_WDG_ReloadCounter()
* ¹¦ÄÜ: ¿´ÃÅ¹·¸´Î»
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_WDG_ReloadCounter (void) 
{
	WDG_ResetCounter();
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_GetHSStatus()
* ¹¦ÄÜ: µÃµ½¹ØÃÅ¿ª¹Ø×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/

unsigned int PDL_SYS_GetHSStatus (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: _GetChargeStatus()
* ¹¦ÄÜ: µÃµ½³äµç×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/

unsigned int PDL_SYS_GetChargeNCHRG (void) 
{
	return GET_I_CHARGE;
}
/****************************************************************************
* Ãû³Æ: _GetChargeStatus()
* ¹¦ÄÜ: µÃµ½³äµçÍê³É
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/

unsigned int PDL_SYS_GetChargeNSTDBY (void) 
{
	return GET_I_NSTDBY;
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_Charge_EN()
* ¹¦ÄÜ: ³äµçÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_Charge_EN (void) 
{
	
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_Charge_EN()
* ¹¦ÄÜ: ³äµç½ûÖ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
	
void PDL_SYS_Charge_DIS (void) 
{
	
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_GetCurVoltageLevel()
* ¹¦ÄÜ: µÃµ±Ç°µçÑ¹Ë÷ÒýµÈ¼¶
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GetCurVoltageLevel (void) 
{
	return 13;//GetCurrentVLevel();
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_GetCurTemperatureLevel()
* ¹¦ÄÜ: µÃµ½µ±Ç°ÎÂ¶ÈË÷ÒýµÈ¼¶
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_GetCurTemperatureLevel (void) 
{
	return GetCurrentTM();
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_SavePrinterConfig()
* ¹¦ÄÜ: ÉèÖÃ´òÓ¡»ú²ÎÊý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_SavePrinterConfig (unsigned char * pbuf,unsigned short mplen)
{
#ifdef DEBUG	//5th log
	MyPrintf("In_BeforeSAVEIn_Flash \r\n");
	Before_PrinterCOnfig();
#endif
	SaveCOnfigtoFlash(pbuf,mplen);
	
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_ReadPrinterConfig()
* ¹¦ÄÜ: ¶ÁÈ¡²ÎÊý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_ReadPrinterConfig (unsigned char * pbuf,unsigned short mplen) 
{
	
	ReadCOnfigFromFlash(pbuf,mplen);

}



/****************************************************************************
* Ãû³Æ: PDL_SYS_DelayNus()
* ¹¦ÄÜ: ¶ÁÈ¡²ÎÊý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_SYS_DelayNus(unsigned short mTimeLen)
{

	delay_us(mTimeLen);
}

/****************************************************************************
* Ãû³Æ: PDL_SYS_PaperOutDet()
* ¹¦ÄÜ: È±Ö½¼ì²â
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: Ò»°ã´òÓ¡Í·È±Ö½¼ì²â¶¼ÊÇ·´Éä¿ª¹Ø·µ»Ø¹âµçÖµ
****************************************************************************/
unsigned int PDL_SYS_PaperOutDet(void)
{

	return PDL_ADC_GetRefPhotoelectric();
}
/****************************************************************************
* Ãû³Æ: PDL_SYS_DelayNus()
* ¹¦ÄÜ: Ö½·ì¼ì²â
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_SYS_PaperGapDet(void)
{
	#ifdef PAPER_AD_COR_PH
	return PDL_ADC_GetCorPhotoelectric();
	#endif
	
	return PDL_ADC_GetRefPhotoelectric();
	
}









/*==================================================================
					
														µç»ú·½·¨

==================================================================*/
/****************************************************************************
* Ãû³Æ: PDL_MOTO_Init_Fun()
* ¹¦ÄÜ: µç»ú¹¦ÄÜ³õÊ¼»¯ 
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_MOTO_Init_Fun (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_MOTO_MotoDisable()
* ¹¦ÄÜ: ¹Øµç»úÊä³ö 
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_MOTO_MotoDisable (void) 
{
	ClearMoto();
}

/****************************************************************************
* Ãû³Æ: PDL_MOTO_SetMotoOutputPWM()
* ¹¦ÄÜ: PWMµç»úÊä³ö 
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_MOTO_SetMotoOutputPWM (unsigned short mMOtoIndex,unsigned short mPwmValue) 
{
	SetMotoPWM(mMOtoIndex,mPwmValue);
}
/****************************************************************************
* Ãû³Æ: PDL_MOTO_SetMotoOutputIO()
* ¹¦ÄÜ: IOµç»úÊä³ö
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_MOTO_SetMotoOutputIO (unsigned short mMOtoIndex) 
{
	SetMotoPWM_A(mMOtoIndex);
}



/****************************************************************************
* Ãû³Æ: PDL_MOTO_SetMotoOutputIO()
* ¹¦ÄÜ: /µç»ú·´×ª
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_MOTO_MotoRun_FX (unsigned short * p_g_MotoAll,unsigned short mRunStep)
{
		MOTORUN_FX(p_g_MotoAll,mRunStep);
}

/****************************************************************************
* Ãû³Æ: PDL_MOTO_SetMotoOutputIO()
* ¹¦ÄÜ: µç»úÕý×ª
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_MOTO_MotoRun_RW(unsigned short * p_g_MotoAll,unsigned short mRunStep)
{
	MOTORUN(p_g_MotoAll,mRunStep);
}












/*==================================================================
												²¢¿Ú·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: PDL_PARAL_Init_Fun()
* ¹¦ÄÜ: ²¢¿Ú¹¦ÄÜÄ£¿é³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_Init_Fun (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_SetBusy()
* ¹¦ÄÜ: ²¢¿Ú ÖÃÃ¦
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_SetBusy (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_ClearBusy()
* ¹¦ÄÜ: ²¢¿Ú ¿ÕÏÐ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_ClearBusy (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_SetACK()
* ¹¦ÄÜ: ²¢¿ÚACK À­¸ß
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_SetACK (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_ClearACK()
* ¹¦ÄÜ: ²¢¿ÚACK ÇåÁã
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_ClearACK (void) 
{


}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_SetPE()
* ¹¦ÄÜ: ²¢¿ÚÈ±Ö½ ÖÃÎ»
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_SetPE (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_ClearPE()
* ¹¦ÄÜ: ²¢¿ÚÈ±Ö½ ÇåÁã
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_ClearPE (void) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_ReadChar()
* ¹¦ÄÜ: ¶ÁÈ¡¶Ë¿ÚÒ»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
unsigned char PDL_PARAL_ReadChar (void) 
{
	unsigned char mDat;
	mDat = mDat;
	return mDat;
}
/****************************************************************************
* Ãû³Æ: PDL_PARAL_EXTInterruptStatus()
* ¹¦ÄÜ: ÅÐ¶ÏÊÇ·ñ·¢ÉúÖÐ¶Ï
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: ÊÇ·ñ²úÉúÓÐÐ§½ÓÊÕÖÐ¶Ï£¬ÓÐÖÐ¶Ï·¢Éú£¬·µ»ØÖÐ¶Ï×´Ì¬£¬²¢ÇåµôÖÐ¶Ï
****************************************************************************/
unsigned short PDL_PARAL_EXTInterruptStatus (void) 
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}

/****************************************************************************
* Ãû³Æ: PDL_PARAL_EXTInterruptIRQHandler()
* ¹¦ÄÜ: ÖÐ¶Ï»Øµ÷º¯Êý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_PARAL_EXTInterruptIRQHandler (void) 
{


}


/*==================================================================
											TTL´®¿Ú·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: PDL_TTL_Init_Fun (unsigned short mSerPar) 
* ¹¦ÄÜ: TTL´®¿Ú³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÎÞ
* ËµÃ÷: 
****************************************************************************/
void PDL_TTL_Init_Fun (unsigned short mSerPar) 
{

}
/****************************************************************************
* Ãû³Æ: PDL_TTL_GetBusy (unsigned short mSerPar) 
* ¹¦ÄÜ: ·µ»ØÃ¦ÐÅºÅ×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ·µ»ØÃ¦ÐÅºÅ×´Ì¬
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_TTL_GetBusy (void) 
{

	return 1;
}
/****************************************************************************
* Ãû³Æ: PDL_TTL_SetBusy (void) 
* ¹¦ÄÜ: ÖÃÃ¦
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_TTL_SetBusy (void) 
{
	
}
/****************************************************************************
* Ãû³Æ: PDL_TTL_ClearBusy (void) 
* ¹¦ÄÜ: Çå³ýÃ¦ÐÅºÅ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_TTL_ClearBusy (void) 
{
	
}

/****************************************************************************
* Ãû³Æ: void PDL_TTL_WriteChar (unsigned char mSdat)
* ¹¦ÄÜ: Ð´Ò»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_TTL_WriteChar (unsigned char mSdat) 
{
	
}
/****************************************************************************
* Ãû³Æ: void PDL_TTL_SendChar (unsigned char mSdat)
* ¹¦ÄÜ: ·¢ËÍÒ»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_TTL_SendChar (unsigned char mSdat) 
{
	
}
/****************************************************************************
* Ãû³Æ: void PDL_TTL_SendBuf (unsigned char mSdat)
* ¹¦ÄÜ: ·¢ËÍ»º³åÇø
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/

void PDL_TTL_SendBuf(unsigned char *mSBuf,unsigned short mLength)
{

}
/****************************************************************************
* Ãû³Æ: unsigned char PDL_TTL_ReceivedChar (void) 
* ¹¦ÄÜ: TµÃµ½Ò»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: Ò»¸ö×Ö½ÚÊý¾Ý
* ËµÃ÷: 
****************************************************************************/
unsigned char PDL_TTL_ReceivedChar (void) 
{
	return 	0;
}
/****************************************************************************
* Ãû³Æ:  unsigned int PDL_TTL_RxInterruptStatus (void) 
* ¹¦ÄÜ: ÊÇ·ñ²úÉúÓÐÐ§½ÓÊÕÖÐ¶Ï
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÖÐ¶Ï×´Ì¬
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_TTL_RxInterruptStatus (void) 
{
	return 0;
}

/****************************************************************************
* Ãû³Æ:  unsigned int PDL_TTL_IsRXFIFONotEmpty (void) 
* ¹¦ÄÜ: Êý¾ÝÊÇ·ñ¶ÁÍê
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÖÐ¶Ï×´Ì¬
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_TTL_IsRXFIFONotEmpty (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: void PDL_TTL_RxInterruptIRQHandler (void) 
* ¹¦ÄÜ: ½ÓÊÕÖÐ¶Ï»Øµ÷º¯Êý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_TTL_RxInterruptIRQHandler (void) 
{

}
/*==================================================================
											RS232´®¿Ú·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: void PDL_RS232_Init_Fun (unsigned short mSerPar) 
* ¹¦ÄÜ: RS232´®¿Ú³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_RS232_Init_Fun (unsigned short mSerPar) 
{
	
		
}
/****************************************************************************
* Ãû³Æ: unsigned int PDL_RS232_GetBusy (void)
* ¹¦ÄÜ: µÃµ½Ã¦ÐÅºÅ×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ
* ³ö¿Ú²ÎÊý: ·µ»ØÃ¦ÐÅºÅ×´Ì¬
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_RS232_GetBusy (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: void PDL_RS232_SetBusy (void)
* ¹¦ÄÜ: ÖÃÃ¦
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_RS232_SetBusy (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_RS232_ClearBusy (void) 
* ¹¦ÄÜ: ¿ÕÏÐ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_RS232_ClearBusy (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_TTL_WriteChar (unsigned char mSdat)
* ¹¦ÄÜ: Ð´Ò»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_RS232_WriteChar (unsigned char mSdat) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_RS232_SendChar (unsigned char mSdat)
* ¹¦ÄÜ: ·¢ËÍÒ»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_RS232_SendChar (unsigned char mSdat) 
{
	
	
}
/****************************************************************************
* Ãû³Æ: void PDL_RS232_SendBuf (unsigned char mSdat)
* ¹¦ÄÜ: ·¢ËÍ»º³åÇø
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/

void PDL_RS232_SendBuf(unsigned char *mSBuf,unsigned short mLength)
{

}

/****************************************************************************
* Ãû³Æ: unsigned char PDL_RS232_ReceivedChar (void)
* ¹¦ÄÜ: µÃµ½Ò»¸ö×Ö½ÚÊý¾Ý	
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
unsigned char PDL_RS232_ReceivedChar (void) 
{
	return UART_ReceiveData(UART1);
}
/****************************************************************************
* Ãû³Æ: unsigned int PDL_RS232_RxInterruptStatus (void)
* ¹¦ÄÜ: ÊÇ·ñ²úÉúÓÐÐ§½ÓÊÕÖÐ¶Ï
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÖÐ¶Ï×´Ì¬
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_RS232_RxInterruptStatus (void) 
{
	return UART_GetITIdentity(UART1) & UART_IT_RX;
}
/****************************************************************************
* Ãû³Æ:  unsigned int PDL_TTL_IsRXFIFONotEmpty (void) 
* ¹¦ÄÜ: Êý¾ÝÊÇ·ñ¶ÁÍê
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ÖÐ¶Ï×´Ì¬
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_RS232_IsRXFIFONotEmpty (void) 
{
	return UART_IsRXFIFONotEmpty(UART1);
}

/****************************************************************************
* Ãû³Æ: void PDL_RS232_RxInterruptIRQHandler (void) 
* ¹¦ÄÜ: ½ÓÊÕÖÐ¶Ï»Øµ÷º¯Êý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_RS232_RxInterruptIRQHandler (void) 
{

}	
/*==================================================================
													À¶ÑÀ·½·¨
==================================================================*/

/****************************************************************************
* Ãû³Æ: void PDL_BT_Init_Fun (unsigned short mSerPar) 
* ¹¦ÄÜ: À¶ÑÀ
* Èë¿Ú²ÎÊý: ÉèÖÃ²¨ÌØÂÊ²ÎÊý

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_BT_Init_Fun (unsigned short mSerPar) 
{
	#ifdef DEBUG_CODE_L1
			 MyPrintf("*2-mSP=%s\r\n",mSerPar);
	#endif
	BTSysInit();
} 
/****************************************************************************
* Ãû³Æ: void PDL_BT_SetBTName (unsigned char* mNameBuf)
* ¹¦ÄÜ: À¶ÑÀ
* Èë¿Ú²ÎÊý: ÉèÖÃ²¨ÌØÂÊ²ÎÊý

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_BT_SetBTName (unsigned char* mNameBuf)
{
	SetBTName(mNameBuf);
} 

/****************************************************************************
* Ãû³Æ: void PDL_BT_SetBTName (unsigned char* mNameBuf)
* ¹¦ÄÜ: À¶ÑÀ
* Èë¿Ú²ÎÊý: ÉèÖÃ²¨ÌØÂÊ²ÎÊý

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_BT_SetBTKEY (unsigned char* mNameBuf)
{
	SetBT_KEY(mNameBuf);
} 

/****************************************************************************
* Ãû³Æ: unsigned int PDL_BT_GetConnect (void) 
* ¹¦ÄÜ: µÃµ½À¶ÑÀÁ¬½Ó×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ·µ»ØÀ¶ÑÀµÄÁ´½Ó×´Ì¬
* ËµÃ÷: 
****************************************************************************/	
extern unsigned short g_Bt_Connect;


unsigned int PDL_BT_GetConnect (void) 
{
	return g_Bt_Connect;
}
/****************************************************************************
* Ãû³Æ: unsigned int PDL_BT_GetBusy (void) 
* ¹¦ÄÜ: µÃµ½Ã¦ÐÅºÅÊä³ö×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_BT_GetBusy (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: void PDL_BT_SetBusy (void)
* ¹¦ÄÜ: ÖÃÃ¦
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_BT_SetBusy (void)
{

}
/****************************************************************************
* Ãû³Æ: void PDL_BT_ClearBusy (void) 
* ¹¦ÄÜ: ¿ÕÏÐ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_BT_ClearBusy (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_BT_WriteChar (unsigned char mSdat)
* ¹¦ÄÜ: Ð´Ò»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_BT_WriteChar (unsigned char mSdat) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_BT_SendChar (unsigned char mSdat)
* ¹¦ÄÜ: ·¢ËÍÒ»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_BT_SendChar (unsigned char mSdat) 
{
	
}
/****************************************************************************
* Ãû³Æ: unsigned char PDL_BT_ReceivedChar (void)
* ¹¦ÄÜ: ½ÓÊÕÒ»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
unsigned char PDL_BT_ReceivedChar (void) 
{

}

/****************************************************************************
* Ãû³Æ: unsigned int PDL_BT_RxInterruptStatus (void)
* ¹¦ÄÜ: ÊÇ·ñ²úÉúÓÐÐ§½ÓÊÕÖÐ¶Ï
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_BT_RxInterruptStatus (void) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: void PDL_BT_RxInterruptIRQHandler(void)
* ¹¦ÄÜ: ÖÐ¶Ï´¦Àíº¯Êý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: ÔÚÖ÷³ÌÐòÖÐÐèÒªÖØÐÂ¶¨Ïò
****************************************************************************/	
void PDL_BT_RxInterruptIRQHandler(void)
{
	
}

/****************************************************************************
* Ãû³Æ: void PDL_BT_ReceiveNBytes (void)
* ¹¦ÄÜ: ½ÓÊÕN×Ö½ÚÊý¾Ýµ½´òÓ¡»ú»º³åÇø
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: »º³åÇø²»Âú·µ»Ø0 »º³åÇø½«Âú·µ»Ø1
****************************************************************************/	
unsigned short PDL_BT_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) 
{

	return 0;
}

/****************************************************************************
* Ãû³Æ: void PDL_BT_ReturnNBytes (void)
* ¹¦ÄÜ: ·µ»Øn×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: »º³åÇø²»Âú·µ»Ø0 »º³åÇø½«Âú·µ»Ø1
****************************************************************************/	
void PDL_BT_ReturnNBytes (unsigned char *dataBuffer,unsigned short len) 
{

	PrintBle_SPP_Send(dataBuffer,len);
}

/****************************************************************************
* Ãû³Æ: void PDL_BT_ReturnNBytes (void)
* ¹¦ÄÜ: ·µ»Øn×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: »º³åÇø²»Âú·µ»Ø0 »º³åÇø½«Âú·µ»Ø1
****************************************************************************/	
extern unsigned short g_ConnectFlag;
void PDL_BT_DisConnect (void) 
{
	if(g_ConnectFlag == 1)
	{
		BT_BtDisconnect();
	}
	if(g_ConnectFlag == 2)
	{
		BT_BleDisconnect();
	}
	
}

/*==================================================================
												WIFI·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: void PDL_WIFI_Init_Fun (unsigned short mSerPar) 
* ¹¦ÄÜ: wifiÍ¨Ñ¶Ä£¿é³õÊ¼»¯
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_WIFI_Init_Fun (unsigned short mSerPar) 
{
	
} 
/****************************************************************************
* Ãû³Æ: unsigned int PDL_WIFI_GetBusy (void) 
* ¹¦ÄÜ: µÃµ½Ã¦ÐÅºÅÊä³ö×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
unsigned int PDL_WIFI_GetBusy (void) 
{
	unsigned int mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* Ãû³Æ: void PDL_WIFI_SetBusy (void)
* ¹¦ÄÜ: ÖÃÃ¦
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_WIFI_SetBusy (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_WIFI_ClearBusy (void)
* ¹¦ÄÜ: ¿ÕÏÐ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_WIFI_ClearBusy (void) 
{

}

/****************************************************************************
* Ãû³Æ: void PDL_WIFI_SetRest (void)
* ¹¦ÄÜ: ¸´Î»ÖÃ¸ß
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_WIFI_SetRest (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_WIFI_ClearRest (void)
* ¹¦ÄÜ: ¸´Î»ÇåÁã
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_WIFI_ClearRest (void) 
{

}
/****************************************************************************
* Ãû³Æ: unsigned int PDL_WIFI_GetLink (void) 
* ¹¦ÄÜ: µÃµ½wifiÁ¬½Ó×´Ì¬
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned int PDL_WIFI_GetLink (void) 
{
	unsigned int mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* Ãû³Æ: void PDL_WIFI_WriteChar (unsigned char mSdat)
* ¹¦ÄÜ: Ð´Ò»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/
void PDL_WIFI_WriteChar (unsigned char mSdat) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_WIFI_SendChar (unsigned char mSdat)
* ¹¦ÄÜ: ·¢ËÍÒ»¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_WIFI_SendChar (unsigned char mSdat) 
{

}
/****************************************************************************
* Ãû³Æ: unsigned char PDL_WIFI_ReceivedChar (void)
* ¹¦ÄÜ: µÃµ½Ò»¸ö×Ö½ÚÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned char PDL_WIFI_ReceivedChar (void) 
{
	unsigned char mDat;
	mDat = mDat;
	return mDat;
}
/****************************************************************************
* Ãû³Æ: unsigned int PDL_WIFI_RxInterruptStatus (void)
* ¹¦ÄÜ: ÊÇ·ñ²úÉúÓÐÐ§½ÓÊÕÖÐ¶Ï
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned int PDL_WIFI_RxInterruptStatus (void) 
{
	unsigned int mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* Ãû³Æ: void PDL_WIFI_RxInterruptIRQHandler(void)
* ¹¦ÄÜ: ½ÓÊÕÖÐ¶Ï
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	

void PDL_WIFI_RxInterruptIRQHandler(void)
{
	
}
/*==================================================================
												ADC·½·¨

//			printf("AD4:%d\r\n",m_au16Adc1SaValue[4]);
//			printf("AD6:%d\r\n",m_au16Adc1SaValue[6]);
//			printf("AD8:%d\r\n",m_au16Adc1SaValue[8]);
//			printf("AD9:%d\r\n",m_au16Adc1SaValue[9]);
==================================================================*/
/****************************************************************************
* Ãû³Æ: void PDL_ADC_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯ADC Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_ADC_Init_Fun (void) 
{
	
}
/****************************************************************************
* Ãû³Æ: void PDL_ADC_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯ADC Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_ADC_HVIN_Init_Fun (void) 
{
	HVIN_ADC_Configuration();
}
/****************************************************************************
* Ãû³Æ: void PDL_ADC_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯ADC Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_ADC_GPIO_Init_Fun (unsigned short num) 
{
	GPIO_ADC6_Configuration();
}

/****************************************************************************
* Ãû³Æ: unsigned short PDL_ADC_GetDriveVoltage (void)
* ¹¦ÄÜ: µÃµ½Çý¶¯µçÑ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_ADC_GetDriveVoltage (void) 
{
	return ADC_Quick_GetVoltage(ADC_CHANNEL_0,ADC_HVIN);
}
/****************************************************************************
* Ãû³Æ: unsigned short PDL_ADC_GetRefPhotoelectric (void) 
* ¹¦ÄÜ: ·´Éä¹âµçÖµ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_ADC_GetRefPhotoelectric (void) 
{
	if(GET_I_LPS)
	{
		return 1200;
	}
	else
	{
		return 0;
	}

}
/****************************************************************************
* Ãû³Æ: unsigned short PDL_ADC_GetCorPhotoelectric (void)
* ¹¦ÄÜ: ¶ÔÉä¹âµçÖµ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_ADC_GetCorPhotoelectric (void)
{
	if(GET_I_LPS)
	{
		return 1200;
	}
	else
	{
		return 0;
	}
}
/****************************************************************************
* Ãû³Æ: unsigned short PDL_ADC_GetPTemperature (void)
* ¹¦ÄÜ: µÃµ½´òÓ¡Í·ÎÂ¶È
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_ADC_GetPTemperature (void)
{
	return ADC_Quick_GetVoltage(ADC_CHANNEL_6,ADC_GPIO);
}




/*==================================================================
										¼ÓÈÈÆ¬¿ØÖÆ·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: void PDL_SDTH_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯´òÓ¡Í·Êý¾Ý·¢ËÍ Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SDTH_Init_Fun (void) 
{
	SPIPrinter_init();
}
/****************************************************************************
* Ãû³Æ: PDL_SDTH_SendToHead_u16
* ¹¦ÄÜ: ·¢ËÍÊý¾Ýµ½´òÓ¡Í·£¬·¢ËÍ´¦ÓÚ16bitÄ£Ê½
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ·µ»ØÊý¾Ý1µÄ¸öÊý
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_SDTH_SendToHead_u16 (unsigned short* mSDBuffer,unsigned short mLen) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: PDL_SDTH_SendToHead_u32
* ¹¦ÄÜ: ·¢ËÍÊý¾Ýµ½´òÓ¡Í·£¬·¢ËÍ´¦ÓÚ32bitÄ£Ê½
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ·µ»ØÊý¾Ý1µÄ¸öÊý
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_SDTH_SendToHead_u32 (unsigned int* mSDBuffer,unsigned short mLen)
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* Ãû³Æ: PDL_SDTH_DMA_SendToHead_u16
* ¹¦ÄÜ: DMA·¢ËÍÊý¾Ýµ½´òÓ¡Í·£¬·¢ËÍ´¦ÓÚ16bitÄ£Ê½
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ·µ»ØÊý¾Ý1µÄ¸öÊý
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_SDTH_DMA_SendToHead_u16 (unsigned short* mSDBuffer,unsigned short mLen)
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* Ãû³Æ: PDL_SDTH_SendToHead_u32
* ¹¦ÄÜ: DMA·¢ËÍÊý¾Ýµ½´òÓ¡Í·£¬·¢ËÍ´¦ÓÚ32bitÄ£Ê½
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ·µ»ØÊý¾Ý1µÄ¸öÊý
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_SDTH_DMA_SendToHead_u32 (unsigned int* mSDBuffer,unsigned short mLen)
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* Ãû³Æ: unsigned short PDL_SDTH_IS_Send_Empty (void) 
* ¹¦ÄÜ: ·¢ËÍÊÇ·ñ¿Õ£¬ÓÃÓÚÅÐ¶ÏÊý¾ÝÊÇ·ñ·¢ËÍÍê³É
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: ·Ç0±íÊ¾·¢ËÍÍê³É
****************************************************************************/	
unsigned short PDL_SDTH_IS_Send_Empty (void) 
{
	return (DMA_STATUS(SPI0) & 1);
}




/****************************************************************************
* Ãû³Æ: PDL_SDTH_DMA_SendToHead_u8
* ¹¦ÄÜ: DMA·¢ËÍÊý¾Ýµ½´òÓ¡Í·£¬·¢ËÍ´¦ÓÚ32bitÄ£Ê½
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: ·µ»ØÊý¾Ý1µÄ¸öÊý
* ËµÃ÷: 
****************************************************************************/	
void PDL_SDTH_DMA_SendToHead_u8(unsigned char* mSDBuffer,unsigned short mLen)
{
	SPI_SendBuff_OR(SPI0,mSDBuffer,mLen);
}





/*==================================================================
											RFID·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: void PDL_RFID_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯RFID Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_RFID_Init_Fun (void) 
{
	#ifdef RFID_FUN_EN
	RFID_IO_Config();
	#endif
}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_VCC_EN (void)
* ¹¦ÄÜ: µçÔ´Ñ¡Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: ´ò¿ªrfidÄ£¿éµÄµçÔ´
****************************************************************************/	
void PDL_RFID_VCC_EN (void) 
{
	#ifdef RFID_FUN_EN
	#endif
}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_VCC_DIS (void)
* ¹¦ÄÜ: µçÔ´²»Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: ¹Ø±ÕrfidÄ£¿éµçÔ´
****************************************************************************/	
void PDL_RFID_VCC_DIS (void) 
{
	#ifdef RFID_FUN_EN
	#endif
}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_CS_EN (void)
* ¹¦ÄÜ: Æ¬Ñ¡Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_RFID_CS_EN (void) 
{
	#ifdef RFID_FUN_EN
	SET_L_O_RFID_CS;
	#endif
}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_CS_DIS (void)
* ¹¦ÄÜ: Æ¬Ñ¡²»Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_RFID_CS_DIS (void) 
{
	#ifdef RFID_FUN_EN
	SET_H_O_RFID_CS;
	#endif
}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_SetRest (void)
* ¹¦ÄÜ: ¸´Î» ÖÃÎ»
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
***************************************************************************/	
void PDL_RFID_SetRest (void) 
{
	#ifdef RFID_FUN_EN
	SET_H_O_RFID_RST;
	#endif
}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_ClearRest (void)
* ¹¦ÄÜ: ¸´Î»ÇåÁã
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_RFID_ClearRest (void) 
{
	#ifdef RFID_FUN_EN
	SET_L_O_RFID_RST;
	#endif
}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_WriteByte (void)
* ¹¦ÄÜ: Ð´ÈëÒ»¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned char PDL_RFID_WriteByte (unsigned char mRdat) 
{
	#ifdef RFID_FUN_EN
	unsigned char dat;
	
	__SETPRIMASK();
	dat =  RFID_SPI_SendByte(mRdat);
	__RESETPRIMASK();
	
	return dat;
	#endif
	return 0;

}
/****************************************************************************
* Ãû³Æ: void PDL_RFID_ReadByte (void)
* ¹¦ÄÜ: ¶ÁÈëÒ»¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned char PDL_RFID_ReadByte (void) 
{
	#ifdef RFID_FUN_EN
	unsigned char dat;
	
	__SETPRIMASK();
	dat =  RFID_SPI_SendByte(0xFF);
	__RESETPRIMASK();
	
	return dat;	
	#endif
	return 0;
}
/*==================================================================
											ÒÔÌ«Íø·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: void PDL_NET_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯´òÓ¡Í·Êý¾Ý·¢ËÍ Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_NET_Init_Fun (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_NET_Init_Fun (void)
* ¹¦ÄÜ: Æ¬Ñ¡Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/		
void PDL_NET_CS_EN (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_NET_Init_Fun (void)
* ¹¦ÄÜ: Æ¬Ñ¡²»Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_NET_CS_DIS (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_NET_SetRest (void)
* ¹¦ÄÜ: ¸´Î»ÖÃÎ»
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_NET_SetRest (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_NET_ClearRest (void)
* ¹¦ÄÜ: ¸´Î»ÇåÁã
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_NET_ClearRest (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_NET_WriteByte (void)
* ¹¦ÄÜ: Ð´ÈëÒ»¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned char PDL_NET_WriteByte (unsigned char mRdat) 
{
	return mRdat;
}
/****************************************************************************
* Ãû³Æ: void PDL_NET_ReadByte (void)
* ¹¦ÄÜ: ¶ÁÈëÒ»¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned char PDL_NET_ReadByte (void) 
{
	unsigned char mRdat;
	mRdat = mRdat;
	
	return mRdat;
}
/*==================================================================
										×Ö¿âÏµÍ³·½·¨
==================================================================*/
/****************************************************************************
* Ãû³Æ: void PDL_SPI_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯´òÓ¡Í·Êý¾Ý·¢ËÍ Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_Init_Fun (void) 
{
		SPI_Configuration();
}
/****************************************************************************
* Ãû³Æ: void PDL_SPI_CS_EN (void)
* ¹¦ÄÜ: Æ¬Ñ¡Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_CS_EN (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_SPI_CS_DIS (void)
* ¹¦ÄÜ: Æ¬Ñ¡²»Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_CS_DIS (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_SPI_CS_E1_EN (void)
* ¹¦ÄÜ: Æ¬1Ñ¡Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_CS_E1_EN (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_SPI_CS_E1_DIS (void)
* ¹¦ÄÜ: Æ¬Ñ¡1²»Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_CS_E1_DIS (void) 
{

}

/****************************************************************************
* Ãû³Æ: void PDL_SPI_SendDat_u32 (void)
* ¹¦ÄÜ: ·¢ËÍ²¢·µ»ØÒ»¸öint
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned int PDL_SPI_SendDat_u32 (unsigned int mSdat) 
{
	return mSdat;
}
/****************************************************************************
* Ãû³Æ: void PDL_NET_ReadByte (void)
* ¹¦ÄÜ: ·¢ËÍ²¢·µ»ØÒ»¸öshort
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_SPI_SendDat_u16 (unsigned short mSdat) 
{
	return mSdat;
}
/****************************************************************************
* Ãû³Æ: void PDL_NET_ReadByte (void)
* ¹¦ÄÜ: ·¢ËÍ²¢·µ»ØÒ»¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned char PDL_SPI_SendDat_u8 (unsigned char mSdat) 
{
	return 0;
}
/****************************************************************************
* Ãû³Æ: void PDL_SPI_SendData (void)
* ¹¦ÄÜ: ·¢ËÍÒ»¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_SendData (unsigned char data) 
{
	
	SPI_SendData(SPI1,data);
}


/****************************************************************************
* Ãû³Æ: void PDL_SPI_SendBuff (void)
* ¹¦ÄÜ: ·¢ËÍn¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_SendBuff(unsigned char *buff, int len)
{
	SPI_SendBuff(SPI1,buff,len);
}
/****************************************************************************
* Ãû³Æ: void PDL_NET_ReadByte (void)
* ¹¦ÄÜ: ·¢ËÍ²¢·µ»Øn¸ö×Ö½Ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SPI_SendAndReceiveData( unsigned char *TxBuff, unsigned short TxLen, unsigned char *RxBuff, unsigned short RxLen)
{
	SPI_SendAndReceiveData(SPI1,TxBuff,TxLen,RxBuff,RxLen);
}











/*==================================================================
													USB·½·¨
==================================================================*/
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Deletion
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Exclude unused USB data setup and receive callbacks in guided EMS.
 * 2. Keep USB power and physical detection implementations available.
 * 3. Preserve each original definition in non-guided firmware.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
/****************************************************************************
* Ãû³Æ: void PDL_USB_Init_Fun (void)
* ¹¦ÄÜ: ³õÊ¼»¯USB Ä£¿é¹¦ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ
* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_USB_Init_Fun (void) 
{
	usb_main();
}
#endif
/****************************************************************************
* Ãû³Æ: void PDL_USB_POWER_EN (void)
* ¹¦ÄÜ: µçÔ´Ê¹ÄÜOTG HOST
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: ÓÃÓÚ¸øÍâÉèÊä³öµçÁ÷
****************************************************************************/	
void PDL_USB_POWER_EN (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_USB_POWER_DIS (void)
* ¹¦ÄÜ: OTG HOSTµçÔ´²»Ê¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_USB_POWER_DIS (void) 
{

}
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Deletion
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Exclude unused USB data setup and receive callbacks in guided EMS.
 * 2. Keep USB power and physical detection implementations available.
 * 3. Preserve each original definition in non-guided firmware.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
/****************************************************************************
* Ãû³Æ: void PDL_USB_Connect (void)
* ¹¦ÄÜ: Á¬½ÓÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_USB_Connect (void) 
{

}
/****************************************************************************
* Ãû³Æ: void PDL_USB_DisConnect (void)
* ¹¦ÄÜ: ²»Á¬½Ó
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_USB_DisConnect (void) 
{

}
#endif
/****************************************************************************
* Ãû³Æ: void PDL_USB_GetUSBDet (void)
* ¹¦ÄÜ: ÅÐ¶ÏusbÊÇ·ñ²åÈë£¬ÊÇ·ñÁ¬½Ó
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
unsigned short PDL_USB_GetUSBDet (void) 
{
	if(GET_I_USB_DET)
	{
		return 0;
	}
	return 1;
}
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Deletion
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Exclude unused USB data setup and receive callbacks in guided EMS.
 * 2. Keep USB power and physical detection implementations available.
 * 3. Preserve each original definition in non-guided firmware.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
/****************************************************************************
* Ãû³Æ: void PDL_USB_ReceiveNBytes (void)
* ¹¦ÄÜ: ½ÓÊÕN×Ö½ÚÊý¾Ýµ½´òÓ¡»ú»º³åÇø
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: »º³åÇø²»Âú·µ»Ø0 »º³åÇø½«Âú·µ»Ø1
****************************************************************************/	
unsigned short PDL_USB_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) 
{

	return 0;
}

/****************************************************************************
* Ãû³Æ: void PDL_USB_ReturnNBytes (void)
* ¹¦ÄÜ: ·µ»ØN×Ö½ÚÊý¾Ýµ½Ö÷»ú
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: »º³åÇø²»Âú·µ»Ø0 »º³åÇø½«Âú·µ»Ø1
****************************************************************************/	
unsigned short PDL_USB_ReturnNBytes (unsigned char *dataBuffer,unsigned short len) 
{
	return 0;
}

/****************************************************************************
* Ãû³Æ: void PDL_USB_ReceiveEPValid (void)
* ¹¦ÄÜ: /½ÓÊÕ¶ËµãÓÐÐ§ÓÃÓÚÊ¹ÄÜ¼ÌÐø½ÓÊÕÊý¾Ý
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
extern unsigned short g_big_buffer_have_space;
void PDL_USB_ReceiveEPValid (void) 
{
	g_big_buffer_have_space = 0;
}
/****************************************************************************
* Ãû³Æ: void PDL_USB_Judge_EN_EPValid (void)
* ¹¦ÄÜ: ÓÃÓÚÓÐÐ§Ê¹ÄÜ£¬ÄÚ²¿ÅÐ¶ÏÁ÷¿Ø±êÖ¾
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: ÔÚÊý¾Ý»º³åÇøÐ¡ÓÚÔ¤¾¯Öµµ÷ÓÃ,Èç¹ûÓÐ±êÖ¾£¬ÔòÊ¹ÄÜ£¬²¢Çå³ý±êÖ¾
****************************************************************************/	
void PDL_USB_Judge_EN_EPValid (void) 
{
	g_big_buffer_have_space = 0;
}
#endif


/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_Init_Fun (void)
* ¹¦ÄÜ: ·þÎñÐÔÖÐ¶Ï³õÊ¼»¯£¬»ù±¾¾ÍÊÇ¶¨Ê±Æ÷
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_Init_Fun (void)
{
	
	TIMER3_Configuration();
}

/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_A_EN (void)
* ¹¦ÄÜ: ÖÐ¶ÏÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_A_EN (unsigned short TimeCouValue)
{
	EnableTimer(TIM3,TimeCouValue);
}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_A_DIS (void)
* ¹¦ÄÜ: ÖÐ¶Ï ½ûÖ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_A_DIS (void)
{
		DisableTimer(TIM3);
}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_A_Handler (void)
* ¹¦ÄÜ: ·þÎñÖÐ¶ÏA´¦Àí
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_A_Handler  (void)
{
	
}


/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_B_EN (void)
* ¹¦ÄÜ: ÖÐ¶ÏÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_B_EN (unsigned short TimeCouValue)
{
		
}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_B_DIS (void)
* ¹¦ÄÜ: ÖÐ¶Ï ½ûÖ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_B_DIS (void)
{

}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_B_Handler (void)
* ¹¦ÄÜ: ·þÎñÖÐ¶ÏA´¦Àí
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_B_Handler  (void)
{
	
}


/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_C_EN (void)
* ¹¦ÄÜ: ÖÐ¶ÏÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_C_EN (unsigned short TimeCouValue)
{
		
}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_C_DIS (void)
* ¹¦ÄÜ: ÖÐ¶Ï ½ûÖ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_C_DIS (void)
{

}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_C_Handler (void)
* ¹¦ÄÜ: ·þÎñÖÐ¶ÏA´¦Àí
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_C_Handler  (void)
{
	
}


/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_D_EN (void)
* ¹¦ÄÜ: ÖÐ¶ÏÊ¹ÄÜ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_D_EN (unsigned short TimeCouValue)
{
		
}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_D_DIS (void)
* ¹¦ÄÜ: ÖÐ¶Ï ½ûÖ¹
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_D_DIS (void)
{

}
/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_ServiceIRQ_D_Handler (void)
* ¹¦ÄÜ: ·þÎñÖÐ¶ÏA´¦Àí
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_D_Handler  (void)
{
	
}

/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_PrinterIdle (void)
* ¹¦ÄÜ: ´òÓ¡»ú¿ÕÏÐ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_PrinterIdle  (void)
{

}

/****************************************************************************
* Ãû³Æ: void PDL_SERVICE_PrinterBusy (void)
* ¹¦ÄÜ: ´òÓ¡»úÃ¦Âµ
* Èë¿Ú²ÎÊý: ÎÞ

* ³ö¿Ú²ÎÊý: 
* ËµÃ÷: 
****************************************************************************/	
void PDL_SERVICE_PrinterBusy  (void)
{

}



