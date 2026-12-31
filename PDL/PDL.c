/* ******************************************************************************
��ӡ�������㣬��Ҫ�����νӴ�ӡ��Ӧ�ò���оƬӲ��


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
 * Author       : Mukesh Jat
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
 * Author       : Mukesh Jat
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
 * Author       : Mukesh Jat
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
 * Author       : Mukesh Jat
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
 * Author       : Mukesh Jat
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
 * ��������RAMAIC_EndISR()
 * ��  �ܣ���תһ����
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
 * ��������CalintCount()
 * ��  �ܣ�����һ������1�ĸ���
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
 * ��������Transpose32()
 * ��  �ܣ���ת32X32λ��ͼ��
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
 * ��������Transpose16()
 * ��  �ܣ���ת16X16λ��ͼ��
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
 * ��������Transpose16()
 * ��  �ܣ���ת64X64λ��ͼ��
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
//===============ϵͳ��ʱ���ж�==============================================
//extern uint16_t m_au16Adc1SaValue[ADC1_CH_COUNT];
void Pro_SysTick_IrqHandler(void)
{
	//���ÿͻ��˶�ʱ�������ж�
	PRINTER_PDL.SYS._SystemSysTickIRQHandler();
/*
 * Change Annotation
 * Author       : Mukesh Jat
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

//==============��ӡ���к����ж�==============================================
void PrintRun_IrqHandler(void)
{
	//���ÿͻ��˶�ʱ�������ж�
	PRINTER_PDL.SYS._SystemPrintIRQ_DIS();
	PRINTER_PDL.SYS._SystemPrintIRQHandler();
}
//==============����һ�д�ӡ�����ж�==============================================
void Pro_LineData_IrqHandler(void)
{
	//���ÿͻ��˶�ʱ�������ж�
	PRINTER_PDL.SYS._SystemPrintLineDat_DIS();
	PRINTER_PDL.SYS._SystemPrintLineDatIRQHandler();
}
//=============USB�жϴ����е���=����USB����=======================================
/*
 * Change Annotation
 * Author       : Mukesh Jat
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


//=============USB�жϴ����е���=����USB����=======================================
unsigned short BT_IRQ_ReceiveNBytes(unsigned char *mbuff,unsigned short mlen)
{
	return PRINTER_PDL.BT._ReceiveNBytes(mbuff,mlen);
}


//=============���������жϴ����е���=======================================
void BT_IRQ_DataRecive(void)
{
	PRINTER_PDL.BT._RxInterruptIRQHandler();
}
//=============232�����жϴ����е���=======================================
void RS23_IRQ_DataRecive(void)
{
	PRINTER_PDL.RS232._RxInterruptIRQHandler();
}
//=============TTL�����жϴ����е���=======================================
void TTL_IRQ_DataRecive(void)
{
	PRINTER_PDL.TTL._RxInterruptIRQHandler();
}

//=============EXTI�ⲿio�жϴ����е���=======================================
void PARALLEL_IRQ_DataRecive(void)
{
	PRINTER_PDL.PARALLEL._EXTInterruptIRQHandler ();
}


//==============�����жϻص���������==============================================
void Pro_ServiceIRQ_A_Handler(void)
{
	//�ȹر��ٵ��ô�������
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
													ϵͳ����
==================================================================*/
/****************************************************************************
* ����: PDL_SYS_SystemInit()
* ����: ����ϵͳ���ܣ�ʱ�ӣ����Ź�.......
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: ϵͳ��ʼ��,���Ź� ���жϣ��ں˹���
****************************************************************************/
void PDL_SYS_SystemInit (void) 
{
	WDT_Configuration();
/*
 * Change Annotation
 * Author       : Mukesh Jat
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
* ����: PDL_SYS_SystemIOInit()
* ����: ϵͳio��ʼ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemIOInit (void) 
{
	GPIO_Configuration();
}
/****************************************************************************
* ����: PDL_SYS_SystemPrintIRQInit()
* ����: ��ӡ�жϳ�ʼ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQInit (void)
{
	Printer_TIMER_Configuration();
}
/****************************************************************************
* ����: PDL_SYS_SystemPrintLineDatInit()
* ����: ����һ�д�ӡ�����жϳ�ʼ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDatInit (void)
{
	//һ���ʼ��
	//Printer_TIMER_Configuration();
}
/****************************************************************************
* ����: PDL_SYS_SystemSysTickInit()
* ����: ϵͳ��ʱ����ʼ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemSysTickInit (void)
{
	System_TIMER_Configuration();
}
/****************************************************************************
* ����: PDL_SYS_SystemPrintIRQ_EN()
* ����: ��ӡ�жϳ�ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQ_EN (unsigned short mTimeLen)
{
	EnableTimer(TIM1,mTimeLen);
}
/****************************************************************************
* ����: PDL_SYS_SystemPrintIRQ_DIS()
* ����: ��ӡ�жϽ�ֹ
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQ_DIS (void) 
{
	DisableTimer(TIM1);
}
/****************************************************************************
* ����: PDL_SYS_SystemPrintLineDat_EN()
* ����: ����һ�д�ӡ�����ж�ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDat_EN (unsigned short mTimeLen) 
{
	EnableTimer(TIM2,mTimeLen);
}
/****************************************************************************
* ����: PDL_SYS_SystemPrintLineDat_DIS()
* ����: ����һ�д�ӡ�����жϽ�ֹ
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDat_DIS (void) 
{
	DisableTimer(TIM2);
}
/****************************************************************************
* ����: PDL_SYS_SystemPrintIRQHandler()
* ����: ��ӡ�жϴ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintIRQHandler (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_SystemPrintLineDatIRQHandler()
* ����: ����һ�д�ӡ�����жϴ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemPrintLineDatIRQHandler (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_SystemSysTickIRQHandler()
* ����: ϵͳ��ʱ�������ж�
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_SystemSysTickIRQHandler (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_LAT_L()   
* ����: �����źŵ� 
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
Description: 
SET_L_O_LAT is being repeatedly executed to generate a narrow repeating pulse.
-On some low-cost microcontrollers, repeatedly writing the GPIO output register generates a precise timing pulse
-Repetitive writes can create delay without using a for loop or function call
-Used to strobe �LAT� lines of printers or stepper motor drivers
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
* ����: PDL_SYS_LAT_H()
* ����: �����źŸ�
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LAT_H (void) 
{
	SET_H_O_LAT;
}
/****************************************************************************
* ����: PDL_SYS_STB_ALL_CLEAR()
* ����: ���м������������״̬
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_STB_ALL_CLEAR (void) 
{
	SET_L_O_STB1;
	SET_L_O_STB2;
}
/****************************************************************************
* ����: PDL_SYS_STB_ALL_SET()
* ����: ���м��������ü���״̬ 
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_STB_ALL_SET (void) 
{
	SET_H_O_STB1;
	SET_H_O_STB2;

}
/****************************************************************************
* ����: PDL_SYS_STB_A_EN()
* ����: ������A�� ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_STB_A_EN (void) 
{

	SET_H_O_STB1;

}
/****************************************************************************
* ����: PDL_SYS_STB_A_DIS()
* ����: ������A�� ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_STB_A_DIS (void) 
{

	SET_L_O_STB1;

}
/****************************************************************************
* ����: PDL_SYS_STB_B_EN()
* ����: ������B�� ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_STB_B_EN (void) 
{

	SET_H_O_STB2;

}
/****************************************************************************
* ����: PDL_SYS_STB_B_DIS()
* ����: ������B�� ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_STB_B_DIS (void) 
{

	SET_L_O_STB2;

}
/****************************************************************************
* ����: PDL_SYS_STB_C_EN()
* ����: ������C�� ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Charge_LED1_ON (void) 
{
	SET_H_O_LED_CH1;
}
/****************************************************************************
* ����: PDL_SYS_STB_C_DIS()
* ����: ������C�� ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Charge_LED1_OFF (void) 
{
	SET_L_O_LED_CH1;
}
/****************************************************************************
* ����: PDL_SYS_STB_D_EN()
* ����: ������D�� ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Charge_LED2_ON (void) 
{
	SET_H_O_LED_CH2;
}
/****************************************************************************
* ����: PDL_SYS_STB_D_DIS()
* ����: ������B�� ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Charge_LED2_OFF (void) 
{
	SET_L_O_LED_CH2;
}
/****************************************************************************
* ����: PDL_SYS_STB_E_EN()
* ����: ������E�� ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/


void PDL_SYS_Charge_LED3_ON (void) 
{
	SET_H_O_LED_CH3;
}
/****************************************************************************
* ����: PDL_SYS_STB_E_DIS()
* ����:  ������E�� ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Charge_LED3_OFF (void) 
{
	SET_L_O_LED_CH3;
}
/****************************************************************************
* ����: PDL_SYS_BEEP_EN()
* ����: ������F�� ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_BEEP_EN (void) 
{
	SET_H_O_BEEP;
}
/****************************************************************************
* ����: PDL_SYS_STB_F_DIS()
* ����:������F�� ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_BEEP_DIS (void) 
{
	SET_L_O_BEEP;
}

/****************************************************************************
* ����: PDL_SYS_LED_Power_ON()
* ����: ״ָ̬ʾ�� ON
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_Power_ON (void) 
{

	SET_H_O_LEDR;

}
/****************************************************************************
* ����: PDL_SYS_LED_Power_OFF()
* ����: ״ָ̬ʾ�� OFF
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_Power_OFF (void) 
{
	SET_L_O_LEDR;

}
/****************************************************************************
* ����: PDL_SYS_LED_Power_Trig()
* ����:  ״ָ̬ʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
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
* ����: PDL_SYS_GET_LED_Power()
* ����:  ״ָ̬ʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_Power (void) 
{
	#ifdef POWER_LED_EN
	return GET_LEDR_OUT;
	#endif
	return 0;

}

/****************************************************************************
* ����: PDL_SYS_LED_Stauts_ON()
* ����: ״ָ̬ʾ�� ON
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_Stauts_ON (void) 
{
	SET_H_O_LEDG;
}
/****************************************************************************
* ����: PDL_SYS_LED_Stauts_OFF()
* ����: ״ָ̬ʾ�� OFF
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_Stauts_OFF (void) 
{
	SET_L_O_LEDG;
}
/****************************************************************************
* ����: PDL_SYS_LED_Stauts_Trig()
* ����:  ״ָ̬ʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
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
* ����: PDL_SYS_GET_LED_Stauts()
* ����:  ״ָ̬ʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_Stauts (void) 
{
	return GET_LEDG_OUT;
}



/****************************************************************************
* ����: PDL_SYS_LED_Charge_ON()
* ����: ���ָʾ�� ON
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_Charge_ON (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_LED_Charge_OFF()
* ����: ���ָʾ�� ON
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_Charge_OFF (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_LED_Charge_Trig()
* ����: ���ָʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_Charge_Trig (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_GET_GET_Charge_LED1()
* ����:  ״ָ̬ʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GET_GET_Charge_LED1 (void) 
{
	return GET_LED_CH1_OUT;
}


/****************************************************************************
* ����: PDL_SYS_LED_WIFI_Link_ON()
* ����: wifi ���� ָʾ�� ON
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_WIFI_Link_ON (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_LED_WIFI_Link_OFF()
* ����: wifi ���� ָʾ�� OFF
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_WIFI_Link_OFF (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_LED_WIFI_Link_Trig()
* ����: wifi ���� ָʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_WIFI_Link_Trig (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_GET_LED_WIFI_Link()
* ����:  wifi ״ָ̬ʾ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_WIFI_Link (void) 
{
	return 0;
}
/****************************************************************************
* ����: PDL_SYS_LED_BT_Link_ON()
* ����: BT ���� ָʾ�� ON
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_BT_Link_ON (void)
{
	SET_H_O_LED_BT;
}
/****************************************************************************
* ����: PDL_SYS_LED_BT_Link_OFF()
* ����: BT ���� ָʾ�� OFF
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_BT_Link_OFF (void) 
{
	SET_L_O_LED_BT;
}
/****************************************************************************
* ����: PDL_SYS_LED_BT_Link_Trig()
* ����: BT ���� ָʾ�� Trig
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_LED_BT_Link_Trig (void) 
{

}
/****************************************************************************
* ����: PDL_SYS_GET_LED_BT_Link()
* ����:  BT ״ָ̬ʾ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GET_LED_BT_Link (void) 
{
	return 0;
}
/****************************************************************************
* ����: PDL_SYS_GetDIPswitchStatus()
* ����: �õ����뿪��״̬
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: ���뿪��״̬��Ҫ������
****************************************************************************/
unsigned int PDL_SYS_GetDIPswitchStatus (void) 
{
	return 0;
}
/****************************************************************************
* ����: PDL_SYS_POWER_EN()
* ����: �ܵ�Դʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_POWER_EN (void) 
{
	SET_H_O_POWER_EN;
}
/****************************************************************************
* ����: PDL_SYS_POWER_DIS()
* ����: �ܵ�Դ��ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_POWER_DIS (void) 
{
	SET_L_O_POWER_EN;
}
/****************************************************************************
* ����: PDL_SYS_PeripheralVcc_EN()
* ����: ��Χ��Դʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_PeripheralVcc_EN (void) 
{
	
}
/****************************************************************************
* ����: PDL_SYS_PeripheralVcc_DIS()
* ����: ��Χ��Դ��ʹ��		
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_PeripheralVcc_DIS (void) 
{
	
}
/****************************************************************************
* ����: PDL_SYS_GetKey_POW()
* ����: �õ���Դ���� ��ǰ����״̬
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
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
* ����: PDL_SYS_GetKey_LF()
* ����: �õ���ֽ���� ��ǰ����״̬
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GetKey_LF (void) 
{
	return GET_I_KEY_LF;
}
/****************************************************************************
* ����: PDL_SYS_GetKey_SEL()
* ����: �Լ쿪�� ��ǰ����״̬
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GetKey_SEL (void) 
{
	return 0;
}
/****************************************************************************
* ����: PDL_SYS_Get_Plus_POW()
* ����: �õ� ��Դ���� ��������
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_Get_Plus_POW (void) 
{
	
	return 0;
}
/****************************************************************************
* ����: PDL_SYS_Get_Plus_LF()
* ����: �õ���ֽ������������
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_Get_Plus_LF (void)
{
	return ReadLFKeyPlus();
}
/****************************************************************************
* ����: PDL_SYS_Get_Plus_SEL()
* ����: �õ��Լ찴����������
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_Get_Plus_SEL (void) 
{
	return 0;
}
/****************************************************************************
* ����: PDL_SYS_Drive_Power_EN()
* ����: ������Դ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Drive_Power_EN (void) 
{
	SET_H_O_SWITCH;
}
/****************************************************************************
* ����: PDL_SYS_Drive_Power_DIS()
* ����: ������ֹ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Drive_Power_DIS (void) 
{
	SET_L_O_SWITCH;
}
/****************************************************************************
* ����: PDL_SYS_Drive_Power_Trig()
* ����: ���������������
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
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
* ����: PDL_SYS_WDG_ReloadCounter()
* ����: ���Ź���λ
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_WDG_ReloadCounter (void) 
{
	WDG_ResetCounter();
}

/****************************************************************************
* ����: PDL_SYS_GetHSStatus()
* ����: �õ����ſ���״̬
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/

unsigned int PDL_SYS_GetHSStatus (void) 
{
	return 0;
}
/****************************************************************************
* ����: _GetChargeStatus()
* ����: �õ����״̬
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/

unsigned int PDL_SYS_GetChargeNCHRG (void) 
{
	return GET_I_CHARGE;
}
/****************************************************************************
* ����: _GetChargeStatus()
* ����: �õ�������
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/

unsigned int PDL_SYS_GetChargeNSTDBY (void) 
{
	return GET_I_NSTDBY;
}

/****************************************************************************
* ����: PDL_SYS_Charge_EN()
* ����: ���ʹ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_Charge_EN (void) 
{
	
}
/****************************************************************************
* ����: PDL_SYS_Charge_EN()
* ����: ����ֹ
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
	
void PDL_SYS_Charge_DIS (void) 
{
	
}

/****************************************************************************
* ����: PDL_SYS_GetCurVoltageLevel()
* ����: �õ�ǰ��ѹ�����ȼ�
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GetCurVoltageLevel (void) 
{
	return 13;//GetCurrentVLevel();
}

/****************************************************************************
* ����: PDL_SYS_GetCurTemperatureLevel()
* ����: �õ���ǰ�¶������ȼ�
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_GetCurTemperatureLevel (void) 
{
	return GetCurrentTM();
}
/****************************************************************************
* ����: PDL_SYS_SavePrinterConfig()
* ����: ���ô�ӡ������
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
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
* ����: PDL_SYS_ReadPrinterConfig()
* ����: ��ȡ����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_ReadPrinterConfig (unsigned char * pbuf,unsigned short mplen) 
{
	
	ReadCOnfigFromFlash(pbuf,mplen);

}



/****************************************************************************
* ����: PDL_SYS_DelayNus()
* ����: ��ȡ����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_SYS_DelayNus(unsigned short mTimeLen)
{

	delay_us(mTimeLen);
}

/****************************************************************************
* ����: PDL_SYS_PaperOutDet()
* ����: ȱֽ���
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: һ���ӡͷȱֽ��ⶼ�Ƿ��俪�ط��ع��ֵ
****************************************************************************/
unsigned int PDL_SYS_PaperOutDet(void)
{

	return PDL_ADC_GetRefPhotoelectric();
}
/****************************************************************************
* ����: PDL_SYS_DelayNus()
* ����: ֽ����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned int PDL_SYS_PaperGapDet(void)
{
	#ifdef PAPER_AD_COR_PH
	return PDL_ADC_GetCorPhotoelectric();
	#endif
	
	return PDL_ADC_GetRefPhotoelectric();
	
}









/*==================================================================
					
														�������

==================================================================*/
/****************************************************************************
* ����: PDL_MOTO_Init_Fun()
* ����: ������ܳ�ʼ�� 
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_MOTO_Init_Fun (void) 
{

}
/****************************************************************************
* ����: PDL_MOTO_MotoDisable()
* ����: �ص����� 
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_MOTO_MotoDisable (void) 
{
	ClearMoto();
}

/****************************************************************************
* ����: PDL_MOTO_SetMotoOutputPWM()
* ����: PWM������ 
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_MOTO_SetMotoOutputPWM (unsigned short mMOtoIndex,unsigned short mPwmValue) 
{
	SetMotoPWM(mMOtoIndex,mPwmValue);
}
/****************************************************************************
* ����: PDL_MOTO_SetMotoOutputIO()
* ����: IO������
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_MOTO_SetMotoOutputIO (unsigned short mMOtoIndex) 
{
	SetMotoPWM_A(mMOtoIndex);
}



/****************************************************************************
* ����: PDL_MOTO_SetMotoOutputIO()
* ����: /�����ת
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_MOTO_MotoRun_FX (unsigned short * p_g_MotoAll,unsigned short mRunStep)
{
		MOTORUN_FX(p_g_MotoAll,mRunStep);
}

/****************************************************************************
* ����: PDL_MOTO_SetMotoOutputIO()
* ����: �����ת
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_MOTO_MotoRun_RW(unsigned short * p_g_MotoAll,unsigned short mRunStep)
{
	MOTORUN(p_g_MotoAll,mRunStep);
}












/*==================================================================
												���ڷ���
==================================================================*/
/****************************************************************************
* ����: PDL_PARAL_Init_Fun()
* ����: ���ڹ���ģ���ʼ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_Init_Fun (void) 
{

}
/****************************************************************************
* ����: PDL_PARAL_SetBusy()
* ����: ���� ��æ
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_SetBusy (void) 
{

}
/****************************************************************************
* ����: PDL_PARAL_ClearBusy()
* ����: ���� ����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_ClearBusy (void) 
{

}
/****************************************************************************
* ����: PDL_PARAL_SetACK()
* ����: ����ACK ����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_SetACK (void) 
{

}
/****************************************************************************
* ����: PDL_PARAL_ClearACK()
* ����: ����ACK ����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_ClearACK (void) 
{


}
/****************************************************************************
* ����: PDL_PARAL_SetPE()
* ����: ����ȱֽ ��λ
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_SetPE (void) 
{

}
/****************************************************************************
* ����: PDL_PARAL_ClearPE()
* ����: ����ȱֽ ����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_ClearPE (void) 
{

}
/****************************************************************************
* ����: PDL_PARAL_ReadChar()
* ����: ��ȡ�˿�һ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
unsigned char PDL_PARAL_ReadChar (void) 
{
	unsigned char mDat;
	mDat = mDat;
	return mDat;
}
/****************************************************************************
* ����: PDL_PARAL_EXTInterruptStatus()
* ����: �ж��Ƿ����ж�
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: �Ƿ������Ч�����жϣ����жϷ����������ж�״̬��������ж�
****************************************************************************/
unsigned short PDL_PARAL_EXTInterruptStatus (void) 
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}

