#include "ReceiveBufferPro.h"
#include "PDL.h"
#include "macros.h"
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Include guided printer services only in the selected build.
 * 2. Keep normal printer compilation independent of the EMS module.
 * 3. Provide the saved-mask accessor for guided byte consumption.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
#include "../ems_test_code/ems_test_code.h"
#include "misc.h"
#endif

extern unsigned short	g_MotoAll;//����߲�����
extern _PDL		PRINTER_PDL ;

unsigned short g_ReceiveBusyFlag;//�������ݸ�����ָ��
extern unsigned short g_LedPFlag;

unsigned short g_judgeData;
extern unsigned short g_LPSStatus,g_PE_Standard;//ȱֽ�����״̬
extern PrintControl	s_PrinterMOTOPar;//��ӡ�������������
unsigned short g_ReturnBusy;
extern unsigned char  receive_bufer[BUFFERSIZE];
extern GetOrderPoint	s_PrintOrderstr;//ȡ����ṹ

unsigned short g_printChar;
	
#ifdef PRINTER_AND_USB
void returnstatus(unsigned char flag);
#endif
extern PrintrConfig	s_PrintrConfig;//��ӡ�����ò���
extern unsigned int FlowFlag;//������
unsigned short g_printLabFlag;
extern PrinterStruct	s_PrintParameters;//��ӡ������

extern unsigned short g_PaperType;
unsigned char (*PrinterCore)(void);

extern const unsigned short VolRUNTime[];
extern const unsigned short VolTHSTB[];
extern const unsigned short VolRUNPWM[];
extern const unsigned short VolFreeTime[];
extern const unsigned short VolTHSTB_2[];
extern const unsigned short VolTemAdd[];
extern const unsigned short VolTemSubb[];
unsigned short	g_receiveFlage;
	#ifdef PRINTER_LABEL
extern void FeedLabPaper(void);
#endif
extern void SetPrtintDataBaud(unsigned char baudvalue);
extern void SavePrinterConfig(void);
extern void ProKeySetModel(void);
// *******************************************************************************
extern void PrinterLPS(void);
extern unsigned short g_TimeOutFlag;
extern void RunFeedLabPaper(void);

unsigned int g_SaveDataToFlashAddr;//�洢���ݵĵ�ǰ��ַ
unsigned int g_GetDataFromFlashAddr;//��flash��ȡ���ݵĵ�ַ

unsigned int g_SaveDataOffset;//�洢���ݵĵ�ǰƫ����
unsigned int g_GetDataOffset;//�õ������ݵĵ�ǰƫ����

unsigned short g_InterFaceBufferCount;//�˿ڽ������ݻ��������յ������ݸ���

unsigned int 	Receive_count;
unsigned int	g_Receive_count;//���ݽ���
unsigned int	g_Order_count;//ȡ���������

unsigned int *p_OcAndGDAdr;//�õ����ݵ�ָ��

unsigned int *p_REAndSAcount;//�������ݸ�����ָ��

unsigned int *p_SaveDrREcount;//�洢���ݵ���������ƫ����

extern unsigned short	g_DumpReceiveFlage;

extern unsigned short gDelay1ms;
extern void  Delay1ms(unsigned short mdelay);
unsigned short 	g_ReturnStatusFlag;