/****************************************************************************
* ����: PDL_PARAL_EXTInterruptIRQHandler()
* ����: �жϻص�����
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_PARAL_EXTInterruptIRQHandler (void) 
{


}


/*==================================================================
											TTL���ڷ���
==================================================================*/
/****************************************************************************
* ����: PDL_TTL_Init_Fun (unsigned short mSerPar) 
* ����: TTL���ڳ�ʼ��
* ��ڲ���: ��

* ���ڲ���: ��
* ˵��: 
****************************************************************************/
void PDL_TTL_Init_Fun (unsigned short mSerPar) 
{

}
/****************************************************************************
* ����: PDL_TTL_GetBusy (unsigned short mSerPar) 
* ����: ����æ�ź�״̬
* ��ڲ���: ��

* ���ڲ���: ����æ�ź�״̬
* ˵��: 
****************************************************************************/
unsigned int PDL_TTL_GetBusy (void) 
{

	return 1;
}
/****************************************************************************
* ����: PDL_TTL_SetBusy (void) 
* ����: ��æ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_TTL_SetBusy (void) 
{
	
}
/****************************************************************************
* ����: PDL_TTL_ClearBusy (void) 
* ����: ���æ�ź�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_TTL_ClearBusy (void) 
{
	
}

/****************************************************************************
* ����: void PDL_TTL_WriteChar (unsigned char mSdat)
* ����: дһ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_TTL_WriteChar (unsigned char mSdat) 
{
	
}
/****************************************************************************
* ����: void PDL_TTL_SendChar (unsigned char mSdat)
* ����: ����һ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_TTL_SendChar (unsigned char mSdat) 
{
	
}
/****************************************************************************
* ����: void PDL_TTL_SendBuf (unsigned char mSdat)
* ����: ���ͻ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/

void PDL_TTL_SendBuf(unsigned char *mSBuf,unsigned short mLength)
{

}
/****************************************************************************
* ����: unsigned char PDL_TTL_ReceivedChar (void) 
* ����: T�õ�һ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: һ���ֽ�����
* ˵��: 
****************************************************************************/
unsigned char PDL_TTL_ReceivedChar (void) 
{
	return 	0;
}
/****************************************************************************
* ����:  unsigned int PDL_TTL_RxInterruptStatus (void) 
* ����: �Ƿ������Ч�����ж�
* ��ڲ���: ��

* ���ڲ���: �ж�״̬
* ˵��: 
****************************************************************************/
unsigned int PDL_TTL_RxInterruptStatus (void) 
{
	return 0;
}

/****************************************************************************
* ����:  unsigned int PDL_TTL_IsRXFIFONotEmpty (void) 
* ����: �����Ƿ����
* ��ڲ���: ��

* ���ڲ���: �ж�״̬
* ˵��: 
****************************************************************************/
unsigned int PDL_TTL_IsRXFIFONotEmpty (void) 
{
	return 0;
}
/****************************************************************************
* ����: void PDL_TTL_RxInterruptIRQHandler (void) 
* ����: �����жϻص�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_TTL_RxInterruptIRQHandler (void) 
{

}
/*==================================================================
											RS232���ڷ���
==================================================================*/
/****************************************************************************
* ����: void PDL_RS232_Init_Fun (unsigned short mSerPar) 
* ����: RS232���ڳ�ʼ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_RS232_Init_Fun (unsigned short mSerPar) 
{
	
		
}
/****************************************************************************
* ����: unsigned int PDL_RS232_GetBusy (void)
* ����: �õ�æ�ź�״̬
* ��ڲ���: ��
* ���ڲ���: ����æ�ź�״̬
* ˵��: 
****************************************************************************/
unsigned int PDL_RS232_GetBusy (void) 
{
	return 0;
}
/****************************************************************************
* ����: void PDL_RS232_SetBusy (void)
* ����: ��æ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_RS232_SetBusy (void) 
{

}
/****************************************************************************
* ����: void PDL_RS232_ClearBusy (void) 
* ����: ����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_RS232_ClearBusy (void) 
{

}
/****************************************************************************
* ����: void PDL_TTL_WriteChar (unsigned char mSdat)
* ����: дһ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_RS232_WriteChar (unsigned char mSdat) 
{

}
/****************************************************************************
* ����: void PDL_RS232_SendChar (unsigned char mSdat)
* ����: ����һ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_RS232_SendChar (unsigned char mSdat) 
{
	
	
}
/****************************************************************************
* ����: void PDL_RS232_SendBuf (unsigned char mSdat)
* ����: ���ͻ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/

void PDL_RS232_SendBuf(unsigned char *mSBuf,unsigned short mLength)
{

}

/****************************************************************************
* ����: unsigned char PDL_RS232_ReceivedChar (void)
* ����: �õ�һ���ֽ�����	
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
unsigned char PDL_RS232_ReceivedChar (void) 
{
	return UART_ReceiveData(UART1);
}
/****************************************************************************
* ����: unsigned int PDL_RS232_RxInterruptStatus (void)
* ����: �Ƿ������Ч�����ж�
* ��ڲ���: ��

* ���ڲ���: �ж�״̬
* ˵��: 
****************************************************************************/
unsigned int PDL_RS232_RxInterruptStatus (void) 
{
	return UART_GetITIdentity(UART1) & UART_IT_RX;
}
/****************************************************************************
* ����:  unsigned int PDL_TTL_IsRXFIFONotEmpty (void) 
* ����: �����Ƿ����
* ��ڲ���: ��

* ���ڲ���: �ж�״̬
* ˵��: 
****************************************************************************/
unsigned int PDL_RS232_IsRXFIFONotEmpty (void) 
{
	return UART_IsRXFIFONotEmpty(UART1);
}