void SetTestData(void);
extern void GetLabPaperSta(void);
/*******************************************************************************
* Function Name  :
* Description    : �������ݽ���
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DumpProReceiveData(unsigned char Rdata)
{
	unsigned char data0;

	data0 = (Rdata & 0xF0) >> 4;
	if(data0 < 0xA)
	{
		data0 += 0x30;
	}
	else
	{
		data0 += 0x37;
	}
	(*p_REAndSAcount)++;//�������õ������ݸ���
	receive_bufer[(*p_SaveDrREcount)++] = data0;
	(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;

	data0 = Rdata & 0x0F;
	if(data0 < 0xA)
	{
		data0 += 0x30;
	}
	else
	{
		data0 += 0x37;
	}
	(*p_REAndSAcount)++;//�������õ������ݸ���
	receive_bufer[(*p_SaveDrREcount)++] = data0;
	(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	(*p_REAndSAcount)++;//�������õ������ݸ���
	receive_bufer[(*p_SaveDrREcount)++] = 0x20;
	(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;

}
unsigned short g_ReturnEp;
#ifdef RD_TYPE_SERIAL
const unsigned char EnCodeDatList[]={
0x30,
0xB0,
0x10,
0xC0,
0x40,
0x70,
0xA0,
0x50,
0x80,
0x20,
0xE0,
0x60,
0x90,
0xD0,
0xF0,
0x00,
};

unsigned char EncodeReceiveDat(unsigned char dat)
{
	unsigned char i;
	i = dat & 0x0F;
	i = EnCodeDatList[i];
	return (dat ^ i);
}


unsigned char DecodeReceiveDat(unsigned char dat)
{
	unsigned char i;
	i = dat & 0x0F;
	i = EnCodeDatList[i];
	return (dat ^ i);
}
unsigned int g_ProTe485;

/*******************************************************************************
* Function Name  : USART1_IRQHandler  MPϵ�д�ӡ��ʹ�ô���1
* Description    : �������ݽ���
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
#ifdef PRINTER_TYPE_RS232
void RS232_USART_Handler(void)      //����1 �жϷ������
{

   unsigned char data,data2;
	
   //��ȡ����״̬
   while(PRINTER_PDL.RS232._IsRXFIFONotEmpty()) // read interrupt
   {
		data = PRINTER_PDL.RS232._ReceivedChar();
		if(s_PrintrConfig.m_PrintEnCode == 0xA123)	
		{
			data = DecodeReceiveDat(data);
		}
		g_judgeData = (g_judgeData << 8) | data;
		g_ProTe485 = (g_ProTe485 << 8) | data;
		if(g_judgeData == 0x1B76)
		{
			data2 = 0;
			if(g_LPSStatus < g_PE_Standard)
			{
				data2 |= 1; //����1��ʾȱֽ
			}
			if(s_PrinterMOTOPar.m_PrintEnd != ENABLE_VAR)
			{
				data2 |= 2;//=2��ʾ��ӡ����������
			}
			#ifdef RD_W2C1PRINTER
			if(GET_TAKE_PAPER)
			{
				data2 |= 8;
			}				
			#endif
			#ifdef TYPE_485
			
			g_ReturnStatusFlag = 0xA112;
			#endif
					
			PRINTER_PDL.RS232._WriteChar(data2);
			
			
			data = 0;
		}
		#ifdef NO_DUMP
		g_DumpReceiveFlage = 0;
		#endif
		
		if(g_DumpReceiveFlage == 0xAAAA)
		{
			DumpProReceiveData(data);
			return;
		}



#ifdef PRINTER_PROTOCOL
		
#ifdef PRINTER_PROTOCOL_9A9A		
		if(g_judgeData == 0x9A9A)
		{
			g_receiveFlage = 0xAAAA;
			data = 0;
		}
		if(g_judgeData == 0x9D9D)
		{
			g_receiveFlage = 0;
		}
#endif
#ifdef PRINTER_PROTOCOL_0355		
		
		if(g_judgeData == 0x0355)
		{
			g_receiveFlage = 0xAAAA;
			data = 0;
		}
		if(g_judgeData == 0x03AA)
		{
			g_receiveFlage = 0;
		}
#endif	


#ifdef PRINTER_PROTOCOL_1B392A3030		
		
		if(g_ProTe485 == 0x392A3030)
		{
			g_receiveFlage = 0xAAAA;
			data = 0;
		}
		if(g_ProTe485 == 0x392A3131)
		{
			g_receiveFlage = 0;
		}
#endif	





		
		if(g_receiveFlage == 0xAAAA)
#endif
		{
		//	Receive_count++;
		//	receive_bufer[g_Receive_count++] = data;
		//	g_Receive_count = g_Receive_count & MASK_DATA;

			(*p_REAndSAcount)++;//�������õ������ݸ���
			receive_bufer[(*p_SaveDrREcount)++] = data;
			(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
		}

		if (Receive_count > PRINTER_RECEIVE_L )
		{
			if(FlowFlag & 0x40)
			{
			//	if(GET_BUSY_S == 0)
				{
					//USART1->DR = 0x13;
					PRINTER_PDL.RS232._WriteChar(0x13);
				}
			}
			#ifndef TYPE_485
			//SET_H_BUSY_S;
			PRINTER_PDL.RS232._SetBusy();
			#endif
		}
		if(Receive_count < 1000)
		{
			if(FlowFlag & 0x40)
			{
				if(PRINTER_PDL.RS232._GetBusy() != 0)
				{
					//USART1->DR = 0x11;
					PRINTER_PDL.RS232._WriteChar(0x11);
				}
			}
			PRINTER_PDL.RS232._ClearBusy();
		}
   }
	 
}
#endif


void TTL_USART_Handler( unsigned char data)       //����1 �жϷ������
{


   //��ȡ����״̬
	g_ReturnEp = 0xA002;
  // if(PRINTER_PDL.TTL._RxInterruptStatus()) // read interrupt
   {
		//data = PRINTER_PDL.TTL._ReceivedChar();
		 if((FlowFlag & 0x30) == 0x30)
		 {
			 data &= 0x7F;
		 }
		if(s_PrintrConfig.m_PrintEnCode == 0xA123)	
		{
			data = DecodeReceiveDat(data);
		}
		g_judgeData = (g_judgeData << 8) | data;
		g_ProTe485 = (g_ProTe485 << 8) | data;

		if(g_DumpReceiveFlage == 0xAAAA)
		{
			DumpProReceiveData(data);
			return;
		}



#ifdef PRINTER_PROTOCOL
		
#ifdef PRINTER_PROTOCOL_9A9A		
		if(g_judgeData == 0x9A9A)
		{
			g_receiveFlage = 0xAAAA;
			data = 0;
		}
		if(g_judgeData == 0x9D9D)
		{
			g_receiveFlage = 0;
		}
#endif
#ifdef PRINTER_PROTOCOL_0355		
		
		if(g_judgeData == 0x0355)
		{
			g_receiveFlage = 0xAAAA;
			data = 0;
		}
		if(g_judgeData == 0x03AA)
		{
			g_receiveFlage = 0;
		}
#endif	


#ifdef PRINTER_PROTOCOL_1B392A3030		
		
		if(g_ProTe485 == 0x392A3030)
		{
			g_receiveFlage = 0xAAAA;
			data = 0;
		}
		if(g_ProTe485 == 0x392A3131)
		{
			g_receiveFlage = 0;
		}
#endif	





		
		if(g_receiveFlage == 0xAAAA)
#endif
		{
		//	Receive_count++;
		//	receive_bufer[g_Receive_count++] = data;
		//	g_Receive_count = g_Receive_count & MASK_DATA;

			(*p_REAndSAcount)++;//�������õ������ݸ���
			receive_bufer[(*p_SaveDrREcount)++] = data;
			(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
		}

		if (Receive_count > PRINTER_RECEIVE_L )
		{
			if(FlowFlag & 0x40)
			{
			//	if(GET_BUSY_S == 0)
				{
					//USART1->DR = 0x13;
					PRINTER_PDL.TTL._WriteChar(0x13);
				}
			}

		}
		if(Receive_count < 1000)
		{
			if(FlowFlag & 0x40)
			{
				if(PRINTER_PDL.TTL._GetBusy() != 0)
				{
					//USART1->DR = 0x11;
					PRINTER_PDL.TTL._WriteChar(0x11);
				}
			}
			PRINTER_PDL.TTL._ClearBusy();
		}
   }
}


#endif


//USB
	#ifdef PRINTER_AND_USB

unsigned char UsbBufer[2];
unsigned short PUSB_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) 
{
	unsigned short i;
	g_ReturnEp = 0xA003;
	for(i=0;i<len;i++)
	{
		Receive_count++;
		receive_bufer[(*p_SaveDrREcount)++] = dataBuffer[i];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;

	//	// MyPrintf("%02X ",dataBuffer[i]);
			
	}
	g_ReceiveBusyFlag = 0;
	//if (Receive_count > BUUFER_MAX_REC )
	if (Receive_count > PRINTER_RECEIVE_L )
	{
		
		g_ReceiveBusyFlag = 0xAAAA;
	}
	return g_ReceiveBusyFlag;
	
}
unsigned short PUSB_Dump_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) 
{
	unsigned short i;
	g_ReturnEp = 0xA003;
	for(i=0;i<len;i++)
	{

			DumpProReceiveData(dataBuffer[i]);
	
	}
	g_ReceiveBusyFlag = 0;
	//if (Receive_count > BUUFER_MAX_REC )
	if (Receive_count > PRINTER_RECEIVE_L )
	{
		
		g_ReceiveBusyFlag = 0xAAAA;
	}
	return g_ReceiveBusyFlag;
	
}


unsigned int sendcountfl;

void returnstatus(unsigned char flag)
{
  return;
//	if(flag)
//	{
//		if(sendcountfl & 0x200)
//		{
//			sendcountfl = 0;
//		}
//		else
//		{
//			return;
//		}
//	}


}
#endif
	#ifdef RD_TYPE_BT
unsigned short g_BTreceiveflag;
unsigned short g_BTJudge;

/*
Function name: unsigned short BT_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len)
Input parameter: unsigned char *dataBuffer,unsigned short len
Return type: unsigned short
Description:
-Receives Bluetooth data bytes
-Stores them into a circular receive buffer
-Detects a specific command sequence (0x1B76)
-Returns printer status back over Bluetooth
-Performs overflow and receive-length protection
(Receive BT data -> buffer it -> detect status command -> reply printer status)
*/
unsigned short BT_ReceiveNBytes (unsigned char *dataBuffer,unsigned short len) 
{
#ifdef DEBUG_BT_MESSAGE_ENABLE
     MyPrintf("*1-DB=%s,Len=%d\r\n",dataBuffer,len);  //DEBUG
 
#endif	
	unsigned short i;
	unsigned char data2,data;
	g_ReturnEp = 0xA004; //Sets a response endpoint / command ID used to indicate Bluetooth response channel
	for(i=0;i<len;i++)
	{//len is the number of received bytes //Process byte-by-byte
		Receive_count++;  //Count total received bytes
		//below line of code Store received byte into circular buffer
		receive_bufer[(*p_SaveDrREcount)++] = dataBuffer[i]; //dataBuffer[] contains received BT bytes
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA; //MASK_DATA forces the index to wrap around.This implements a ring (circular) buffer
//		if((*p_SaveDrREcount) > BUUFER_MAX_LEN)
//		{
//			(*p_SaveDrREcount) = 0;
//		}
#ifdef DEBUG_BT_MESSAGE_ENABLE  //3rd log//Debug Text (Kajal: 08 January 2025)
			// MyPrintf("dataBuffer[%d] = %02X\r\n",i,dataBuffer[i]);  //DEBUG
#endif
		//Shifts previous value left by 8 bits,Appends new byte at LSB,Always keeps last two bytes
		g_BTJudge = g_BTJudge << 8;
#ifdef DEBUG			//3rd log
     MyPrintf("i=%d & g_BTJudge<<8=%X --> ",i,g_BTJudge);	
#endif		
		g_BTJudge |= dataBuffer[i];
#ifdef DEBUG		//3rd log
		MyPrintf("i=%d & g_BTJudge=%X\r\n",i,g_BTJudge);
#endif		
		if(g_BTJudge == 0x1B76) //if this detected then,Bluetooth apps or drivers send this to check printer readiness before printing.
		{
			#ifdef DEBUG  //3rd log//Debug Text (Kajal: 08 January 2025)
			    MyPrintf("g_BTJudge MATCHED\r\n");
			#endif
			data2 = 0; //Initialize status byte.
			if(g_LPSStatus < g_PE_Standard) //Paper / error status
			{
				data2 |= 1; //����1��ʾȱֽ bit-0 = error / low paper
			}
			if(s_PrinterMOTOPar.m_PrintEnd != ENABLE_VAR) //Printer running status
			{
				data2 |= 2;//=2��ʾ��ӡ���������� // bit1 = printer busy
			}
			data = data2 | g_ReturnBusy;
			PRINTER_PDL.BT._ReturnNBytes(&data,1); //Sends 1 byte response back over Bluetooth.This is the Bluetooth status reply
		}
	
	}
	g_BTreceiveflag = 0; //Indicates receive processing complete
	//if (Receive_count > BUUFER_MAX_REC )
	if (Receive_count > PRINTER_RECEIVE_L ) //Receive length overflow protection
	{
		//If received data exceeds allowed length then this flag sets
		g_BTreceiveflag = 0xAAAA; //Used to indicate receive buffer overflow
	}
	#ifdef DEBUG_BT_MESSAGE_ENABLE //3rd Log//Debug Text (Kajal: 08 January 2025)
		   MyPrintf("g_BTreceiveflag = %04x\r\n",g_BTreceiveflag);
			 BT_CONFIGURATION_DATA();
	#endif
	return g_BTreceiveflag; //Used to indicate receive buffer overflow
	
}
unsigned short BT_ReceiveDumpNBytes (unsigned char *dataBuffer,unsigned short len) 
{
	unsigned short i;
	unsigned char data2,data;
	g_ReturnEp = 0xA004;
	for(i=0;i<len;i++)
	{
		

			DumpProReceiveData(dataBuffer[i]);
	
		
		
		
//		Receive_count++;
//		receive_bufer[(*p_SaveDrREcount)++] = dataBuffer[i];
//		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;

		
		g_BTJudge = g_BTJudge << 8;
		g_BTJudge |= dataBuffer[i];
		if(g_BTJudge == 0x1B76)
		{
			data2 = 0;
			if(g_LPSStatus < g_PE_Standard)
			{
				data2 |= 1; //����1��ʾȱֽ
			}
			if(s_PrinterMOTOPar.m_PrintEnd != ENABLE_VAR)
			{
				data2 |= 2;//=2��ʾ��ӡ����������
			}
			data = data2 | g_ReturnBusy;
			PRINTER_PDL.BT._ReturnNBytes(&data,1);
		}
	
	}
	g_BTreceiveflag = 0;
	//if (Receive_count > BUUFER_MAX_REC )
	if (Receive_count > PRINTER_RECEIVE_L )
	{
		
		g_BTreceiveflag = 0xAAAA;
	}
	return g_BTreceiveflag;
	
}