/****************************************************************************
* ����: void PDL_RS232_RxInterruptIRQHandler (void) 
* ����: �����жϻص�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_RS232_RxInterruptIRQHandler (void) 
{

}	
/*==================================================================
													��������
==================================================================*/

/****************************************************************************
* ����: void PDL_BT_Init_Fun (unsigned short mSerPar) 
* ����: ����
* ��ڲ���: ���ò����ʲ���

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_BT_Init_Fun (unsigned short mSerPar) 
{
	#ifdef DEBUG_CODE_L1
			 MyPrintf("*2-mSP=%s\r\n",mSerPar);
	#endif
	BTSysInit();
} 
/****************************************************************************
* ����: void PDL_BT_SetBTName (unsigned char* mNameBuf)
* ����: ����
* ��ڲ���: ���ò����ʲ���

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_BT_SetBTName (unsigned char* mNameBuf)
{
	SetBTName(mNameBuf);
} 

/****************************************************************************
* ����: void PDL_BT_SetBTName (unsigned char* mNameBuf)
* ����: ����
* ��ڲ���: ���ò����ʲ���

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_BT_SetBTKEY (unsigned char* mNameBuf)
{
	SetBT_KEY(mNameBuf);
} 

/****************************************************************************
* ����: unsigned int PDL_BT_GetConnect (void) 
* ����: �õ���������״̬
* ��ڲ���: ��

* ���ڲ���: ��������������״̬
* ˵��: 
****************************************************************************/	
extern unsigned short g_Bt_Connect;


unsigned int PDL_BT_GetConnect (void) 
{
	return g_Bt_Connect;
}
/****************************************************************************
* ����: unsigned int PDL_BT_GetBusy (void) 
* ����: �õ�æ�ź����״̬
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
unsigned int PDL_BT_GetBusy (void) 
{
	return 0;
}
/****************************************************************************
* ����: void PDL_BT_SetBusy (void)
* ����: ��æ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_BT_SetBusy (void)
{

}
/****************************************************************************
* ����: void PDL_BT_ClearBusy (void) 
* ����: ����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_BT_ClearBusy (void) 
{

}
/****************************************************************************
* ����: void PDL_BT_WriteChar (unsigned char mSdat)
* ����: дһ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_BT_WriteChar (unsigned char mSdat) 
{

}
/****************************************************************************
* ����: void PDL_BT_SendChar (unsigned char mSdat)
* ����: ����һ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_BT_SendChar (unsigned char mSdat) 
{
	
}
/****************************************************************************
* ����: unsigned char PDL_BT_ReceivedChar (void)
* ����: ����һ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
unsigned char PDL_BT_ReceivedChar (void) 
{

}

/****************************************************************************
* ����: unsigned int PDL_BT_RxInterruptStatus (void)
* ����: �Ƿ������Ч�����ж�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
unsigned int PDL_BT_RxInterruptStatus (void) 
{
	return 0;
}
/****************************************************************************
* ����: void PDL_BT_RxInterruptIRQHandler(void)
* ����: �жϴ�������
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ������������Ҫ���¶���
****************************************************************************/	
void PDL_BT_RxInterruptIRQHandler(void)
{
	
}

/****************************************************************************
* ����: void PDL_BT_ReceiveNBytes (void)
* ����: ����N�ֽ����ݵ���ӡ��������
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ��������������0 ��������������1
****************************************************************************/	
unsigned short PDL_BT_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) 
{

	return 0;
}