#endif
#define WORKE_TYPE_CONTINUE		1//
#define WORKE_TYPE_CON_LAB		0//
const char MODDE_PR1[]={"Work Mode:Continue\r\n\r\n\r\n\r\n"};
const char MODDE_PR2[]={"Work Mode:Label\r\n\r\n\r\n\r\n"};

void SetprinterType(unsigned short mtypedd)
{
	char * psetr;
	short i;
	

	
	switch(mtypedd & 1 )
		{
			
			case WORKE_TYPE_CONTINUE:
						psetr = (char *)MODDE_PR1;
				break;
			case WORKE_TYPE_CON_LAB:
					psetr = (char *)MODDE_PR2;
				break;
		}	

		i = 0;
		while(psetr[i])
		{
			(*p_REAndSAcount)++;//�������õ������ݸ���
			receive_bufer[(*p_SaveDrREcount)++] = psetr[i++];
			(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
		}	
	
	
}

/*
4.13v     800    3,32
4.04v     900    3,132
3.99v			900
3.94v			900
3.89v			1000	3,232
3.84v			1000
3.80v			1000
3.75v			1000
3.72v			1000
3.68v			1000
3.66v			1100		4,76
3.64v			1100
3.61v			1100
3.60v			1100
3.59v			1300		5,20
3.57v			1300
3.55v			1400		5,120
3.53v			1500		5,220
3.52v			1500
3.49v			1500
3.47v			1500
3.44v			1500
3.41v			1600		6,64
3.35v			1800		7,8
3.33v			2400    9,96


3.95 ���� �ٷ�֮66% -- 100% ��ʾ3��
3.74 ����  �ٷ�֮33% -- 66%  ��ʾ 2��
3.62  ���� �ٷ�֮0% ---- 33%  ��ʾ 1��
3.62  ���� ��˸��ʾ
3.44   ���� �Զ��ػ�


 
*/	
extern unsigned short g_PowerVol;

/*
3.50v  0x2000
4.00v  0x1000
4.50v  0xB00
5.00v  0x680
5.50v  0x400		
6.00v  0x280		
6.50v  0x200		
7.00v  0x180
7.50v  0x140
8.00v  0x110
8.50v  0x0F0
*/	

unsigned short CalStbTime(void)
{
	//����̶���ѹΪ5.7V
	return 0x200;
	return 0x300;
}
/****************************************************************************
* ��������unsigned char PrinterCore()
* ��  �ܣ�ȡ����.�ȴ�����,ȱֽ,������ֽ
*
* ˵  �������صõ��Ļ�����������
*			unsigned char GetdataPos   �ӻ�����ȡ���ݻ��Ǵӱ���ض��ĵط�ȡ����
*			pSpecialposition �õ��ر����ݵĻ�����

PRO_PRINT_END_TYPE,PRO_PRINT_HEAD_TYPE
****************************************************************************/
extern void SetSelftestData(void);
void SetDumpData(void);
extern unsigned short g_CurrentVol,g_TMIndex;
extern unsigned int gPowerOFFCount;
extern unsigned short  g_KeyTimeOutFlag;

extern unsigned short g_PaperOutAD,g_PaperGapAD;
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Declare the shared paper conversion for guided idle refresh.
 * 2. Refresh the cached ADC value before conversion.
 * 3. Keep the declaration out of other builds.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
extern unsigned short GetPaper(void);
#endif

unsigned char g_ProHeadBuf[2048];
extern unsigned int g_SetModel1ms;
extern unsigned short g_SetModelFlag;
unsigned int gTimer_Print;
extern	unsigned short g_pinrtStb;
extern unsigned char g_SelfRunFlag;//�Լ����б�־
/*
 * Function name    : PrinterCore_RAM
 * Return Value     : unsigned char | Printer byte, or 0 on guided cancellation
 * Input Parameters : None
 * Local Variables  : unsigned short count, U8 m_OrderData, m_KeyValue,
 *                    guided uint8_t l_idlePowerCleaned, uint32_t l_primask
 * Global Variables : Receive buffer, motor status, paper sensors, printer PDL
 * Description      : Consume RAM printer bytes and service guided idle waits.
 * Hardware Limits  : Refresh sensors and watchdog while idle; do not cut power
 *                    until stop, print-end and inactive-motor flags agree.
 */
unsigned char PrinterCore_RAM(void)
{
	//unsigned int VoltagCalTemp;
	unsigned short count;
	U8	m_OrderData,m_KeyValue;
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Track cleanup only for this idle wait.
 * 2. Wait for the previous motor cycle to finish.
 * 3. Do not repeat the power sequence while waiting for a key.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	uint8_t l_idlePowerCleaned = 0U;
#endif
//	unsigned int SendAddr;	
//	unsigned char data;


PrinterCore_loop:
//	PrinterLPS();
	if (s_PrintOrderstr.m_GetdataPos == 0)
	{
		
		s_PrintOrderstr.m_DataFlag = 0;
		if(Receive_count == 0)
		{

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Keep production idle indicators and flow control out of EMS.
 * 2. Leave serial callbacks disconnected.
 * 3. Refresh only the internal print job below.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
			PRINTER_PDL.SERVICE._PrinterIdle();

			PRINTER_PDL.SYS._LED_Stauts_OFF();

			#ifdef RD_TYPE_SERIAL
			if((FlowFlag & 0x40) != 0)  //Initial FlowFlag = 6 --> 6&0x40 = 0 so this loop not execute
			{
				//SendChar(0x11);
				PRINTER_PDL.RS232._SendChar(0x11);
				PRINTER_PDL.TTL._SendChar(0x11);
			}
			#endif

			m_KeyValue = 0;

			
			
			

			//*****************************
#endif
			while(Receive_count == 0)
			{

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Service the watchdog and sensors while waiting.
 * 2. Disable drive power only after the motor stops.
 * 3. Run the guided sequence before waking the printer.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
				if (l_idlePowerCleaned == 0U &&
					s_PrinterMOTOPar.m_StopPrint == ENABLE_VAR &&
					s_PrinterMOTOPar.m_PrintEnd == ENABLE_VAR &&
					s_PrinterMOTOPar.m_In_printing != ENABLE_VAR)
				{
					PRINTER_PDL.SYS._STB_ALL_CLEAR();
					PRINTER_PDL.SYS._Drive_Power_DIS();
					PRINTER_PDL.SYS._POWER_DIS();
					l_idlePowerCleaned = 1U;
				}
				PRINTER_PDL.SYS._WDG_ReloadCounter();
				g_PowerVol = PRINTER_PDL.ADC._GetDriveVoltage();
				g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
				g_LPSStatus = GetPaper();
				g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();
				if (EMS_RunTestSequence() != 0U)
				{
					return 0U;
				}
				if (Receive_count != 0U)
				{
					g_CurrentVol = PRINTER_PDL.SYS._GetCurVoltageLevel();
				}
#else
				count = count;
				
			
				
				#ifdef PRINTER_AND_USB
				if(g_ReceiveBusyFlag == 0xAAAA)  //This is used to receive data buffer from USB
				{
					g_ReceiveBusyFlag = 0;
					PRINTER_PDL.USB._ReceiveEPValid();
				}
				#endif
				

				if(s_PrinterMOTOPar.m_StopPrint == ENABLE_VAR)  //This loop executes initially which disable the PWR_Key disable & fetch the Current voltage level
				{
					PRINTER_PDL.SYS._Drive_Power_DIS(); //Printer power Key PC12 disable (main power)

					if(gPowerOFFCount > 10000)//When power ON key detected in printer ON state, then after
					{
						//����10s��ʼ����ѹ
						//��⵱ǰ��ѹ
						g_CurrentVol = PRINTER_PDL.SYS._GetCurVoltageLevel();	
					}
		
				}
				//g_PaperOutAD = PRINTER_PDL.ADC._GetRefPhotoelectric(); Addition: add below lines of code into else part
				g_PowerVol = PRINTER_PDL.ADC._GetDriveVoltage();	
				g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();  //Paper detection at power ON
				g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();			
				
				
				
				
				
				#ifdef PRINTER_AND_USB
				returnstatus(1);
				#endif
				PrinterLPS();   //Paper detection loop verification
				PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
//				if(g_DumpReceiveFlage == 0xAAAA)
//				{
//					ProKeySetModel();
//					continue;
//				}
//				else
				{
					#ifdef PRINTER_LABEL
					if((PRINTER_PDL.SYS._Get_Plus_LF() & 1) == 1)
					{
						m_KeyValue++;

						__SETPRIMASK();
						g_SetModel1ms = 0;
						g_KeyTimeOutFlag = 0;
						__RESETPRIMASK();
					}
					if(g_SetModel1ms > 8000)
					{
						if(g_SetModelFlag)
						{
							g_SetModelFlag = 0;
						}
					}
					if(PRINTER_PDL.SYS._GetKey_LF()== 0)
					{
						g_KeyTimeOutFlag = 0;
					}
					if(PRINTER_PDL.SYS._GetKey_LF())
					{
						//��ʾ����̧������
						if(g_KeyTimeOutFlag > 500)
						{
							if((m_KeyValue == 1) && (g_SetModelFlag != 0xA578))
							{
								m_KeyValue = 0;
								
								if(g_PaperType)
								{
								//	while(PRINTER_PDL.SYS._GetKey_LF() == 0)
									{
										PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
										{//��ͨ��ӡ��ֽģʽ
												PRINTER_PDL.SYS._Drive_Power_EN();
												PRINTER_PDL.MOTO._MotoRun_RW(&g_MotoAll,320);
												PRINTER_PDL.SYS._Drive_Power_DIS();
										}
									}						
								}
								else
								{
										RunFeedLabPaper();
								}
							}
							#if PRINTER_LABEL
							else if((m_KeyValue == 1) && (g_SetModelFlag == 0xA578))
							{

								switch(s_PrintrConfig.m_InterFace & 1)
								{
									
									case WORKE_TYPE_CONTINUE:
											s_PrintrConfig.m_InterFace = WORKE_TYPE_CON_LAB;
										break;
									case WORKE_TYPE_CON_LAB:
											s_PrintrConfig.m_InterFace = WORKE_TYPE_CONTINUE;
										break;
								}
								SavePrinterConfig();		
								SetprinterType(s_PrintrConfig.m_InterFace);
								g_PaperType = s_PrintrConfig.m_InterFace;
								m_KeyValue = 0;
							}							
							else if(m_KeyValue == 3)
							{
								//�궨
								m_KeyValue = 0;
								GetLabPaperSta();
							}								
							else if(m_KeyValue == 5)
							{
								//�л���ǩģʽ
								m_KeyValue = 0;
								g_SetModelFlag = 0xA578;
								SetprinterType(s_PrintrConfig.m_InterFace);
							}									
							#endif
							m_KeyValue = 0;
						}
					}						
					#else
					//========================================
					if(g_SelfRunFlag == 0xAA)  //This flag does not reset again so after selftest print finished, by presseing K2 does not rotate motor 
					{
						if((PRINTER_PDL.SYS._Get_Plus_LF() & 1) == 1)
						{
							m_KeyValue++;
							__SETPRIMASK();
							g_KeyTimeOutFlag = 0;
							__RESETPRIMASK();
						}						
						if(PRINTER_PDL.SYS._GetKey_LF())
						{
							//��ʾ����̧������  indicates the key has been released
							if(g_KeyTimeOutFlag > 500) //Key Hold Time Check (Long Press Detection)
							{	
								if(m_KeyValue > 9) //Number of repeated key events.if Long press  AND  m_KeyValue > 9,then Enter Dump / Debug Receive Mode
								{
									g_DumpReceiveFlage = 0xAAAA;  //Enable a special mode. dump mode active
									    //Normal receive handlers are replaced by dump-mode handlers
						 			PRINTER_PDL.USB._ReceiveNBytes = PUSB_Dump_ReceiveNBytes;
									PRINTER_PDL.BT._ReceiveNBytes = BT_ReceiveDumpNBytes;									
									SetDumpData(); //Initializes or prepares dump data
								}
								m_KeyValue = 0; //Clears key state
								
								
							}
						}							
					}
#ifdef VALIDATION_TEST_CODE_CR1					
					else if(g_K2_Event == K2_EVT_DOUBLE_TAP)
					{
#ifdef DEBUG	 //2nd_Debug
		MyPrintf("Double Tap Selftest Print Start\r\n");
#endif						
						g_K2_Event = K2_EVT_NONE;
						SetSelftestData(); 
					} 
#endif					
					else
					{						
						count = 0;
						#ifdef EMS_VENDOR_TEST_CODE     //(Modification to measure Test point TP1 & TP2: Kajal (06 Dec 2025)
						
							PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
							PRINTER_PDL.SYS._POWER_EN();  //Set PA11 LOW to enable (Default state of this pin is Active HIGH)
							PRINTER_PDL.SYS._Drive_Power_EN();  //Set PC12 HIGH (default set to LOW)
						
						#endif
						
						#ifdef Actual_Code
						if(PRINTER_PDL.SYS._GetKey_LF() == 0)  //PC9(If k2 is low then power EN only, deive pw en 
						{
							PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
						

							{//��ͨ��ӡ��ֽģʽ
									PRINTER_PDL.SYS._POWER_EN();  //Set PA11 LOW to enable (Default state of this pin is Active HIGH)
									PRINTER_PDL.SYS._Drive_Power_EN();  //Set PC12 HIGH (default set to LOW)
									while(PRINTER_PDL.SYS._GetKey_LF() == 0) //when K2 is pressed then 50-step sequence keeps repeating & motor keeps running.
									{
										PRINTER_PDL.MOTO._MotoRun_RW(&g_MotoAll,50);
									}
									PRINTER_PDL.SYS._Drive_Power_DIS();   //Disable PC12 by making PIN HIGH 
									PRINTER_PDL.SYS._POWER_DIS();   //Disable PA11 by making PIN HIGH
							}
	//						count++;
	//						if(count > 4)
	//						{
	//							SetSelftestData();
	//							break;
	//						}						
							
						}
						#endif
					}
					#endif
				}
				if(s_PrinterMOTOPar.m_StopPrint == ENABLE_VAR) //If printing stops, clear all strobe signals and disable PA11 by setting the pin to a HIGH state.
				{
					PRINTER_PDL.SYS._STB_ALL_CLEAR();//�������
					
					#ifndef EMS_VENDOR_TEST_CODE//(Modification to measure Test point TP1 & TP2: Kajal (06 Dec 2025)
				   	 PRINTER_PDL.SYS._POWER_DIS();  // Changes done for Vendor test code
					#endif
					
					#ifdef TYPE_485	
					
					if(g_ReturnStatusFlag == 0xA112)
					{
							g_ReturnStatusFlag = 0;
						//PrinterBusy();
						PRINTER_PDL.RS232._SetBusy();
						Delay1ms(5);
						data = 0;
						if(g_LPSStatus < g_PE_Standard)
						{
							data |= 1; //����1��ʾȱֽ
						}
						if(s_PrinterMOTOPar.m_PrintEnd != ENABLE_VAR)
						{
							data |= 2;//=2��ʾ��ӡ����������
						}
						
						PRINTER_PDL.RS232._SendChar(0x1B);
						PRINTER_PDL.RS232._SendChar(0x76);
						PRINTER_PDL.RS232._SendChar(data);
						Delay1ms(5);
						//PrinterIdle();
						PRINTER_PDL.RS232._ClearBusy();
						
					}
					
					#endif						
				}
#endif
			}   //while() ends

	//		printf("Vol-1:%d\r\n",g_CurrentVol);	
	//		printf("Vol-2:%d\r\n",g_CurrentVol);
			g_pinrtStb =	CalStbTime();
			s_PrintParameters.m_CurMotoRunTime = VolRUNTime[g_CurrentVol] - 100;//�õ���ǰ��ѹ�������ʱ��
			s_PrintParameters.m_PrHeadHottime = VolTHSTB[g_CurrentVol] - 100;//�õ�����ֵ
			if(s_PrintrConfig.m_SoftwarePart == 2)
			{
				s_PrintParameters.m_PrHeadHottime = VolTHSTB_2[g_CurrentVol];//�õ�����ֵ
			}				
			s_PrintParameters.m_CurMotoPWM = VolRUNPWM[g_CurrentVol] - 100;//�õ���ǰ��ѹ���PWMֵ
			s_PrintParameters.m_CurFreeTime = VolFreeTime[g_CurrentVol];//�õ���ǰ��ѹ����ֽ����ʱ��
			//*****************************
			gPowerOFFCount = 0; //���յ����ݹػ�ʱ������
			

			
			if(PRINTER_PDL.SYS._GetCurTemperatureLevel() < 4)
			{
				//�¶ȹ��� �ӳ�2s
				
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Preserve the original temperature delay.
 * 2. Check for abort during each millisecond.
 * 3. Return control to the parser on cancellation.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
				for (count = 0U; count < 2000U; ++count)
				{
					PRINTER_PDL.SYS._WDG_ReloadCounter();
					g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
					g_LPSStatus = GetPaper();
					if (EMS_RunTestSequence() != 0U)
					{
						return 0U;
					}
					Delay1ms(1);
				}
#else
				Delay1ms(2000);
#endif
				
			}
			PRINTER_PDL.SYS._POWER_EN();
			for(m_OrderData=0;m_OrderData<0xFF;m_OrderData++)
			{
				PRINTER_PDL.SYS._Drive_Power_Trig();  //PRT_PWR_EN pin HIGH (GPIO44 PC12)
			}			
	
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Retain the print power settling time.
 * 2. Monitor the abort request throughout wake-up.
 * 3. Keep the watchdog serviced.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
			for (count = 0U; count < 500U; ++count)
			{
				PRINTER_PDL.SYS._WDG_ReloadCounter();
				g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
				g_LPSStatus = GetPaper();
				if (EMS_RunTestSequence() != 0U)
				{
					return 0U;
				}
				Delay1ms(1);
			}
#else
			Delay1ms(500);
#endif
			#ifdef PRO_PRINT_HEAD_TYPE 
			if(s_PrintOrderstr.m_GetdataPos)
			{
				goto PrinterCore_loop;
			}
			
			#endif

	
		}  //if() ends of receive count == 0
//	SaveDataToFlash();
		if(Receive_count != 0)  //Modification: This if can be go in if-else ladder
		{
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Consume one byte under interrupt protection.
 * 2. Restore the saved interrupt mask.
 * 3. Keep the original ring index update.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
			{
				uint32_t l_primask = get_primask();
				__SETPRIMASK();
				Receive_count--;
				if (l_primask == 0U)
				{
					__RESETPRIMASK();
				}
			}
#else
			__SETPRIMASK();   // ʹ�ܴ���1�ж�
			Receive_count--;
			__RESETPRIMASK();//��ֹ����1�ж�
#endif

			m_OrderData = receive_bufer[g_Order_count++];
			g_Order_count &= MASK_DATA;

		//	UART_SendData(UART0,	m_OrderData);
			g_ReturnBusy =0;
			if(Receive_count < PRINTER_RECEIVE_L)
			{
				g_ReturnBusy &= 0xFB;
				
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Leave USB endpoints disconnected.
 * 2. Consume only internal RAM bytes.
 * 3. Preserve normal endpoint flow control outside EMS.
 */
#if defined(PRINTER_AND_USB) && !defined(PSF20_EMS_TEST_CODE_V1_0)
				if(g_ReceiveBusyFlag == 0xAAAA)
				{
					g_ReceiveBusyFlag = 0;
					PRINTER_PDL.USB._ReceiveEPValid();
				}
				#endif		



				
			}
		}
		else
		{
			goto PrinterCore_loop;
		}
	}
	else
	{
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Reject special input in guided mode.
 * 2. Do not advance the external data pointer.
 * 3. Signal cancellation to the parser.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
		return 0U;
#else
		m_OrderData = *s_PrintOrderstr.pSpecialposition++;
		s_PrintOrderstr.m_GetdataPos--;
		s_PrintOrderstr.m_DataFlag = 0xff;
#endif
		
	}
	return m_OrderData;
}


extern unsigned short gTimer_1ms;
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Reuse the established RAM reader for guided internal jobs.
 * 2. Return cancellation separately from valid byte data.
 * 3. Keep the PrinterCore_RAM signature available to shared callers.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
/*
 * Function name    : EMS_ReadPrintByte
 * Return Value     : uint8_t | 1 for a valid byte, 0 for cancellation
 * Input Parameters : uint8_t *l_byte
 * Local Variables  : unsigned char l_data
 * Global Variables : Existing RAM printer state through PrinterCore_RAM
 * Description      : Read one internal RAM byte without fabricating data.
 * Hardware Limits  : PrinterCore_RAM may wait for paper and service printer timing.
 */
uint8_t EMS_ReadPrintByte(uint8_t *l_byte)
{
	unsigned char l_data;

	if (l_byte == 0)
	{
		return 0U;
	}
	l_data = PrinterCore_RAM();
	if (l_data == 0U)
	{
		return 0U;
	}
	*l_byte = (uint8_t)l_data;
	return 1U;
}
#endif

unsigned char PrinterCore_USART1(unsigned char * ScanDat)
{
	PRINTER_PDL.SYS._WDG_ReloadCounter();
	if (Receive_count == 0)
	{
		if(g_ReceiveBusyFlag == 0xAAAA)
		{
			g_ReceiveBusyFlag = 0;
			PRINTER_PDL.USB._ReceiveEPValid();
		}	
		return 0;
	}
	if(Receive_count != 0)
	{
		__SETPRIMASK();
		Receive_count--;
		__RESETPRIMASK();
		*ScanDat = receive_bufer[g_Order_count++];
		g_Order_count &= MASK_DATA;

		 if(Receive_count < 1000)
		 {
				if(g_ReceiveBusyFlag == 0xAAAA)
				{
					g_ReceiveBusyFlag = 0;
					PRINTER_PDL.USB._ReceiveEPValid();
				}	

		 }
	}
	else
	{
		return 0;
	}
	return 1;
}
unsigned char GetUpdata(unsigned char * p_dat)
{
	unsigned char i;
	__SETPRIMASK();
	gTimer_1ms = 0;
	__RESETPRIMASK();
	while(gTimer_1ms < 1000)
	{
		i = PrinterCore_USART1(p_dat);
		if(i)
		{
			break;
		}
	}
	return i;
}


/****************************************************************************
* ��������unsigned char PrinterCore()
* ��  �ܣ�ȡ����.�ȴ�����,ȱֽ,������ֽ
*
* ˵  �������صõ��Ļ�����������
*			unsigned char GetdataPos   �ӻ�����ȡ���ݻ��Ǵӱ���ض��ĵط�ȡ����
*			pSpecialposition �õ��ر����ݵĻ�����
****************************************************************************/
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Use the RAM reader exclusively for internal jobs.
 * 2. Remove the flash reader entry to the legacy key menu.
 * 3. Preserve the original flash path in production.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
unsigned char PrinterCore_Flash(void)
{

	U8	m_OrderData;

	unsigned short i;
PrinterCore_loop:
	PrinterLPS();
	if (s_PrintOrderstr.m_GetdataPos == 0)
	{

		s_PrintOrderstr.m_DataFlag = 0;
		if (((*p_REAndSAcount) == 0) && (Receive_count == 0))
		{

			PRINTER_PDL.SERVICE._PrinterIdle();

			PRINTER_PDL.SYS._LED_Stauts_OFF();
	
			#ifdef RD_TYPE_SERIAL
			if((FlowFlag & 0x40) != 0)
			{
				//SendChar(0x11);
				PRINTER_PDL.RS232._SendChar(0x11);
				PRINTER_PDL.TTL._SendChar(0x11);
			}
			#endif
			//*****************************
			while(((*p_REAndSAcount) == 0) && (Receive_count == 0))
			{
				#ifdef PRINTER_AND_USB
				if(g_ReceiveBusyFlag == 0xAAAA)
				{
					g_ReceiveBusyFlag = 0;
						PRINTER_PDL.USB._ReceiveEPValid();
				}
				#endif
				#ifdef RD_OEMPRINTER
				if(s_PrinterMOTOPar.m_StopPrint == ENABLE_VAR)
				{
					SET_L_POWER;//�ر�������Դ
				}
				#endif
				#ifdef RD_INDEP_CONTROL
				if(s_PrinterMOTOPar.m_StopPrint == ENABLE_VAR)
				{
					SET_L_POWER;//�ر�������Դ
				}
				#endif
				PrinterLPS();
				PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
				#ifdef PRINTER_AND_USB
				returnstatus(1);
				#endif
				if(g_DumpReceiveFlage == 0xAAAA)
				{
					ProKeySetModel();
					continue;
				}
				else

				{
					while(PRINTER_PDL.SYS._GetKey_LF() == 0)
					{
						PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
#ifdef DEBUG   //4th Log
						if(s_PrintrConfig.m_PrintLabFlage == LABEL_PR_DIS)
						{
								PRINTER_PDL.SYS._Drive_Power_EN();
								PRINTER_PDL.MOTO._MotoRun_RW(&g_MotoAll,100);
								PRINTER_PDL.SYS._Drive_Power_DIS();
						}
#else						
						if(s_PrintrConfig.m_PrintLabFlage == LABEL_PR_EN)
						{//��ǩ��ӡģʽ
								#ifdef PRINTER_LABEL
							if(g_PaperType == 0)
							{
								RunFeedLabPaper();
							}
							else
								#endif
							{
								PRINTER_PDL.SYS._Drive_Power_EN();
								PRINTER_PDL.MOTO._MotoRun_RW(&g_MotoAll,100);
								PRINTER_PDL.SYS._Drive_Power_DIS();
							}
						}
						else
						{//��ͨ��ӡ��ֽģʽ
							PRINTER_PDL.SYS._Drive_Power_EN();
							PRINTER_PDL.MOTO._MotoRun_RW(&g_MotoAll,100);
							PRINTER_PDL.SYS._Drive_Power_DIS();
						}
#endif						
					}
				}
				if(s_PrinterMOTOPar.m_StopPrint == ENABLE_VAR)
				{
					PRINTER_PDL.SYS._STB_ALL_CLEAR();//�������
					#ifdef TYPE_485	
					
					if(g_ReturnStatusFlag == 0xA112)
					{
							g_ReturnStatusFlag = 0;
						//PrinterBusy();
						PRINTER_PDL.RS232._SetBusy();
						Delay1ms(5);
						data = 0;
						if(g_LPSStatus < g_PE_Standard)
						{
							data |= 1; //����1��ʾȱֽ
						}
						if(s_PrinterMOTOPar.m_PrintEnd != ENABLE_VAR)
						{
							data |= 2;//=2��ʾ��ӡ����������
						}
						
						PRINTER_PDL.RS232._SendChar(0x1B);
						PRINTER_PDL.RS232._SendChar(0x76);
						PRINTER_PDL.RS232._SendChar(data);
						Delay1ms(5);
						//PrinterIdle();
						PRINTER_PDL.RS232._ClearBusy();
						
						
					}
					
					#endif						
				}
			}
			i = PRINTER_PDL.SYS._GetCurVoltageLevel();
									
			s_PrintParameters.m_CurMotoRunTime = VolRUNTime[i] - 100;//�õ���ǰ��ѹ�������ʱ��
			s_PrintParameters.m_PrHeadHottime = VolTHSTB[i] - 200;//�õ�����ֵ
			if(s_PrintrConfig.m_SoftwarePart == 2)
			{
				s_PrintParameters.m_PrHeadHottime = VolTHSTB_2[i];//�õ�����ֵ
			}
			s_PrintParameters.m_CurMotoPWM = VolRUNPWM[i] - 100;//�õ���ǰ��ѹ���PWMֵ
			s_PrintParameters.m_CurFreeTime = VolFreeTime[i];//�õ���ǰ��ѹ����ֽ����ʱ��
			//*****************************
			for(m_OrderData=0;m_OrderData<10;m_OrderData++)
			{
				PRINTER_PDL.SYS._Drive_Power_Trig();
			}

		}
		SaveDataToFlash();
		if(Receive_count != 0)
		{
			__SETPRIMASK();   // ʹ�ܴ���1�ж�
			Receive_count--;
			__RESETPRIMASK();//��ֹ����1�ж�
			//m_OrderData = receive_bufer[g_Order_count++];
			//g_Order_count &= MASK_DATA;
			m_OrderData = ReadByte((*p_OcAndGDAdr));
			(*p_OcAndGDAdr)++;
			(*p_OcAndGDAdr) &= ADDRPRO_AND;
			(*p_OcAndGDAdr) |= ADDRPRO_OR;

			g_ReturnBusy =0;
			if(Receive_count < PRINTER_RECEIVE_L)
			{
				g_ReturnBusy &= 0xFB;
			}
		}
		else
		{
			goto PrinterCore_loop;
		}
	}
	else
	{
		m_OrderData = *s_PrintOrderstr.pSpecialposition++;
		s_PrintOrderstr.m_GetdataPos--;
		s_PrintOrderstr.m_DataFlag = 0xff;
	}
	return m_OrderData;
}
#endif
/*********************************************************************************************************
** Function name:    unsigned short SaveDataToFlash(void)
** Descriptions:     ���ݶ˿ڽ��յ������ݶ��ٴ洢���ݵ�flash,ÿ�����дһҳ�����ݵ�flash��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned short SaveDataToFlash(void)
{
	
	unsigned short temp,com;
	if(s_PrintParameters.m_ReceiveBuffrWor != RECEIVE_FLASH)
	{
		return 0;//�����ݷ���
	}

	if((*p_REAndSAcount) == 0)
	{
		
		PRINTER_PDL.SERVICE._PrinterIdle();
		return 0;//�����ݷ���
	}
	temp = (*p_REAndSAcount);

	if(temp > 255)
	{
		//дһҳ���ݵ�flash��
		temp = 256;
	}

	com = 256 - (g_SaveDataToFlashAddr & 0xFF);//ʣ���д����ֽ���
#ifdef SAVE_DATA_FLASH_DEBUG	
	// MyPrintf("com=%X ",com);
#endif
#ifdef DEBUG_CODE_L1
    MyPrintf("com=%X\r\n",com);
#endif		
	if(temp <= com)
	{
		AT91F_WritenOrderBytes(g_SaveDataToFlashAddr,receive_bufer,temp);

		g_SaveDataToFlashAddr += temp;

		g_SaveDataToFlashAddr &= ADDRPRO_AND;
		g_SaveDataToFlashAddr |= ADDRPRO_OR;
	}
	else
	{
		AT91F_WritenOrderBytes(g_SaveDataToFlashAddr,receive_bufer,com);

		g_SaveDataToFlashAddr += com;

		g_SaveDataToFlashAddr &= ADDRPRO_AND;
		g_SaveDataToFlashAddr |= ADDRPRO_OR;

		AT91F_WritenOrderBytes(g_SaveDataToFlashAddr,receive_bufer,temp - com);

		g_SaveDataToFlashAddr += (temp - com);

		g_SaveDataToFlashAddr &= ADDRPRO_AND;
		g_SaveDataToFlashAddr |= ADDRPRO_OR;
	}
	//
	Receive_count += temp;
	__SETPRIMASK();
	(*p_REAndSAcount) -= temp;
	__RESETPRIMASK();//��ֹ����1�ж�
#ifdef DEBUG_CODE_L1
    MyPrintf("Ret_temp=%X\r\n",temp);
#endif
	return temp;

}





extern unsigned short g_PowerVol;
char TempStr[][4]=
{
"75"
"70",	
"65",	
"60",	
"55",	
"50",	
"45",	
"40",	
"35",	
"30",	
"25",	
"20",	
"15",	
"10",	
"5",		
"0",		
"-5",	
"-10",	
"-15",	
"-20",	
"-20",
"-20",
"-20",
"-20",
"-20",
};



void SetTestData(void)
{
	char buffer[512];
	char Temp[128];
	unsigned short i,len;
	memset(buffer,0,512);
	
	

	
	strcpy(buffer,"\r\n***************Star*************\r\n");
	memset(Temp,0,128);
	sprintf(Temp,"��ǰ��ѹ:%d mV\r\n",g_PowerVol);
	strcat(buffer,Temp);
	
	memset(Temp,0,128);
	sprintf(Temp,"�¶�����:%d \r\n",g_TMIndex);
	strcat(buffer,Temp);
	
	memset(Temp,0,128);
	sprintf(Temp,"��ǰ�¶�: < %s ��\r\n",TempStr[g_TMIndex]);
	strcat(buffer,Temp);
	
	strcat(buffer,"**************END***************\r\n\r\n\r\n\r\n");
	
	len = strlen(buffer);
	for(i=0;i<len;i++)
	{
		(*p_REAndSAcount)++;
		receive_bufer[(*p_SaveDrREcount)++] = buffer[i];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;						
	}	

}

















void SetDumpData(void)
{
	char buffer[128];
	unsigned short i,len;
	// MyPrintf((char *)"****Enter in SET DUMP DATA******\r\n");
	memset(buffer,0,128);
	strcat(buffer,"**************DUMP**************\r\n\r\n\r\n\r\n");
	len = strlen(buffer);
	for(i=0;i<len;i++)
	{
		(*p_REAndSAcount)++;
		receive_bufer[(*p_SaveDrREcount)++] = buffer[i];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;						
	}	

}