/****************************************************************************
* ����: void PDL_BT_ReturnNBytes (void)
* ����: ����n�ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ��������������0 ��������������1
****************************************************************************/	
void PDL_BT_ReturnNBytes (unsigned char *dataBuffer,unsigned short len) 
{

	PrintBle_SPP_Send(dataBuffer,len);
}

/****************************************************************************
* ����: void PDL_BT_ReturnNBytes (void)
* ����: ����n�ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ��������������0 ��������������1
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
												WIFI����
==================================================================*/
/****************************************************************************
* ����: void PDL_WIFI_Init_Fun (unsigned short mSerPar) 
* ����: wifiͨѶģ���ʼ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_WIFI_Init_Fun (unsigned short mSerPar) 
{
	
} 
/****************************************************************************
* ����: unsigned int PDL_WIFI_GetBusy (void) 
* ����: �õ�æ�ź����״̬
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
unsigned int PDL_WIFI_GetBusy (void) 
{
	unsigned int mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* ����: void PDL_WIFI_SetBusy (void)
* ����: ��æ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_WIFI_SetBusy (void) 
{

}
/****************************************************************************
* ����: void PDL_WIFI_ClearBusy (void)
* ����: ����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_WIFI_ClearBusy (void) 
{

}

/****************************************************************************
* ����: void PDL_WIFI_SetRest (void)
* ����: ��λ�ø�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_WIFI_SetRest (void) 
{

}
/****************************************************************************
* ����: void PDL_WIFI_ClearRest (void)
* ����: ��λ����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_WIFI_ClearRest (void) 
{

}
/****************************************************************************
* ����: unsigned int PDL_WIFI_GetLink (void) 
* ����: �õ�wifi����״̬
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned int PDL_WIFI_GetLink (void) 
{
	unsigned int mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* ����: void PDL_WIFI_WriteChar (unsigned char mSdat)
* ����: дһ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/
void PDL_WIFI_WriteChar (unsigned char mSdat) 
{

}
/****************************************************************************
* ����: void PDL_WIFI_SendChar (unsigned char mSdat)
* ����: ����һ���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_WIFI_SendChar (unsigned char mSdat) 
{

}
/****************************************************************************
* ����: unsigned char PDL_WIFI_ReceivedChar (void)
* ����: �õ�һ���ֽ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned char PDL_WIFI_ReceivedChar (void) 
{
	unsigned char mDat;
	mDat = mDat;
	return mDat;
}
/****************************************************************************
* ����: unsigned int PDL_WIFI_RxInterruptStatus (void)
* ����: �Ƿ������Ч�����ж�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned int PDL_WIFI_RxInterruptStatus (void) 
{
	unsigned int mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* ����: void PDL_WIFI_RxInterruptIRQHandler(void)
* ����: �����ж�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	

void PDL_WIFI_RxInterruptIRQHandler(void)
{
	
}
/*==================================================================
												ADC����

//			printf("AD4:%d\r\n",m_au16Adc1SaValue[4]);
//			printf("AD6:%d\r\n",m_au16Adc1SaValue[6]);
//			printf("AD8:%d\r\n",m_au16Adc1SaValue[8]);
//			printf("AD9:%d\r\n",m_au16Adc1SaValue[9]);
==================================================================*/
/****************************************************************************
* ����: void PDL_ADC_Init_Fun (void)
* ����: ��ʼ��ADC ģ�鹦��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_ADC_Init_Fun (void) 
{
	
}
/****************************************************************************
* ����: void PDL_ADC_Init_Fun (void)
* ����: ��ʼ��ADC ģ�鹦��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_ADC_HVIN_Init_Fun (void) 
{
	HVIN_ADC_Configuration();
}
/****************************************************************************
* ����: void PDL_ADC_Init_Fun (void)
* ����: ��ʼ��ADC ģ�鹦��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_ADC_GPIO_Init_Fun (unsigned short num) 
{
	GPIO_ADC6_Configuration();
}

/****************************************************************************
* ����: unsigned short PDL_ADC_GetDriveVoltage (void)
* ����: �õ�������ѹ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned short PDL_ADC_GetDriveVoltage (void) 
{
	return ADC_Quick_GetVoltage(ADC_CHANNEL_0,ADC_HVIN);
}
/****************************************************************************
* ����: unsigned short PDL_ADC_GetRefPhotoelectric (void) 
* ����: ������ֵ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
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
* ����: unsigned short PDL_ADC_GetCorPhotoelectric (void)
* ����: ������ֵ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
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
* ����: unsigned short PDL_ADC_GetPTemperature (void)
* ����: �õ���ӡͷ�¶�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned short PDL_ADC_GetPTemperature (void)
{
	return ADC_Quick_GetVoltage(ADC_CHANNEL_6,ADC_GPIO);
}




/*==================================================================
										����Ƭ���Ʒ���
==================================================================*/
/****************************************************************************
* ����: void PDL_SDTH_Init_Fun (void)
* ����: ��ʼ����ӡͷ���ݷ��� ģ�鹦��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SDTH_Init_Fun (void) 
{
	SPIPrinter_init();
}
/****************************************************************************
* ����: PDL_SDTH_SendToHead_u16
* ����: �������ݵ���ӡͷ�����ʹ���16bitģʽ
* ��ڲ���: ��

* ���ڲ���: ��������1�ĸ���
* ˵��: 
****************************************************************************/	
unsigned short PDL_SDTH_SendToHead_u16 (unsigned short* mSDBuffer,unsigned short mLen) 
{
	return 0;
}
/****************************************************************************
* ����: PDL_SDTH_SendToHead_u32
* ����: �������ݵ���ӡͷ�����ʹ���32bitģʽ
* ��ڲ���: ��

* ���ڲ���: ��������1�ĸ���
* ˵��: 
****************************************************************************/	
unsigned short PDL_SDTH_SendToHead_u32 (unsigned int* mSDBuffer,unsigned short mLen)
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* ����: PDL_SDTH_DMA_SendToHead_u16
* ����: DMA�������ݵ���ӡͷ�����ʹ���16bitģʽ
* ��ڲ���: ��

* ���ڲ���: ��������1�ĸ���
* ˵��: 
****************************************************************************/	
unsigned short PDL_SDTH_DMA_SendToHead_u16 (unsigned short* mSDBuffer,unsigned short mLen)
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* ����: PDL_SDTH_SendToHead_u32
* ����: DMA�������ݵ���ӡͷ�����ʹ���32bitģʽ
* ��ڲ���: ��

* ���ڲ���: ��������1�ĸ���
* ˵��: 
****************************************************************************/	
unsigned short PDL_SDTH_DMA_SendToHead_u32 (unsigned int* mSDBuffer,unsigned short mLen)
{
	unsigned short mStatus;
	mStatus = mStatus;
	
	
	return mStatus;
}
/****************************************************************************
* ����: unsigned short PDL_SDTH_IS_Send_Empty (void) 
* ����: �����Ƿ�գ������ж������Ƿ������
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ��0��ʾ�������
****************************************************************************/	
unsigned short PDL_SDTH_IS_Send_Empty (void) 
{
	return (DMA_STATUS(SPI0) & 1);
}




/****************************************************************************
* ����: PDL_SDTH_DMA_SendToHead_u8
* ����: DMA�������ݵ���ӡͷ�����ʹ���32bitģʽ
* ��ڲ���: ��

* ���ڲ���: ��������1�ĸ���
* ˵��: 
****************************************************************************/	
void PDL_SDTH_DMA_SendToHead_u8(unsigned char* mSDBuffer,unsigned short mLen)
{
	SPI_SendBuff_OR(SPI0,mSDBuffer,mLen);
}





/*==================================================================
											RFID����
==================================================================*/
/****************************************************************************
* ����: void PDL_RFID_Init_Fun (void)
* ����: ��ʼ��RFID ģ�鹦��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_RFID_Init_Fun (void) 
{
	#ifdef RFID_FUN_EN
	RFID_IO_Config();
	#endif
}
/****************************************************************************
* ����: void PDL_RFID_VCC_EN (void)
* ����: ��Դѡʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ��rfidģ��ĵ�Դ
****************************************************************************/	
void PDL_RFID_VCC_EN (void) 
{
	#ifdef RFID_FUN_EN
	#endif
}
/****************************************************************************
* ����: void PDL_RFID_VCC_DIS (void)
* ����: ��Դ��ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: �ر�rfidģ���Դ
****************************************************************************/	
void PDL_RFID_VCC_DIS (void) 
{
	#ifdef RFID_FUN_EN
	#endif
}
/****************************************************************************
* ����: void PDL_RFID_CS_EN (void)
* ����: Ƭѡʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_RFID_CS_EN (void) 
{
	#ifdef RFID_FUN_EN
	SET_L_O_RFID_CS;
	#endif
}
/****************************************************************************
* ����: void PDL_RFID_CS_DIS (void)
* ����: Ƭѡ��ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_RFID_CS_DIS (void) 
{
	#ifdef RFID_FUN_EN
	SET_H_O_RFID_CS;
	#endif
}
/****************************************************************************
* ����: void PDL_RFID_SetRest (void)
* ����: ��λ ��λ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
***************************************************************************/	
void PDL_RFID_SetRest (void) 
{
	#ifdef RFID_FUN_EN
	SET_H_O_RFID_RST;
	#endif
}
/****************************************************************************
* ����: void PDL_RFID_ClearRest (void)
* ����: ��λ����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_RFID_ClearRest (void) 
{
	#ifdef RFID_FUN_EN
	SET_L_O_RFID_RST;
	#endif
}
/****************************************************************************
* ����: void PDL_RFID_WriteByte (void)
* ����: д��һ���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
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
* ����: void PDL_RFID_ReadByte (void)
* ����: ����һ���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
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
											��̫������
==================================================================*/
/****************************************************************************
* ����: void PDL_NET_Init_Fun (void)
* ����: ��ʼ����ӡͷ���ݷ��� ģ�鹦��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_NET_Init_Fun (void) 
{

}
/****************************************************************************
* ����: void PDL_NET_Init_Fun (void)
* ����: Ƭѡʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/		
void PDL_NET_CS_EN (void) 
{

}
/****************************************************************************
* ����: void PDL_NET_Init_Fun (void)
* ����: Ƭѡ��ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_NET_CS_DIS (void) 
{

}
/****************************************************************************
* ����: void PDL_NET_SetRest (void)
* ����: ��λ��λ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_NET_SetRest (void) 
{

}
/****************************************************************************
* ����: void PDL_NET_ClearRest (void)
* ����: ��λ����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_NET_ClearRest (void) 
{

}
/****************************************************************************
* ����: void PDL_NET_WriteByte (void)
* ����: д��һ���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned char PDL_NET_WriteByte (unsigned char mRdat) 
{
	return mRdat;
}
/****************************************************************************
* ����: void PDL_NET_ReadByte (void)
* ����: ����һ���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned char PDL_NET_ReadByte (void) 
{
	unsigned char mRdat;
	mRdat = mRdat;
	
	return mRdat;
}
/*==================================================================
										�ֿ�ϵͳ����
==================================================================*/
/****************************************************************************
* ����: void PDL_SPI_Init_Fun (void)
* ����: ��ʼ����ӡͷ���ݷ��� ģ�鹦��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_Init_Fun (void) 
{
		SPI_Configuration();
}
/****************************************************************************
* ����: void PDL_SPI_CS_EN (void)
* ����: Ƭѡʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_CS_EN (void) 
{

}
/****************************************************************************
* ����: void PDL_SPI_CS_DIS (void)
* ����: Ƭѡ��ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_CS_DIS (void) 
{

}
/****************************************************************************
* ����: void PDL_SPI_CS_E1_EN (void)
* ����: Ƭ1ѡʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_CS_E1_EN (void) 
{

}
/****************************************************************************
* ����: void PDL_SPI_CS_E1_DIS (void)
* ����: Ƭѡ1��ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_CS_E1_DIS (void) 
{

}

/****************************************************************************
* ����: void PDL_SPI_SendDat_u32 (void)
* ����: ���Ͳ�����һ��int
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned int PDL_SPI_SendDat_u32 (unsigned int mSdat) 
{
	return mSdat;
}
/****************************************************************************
* ����: void PDL_NET_ReadByte (void)
* ����: ���Ͳ�����һ��short
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned short PDL_SPI_SendDat_u16 (unsigned short mSdat) 
{
	return mSdat;
}
/****************************************************************************
* ����: void PDL_NET_ReadByte (void)
* ����: ���Ͳ�����һ���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
unsigned char PDL_SPI_SendDat_u8 (unsigned char mSdat) 
{
	return 0;
}
/****************************************************************************
* ����: void PDL_SPI_SendData (void)
* ����: ����һ���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_SendData (unsigned char data) 
{
	
	SPI_SendData(SPI1,data);
}


/****************************************************************************
* ����: void PDL_SPI_SendBuff (void)
* ����: ����n���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_SendBuff(unsigned char *buff, int len)
{
	SPI_SendBuff(SPI1,buff,len);
}
/****************************************************************************
* ����: void PDL_NET_ReadByte (void)
* ����: ���Ͳ�����n���ֽ�
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SPI_SendAndReceiveData( unsigned char *TxBuff, unsigned short TxLen, unsigned char *RxBuff, unsigned short RxLen)
{
	SPI_SendAndReceiveData(SPI1,TxBuff,TxLen,RxBuff,RxLen);
}











/*==================================================================
													USB����
==================================================================*/
/*
 * Change Annotation
 * Author       : Mukesh Jat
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
* ����: void PDL_USB_Init_Fun (void)
* ����: ��ʼ��USB ģ�鹦��
* ��ڲ���: ��
* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_USB_Init_Fun (void) 
{
	usb_main();
}
#endif
/****************************************************************************
* ����: void PDL_USB_POWER_EN (void)
* ����: ��Դʹ��OTG HOST
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ���ڸ������������
****************************************************************************/	
void PDL_USB_POWER_EN (void) 
{

}
/****************************************************************************
* ����: void PDL_USB_POWER_DIS (void)
* ����: OTG HOST��Դ��ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_USB_POWER_DIS (void) 
{

}
/*
 * Change Annotation
 * Author       : Mukesh Jat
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
* ����: void PDL_USB_Connect (void)
* ����: ����ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_USB_Connect (void) 
{

}
/****************************************************************************
* ����: void PDL_USB_DisConnect (void)
* ����: ������
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_USB_DisConnect (void) 
{

}
#endif
/****************************************************************************
* ����: void PDL_USB_GetUSBDet (void)
* ����: �ж�usb�Ƿ���룬�Ƿ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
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
 * Author       : Mukesh Jat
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
* ����: void PDL_USB_ReceiveNBytes (void)
* ����: ����N�ֽ����ݵ���ӡ��������
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ��������������0 ��������������1
****************************************************************************/	
unsigned short PDL_USB_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) 
{

	return 0;
}

/****************************************************************************
* ����: void PDL_USB_ReturnNBytes (void)
* ����: ����N�ֽ����ݵ�����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: ��������������0 ��������������1
****************************************************************************/	
unsigned short PDL_USB_ReturnNBytes (unsigned char *dataBuffer,unsigned short len) 
{
	return 0;
}

/****************************************************************************
* ����: void PDL_USB_ReceiveEPValid (void)
* ����: /���ն˵���Ч����ʹ�ܼ�����������
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
extern unsigned short g_big_buffer_have_space;
void PDL_USB_ReceiveEPValid (void) 
{
	g_big_buffer_have_space = 0;
}
/****************************************************************************
* ����: void PDL_USB_Judge_EN_EPValid (void)
* ����: ������Чʹ�ܣ��ڲ��ж����ر�־
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: �����ݻ�����С��Ԥ��ֵ����,����б�־����ʹ�ܣ��������־
****************************************************************************/	
void PDL_USB_Judge_EN_EPValid (void) 
{
	g_big_buffer_have_space = 0;
}
#endif


/****************************************************************************
* ����: void PDL_SERVICE_Init_Fun (void)
* ����: �������жϳ�ʼ�����������Ƕ�ʱ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_Init_Fun (void)
{
	
	TIMER3_Configuration();
}

/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_A_EN (void)
* ����: �ж�ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_A_EN (unsigned short TimeCouValue)
{
	EnableTimer(TIM3,TimeCouValue);
}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_A_DIS (void)
* ����: �ж� ��ֹ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_A_DIS (void)
{
		DisableTimer(TIM3);
}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_A_Handler (void)
* ����: �����ж�A����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_A_Handler  (void)
{
	
}


/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_B_EN (void)
* ����: �ж�ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_B_EN (unsigned short TimeCouValue)
{
		
}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_B_DIS (void)
* ����: �ж� ��ֹ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_B_DIS (void)
{

}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_B_Handler (void)
* ����: �����ж�A����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_B_Handler  (void)
{
	
}


/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_C_EN (void)
* ����: �ж�ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_C_EN (unsigned short TimeCouValue)
{
		
}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_C_DIS (void)
* ����: �ж� ��ֹ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_C_DIS (void)
{

}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_C_Handler (void)
* ����: �����ж�A����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_C_Handler  (void)
{
	
}


/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_D_EN (void)
* ����: �ж�ʹ��
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_D_EN (unsigned short TimeCouValue)
{
		
}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_D_DIS (void)
* ����: �ж� ��ֹ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_D_DIS (void)
{

}
/****************************************************************************
* ����: void PDL_SERVICE_ServiceIRQ_D_Handler (void)
* ����: �����ж�A����
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_ServiceIRQ_D_Handler  (void)
{
	
}

/****************************************************************************
* ����: void PDL_SERVICE_PrinterIdle (void)
* ����: ��ӡ������
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_PrinterIdle  (void)
{

}

/****************************************************************************
* ����: void PDL_SERVICE_PrinterBusy (void)
* ����: ��ӡ��æµ
* ��ڲ���: ��

* ���ڲ���: 
* ˵��: 
****************************************************************************/	
void PDL_SERVICE_PrinterBusy  (void)
{

}



