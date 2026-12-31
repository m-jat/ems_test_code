#include "ParseESC.h"
#include "LabelPro.h"
#include "qrencode.h"  
#include "macros.h"

#ifdef PDF417_ENCODE_ENABLE
#include "pdf417lib.h"
#endif
extern const unsigned short UncodeCharList[];
extern  void ReadPrinterConfig(void);

extern unsigned short g_BarLen;
extern unsigned short g_BarCodeLen,g_BarCodeHigh,g_BarCodeHigh_Pro;
extern unsigned short g_BarCode_enable;
extern unsigned short g_BarCode_x,g_BarCode_y;
extern unsigned short g_BarCode_SpaceCount;
extern unsigned short g_BarCodeDegree;
extern unsigned short g_BarCharHigh;
extern unsigned short g_ReturnEp;
extern	unsigned short g_printChar;
extern unsigned short	g_MotoAll;//����߲�����
extern _PDL		PRINTER_PDL;

const U16 COM_P[]={0x67,0x67,0x67,0x1E,0x62,0x54,0x1D,0x53,0x5E,0x1E,0x53,0x5F,0x5D,0x00};
extern unsigned char  receive_bufer[BUFFERSIZE];

const U16 COM_P1[]={0x90,0xC6,0xA8,0x88,0xAB,0xD9,0xB3,0xB0,0x1A,0xED,0x91,0x91,0x9E,0x89,0xA8,0xB9,0x94,0xCF,0x94,0x94,0xB0,0xA2,0x9F,0xA6,0x9C,0x9C,0xB3,0xB0,0xAF,0xBE,0x99,0x8B,0xAB,0x9E,0x00};
extern unsigned int Receive_count;
extern unsigned int	g_Receive_count;//���ݽ���
extern unsigned short	m_GetData;//ȫ��order�Ĵ���
extern unsigned char	HTValue[20];//����ˮƽ���ֵ
extern unsigned char	HTCount;//ˮƽ���������
extern unsigned short	g_CalcPrintPos;//��ӡ���ݵ�ǰ��λ��
extern unsigned short*	p_IndexListData;//������Ԫ������ַ
extern unsigned short*	p_ListDataDot;//�������ַ�ͼ�εĴ��λ��
extern unsigned short*	p_MapCurListDataDot;//ͼ������ָ��λ��
unsigned short g_CurveCountFlag;
extern unsigned short g_CutterErr;
extern unsigned short g_DetPaperGapSpace;
extern	unsigned short g_DetPaperNoprint;
extern unsigned short g_NotStbFlag;
extern p_PrintListPar	p_ListPrease;//�����ṹָ��
extern PrinterStruct	s_PrintParameters;//��ӡ������
extern unsigned short	g_SavePrintPos;//��������
extern unsigned short	g_0D0AFlag;//0D0A��ӡ��־
extern const U32 CHAR_6X8_1[];
extern const U32 CHAR_6X8_2[];
extern PrintControl	s_PrinterMOTOPar;//��ӡ�������������
unsigned char 			g_HTCharSpace;//ˮƽ�������ֵ
unsigned char 			g_0D0AHigh;//�س���ֽ�߶�
unsigned char			m_UnicodeToGBK[2];//�洢unicode�ַ�
extern unsigned short	Buffer_Dataflash[36];
extern unsigned short	Buffer_CodeBar[BUFFER_SHORT_LENGTH];//���뻺����
extern const unsigned char chInvTable16[];
extern unsigned int Receive_count;
extern unsigned int	m_OrderSave;//����ȡ��ָ��
extern unsigned int	g_Order_count;//ȡ���������
extern unsigned short	g_SavePrintPos;//��������
extern unsigned short*	p_ListSave;//��������ָ��
extern unsigned short	m_SaverightPos;//�ҿ���
extern CodeBarCon		s_CodeBarCon;//������Ʋ���
unsigned short	m_Charhigh;//�ַ���
extern unsigned short	m_Wide;//�ַ���
extern unsigned short	m_len;//�������ݳ���

extern unsigned short	m_high;//�ַ���
extern unsigned short	m_charType;//�ַ�����
extern const U32 DiV_config[9];
extern unsigned short	g_mapCount;//ͼ�����ݼ�����
extern unsigned short	m_UPDown;//���¶���
unsigned short	m_CharDegree;//�ַ���ת�Ƕ�
unsigned short g_finishFlag;
extern unsigned short	g_DriverAFlag;//������ӡ��־
unsigned int	g_MAP_DRIVE;
unsigned short	m_CharCodeLow;//�ַ������8λ
int mapHigh;
extern unsigned int	g_THDeep;//���Ӽ���ֵ
extern unsigned short	g_alignType;//������ ���뷽ʽ
extern  void  PrinterParameterInt(void);
extern unsigned int *p_OcAndGDAdr;//�õ����ݵ�ָ��
extern unsigned int FlowFlag;//������
extern unsigned short	g_BufferSwitch;//�����������л���־
extern  PrintListPar		s_ListParmeter_A;//������A
extern  PrintListPar		s_ListParmeter_B;//������B
extern unsigned short * g_byModuleData;//ȫ������ָ��

unsigned short*	p_QRListDataDot;//�������ַ�ͼ�εĴ��λ��
extern  unsigned short g_printLabFlag;
unsigned short g_PaperType;
extern unsigned int g_sysTime;
//*****************************************************************************
#define NV_MAP_TEMP_BUFF	0x1E7000//������ʱ�洢�����ܹ�100K
#define TEMP_MAP_BUFF_ADDR	0x1A6000//�����洢��������16K

// #define ADDRPRO_OR	0x1B0000

#define NV_MAP_BUFF_ADDR		0x1CE000//�����洢��������150K
#define INT_CHAR_ADDR			0x1C0000//�洢�����ַ���
#define NV_MAP_LIST_ADDR		0x1AA000//NVλͼ��ַ������
#define DL_CHAR_ADDR			0x1AB000//�洢�Զ����ַ�
#define DL_CHIN_ADDR			0x1AC000//�洢�Զ��庺��

#define LIST_DATA_ADDR			0x1E7000//��������ѭ������
//#define DL_CHIN_ADDR			0x1AE000//����

//*****************************************************************************
unsigned int 	g_NVMapPrintAddr;//NVͼ�δ�ӡ��ʼ��ַ

unsigned int	NVMAP_SAVE_Addr[30];//NVMAP��ַ
unsigned int	NVMAP_TEMP_Addr[30];//NVMAP��ַ

unsigned int	g_MAP_ADDR_G;
unsigned short	NVMAP_WL_List[30];//NVMAP��ַ
unsigned int	m_GetDataAddrss;//�������ݴ�ŵ�ַ
//unsigned char	CharLib[100];//NVMAP��ַ
extern unsigned int   Erase_Sector;//������ʶ
unsigned short*	Buffer_writer_I;//[10];//���뻺���� ���Թ���

extern unsigned short	m_CharWide;//�ַ���
extern unsigned char 	CodeBarStr[40];
extern  GetOrderPoint	s_PrintOrderstr;//ȡ����ṹ
extern  unsigned short	m_GetData;

extern PrintrConfig	s_PrintrConfig;//��ӡ�����ò���

unsigned short	g_ThType;//��������
unsigned short g_cruve_arry[20];
unsigned short g_cruvefalg;
unsigned short	g_PrinterDip;//��ӡDIP
extern unsigned short g_ParTypeValue;

extern unsigned short* p_PrCon;//��ӡ������ָ��
extern void SavePrinterConfig(void);
extern void PrinterConfigInt(void);
extern unsigned char(*PrinterCore)(void);//�ⲿ����ĺ���ָ��

unsigned short	g_PrintListOrNorm;//�Ƿ��Ǵ�ӡ���������������
extern unsigned short	g_DumpReceiveFlage;




extern unsigned short	g_SpeedChoice;//���ô�ӡ�������ٶ�



extern unsigned short AD_Value[3];

extern unsigned int *p_OcAndGDAdr;//�õ����ݵ�ָ��

extern  unsigned int *p_REAndSAcount;//�������ݵ�ָ��
extern unsigned int *p_SaveDrREcount;//�洢���ݵ���������ƫ����
unsigned short g_PaperRunToOut;//��ֽ����
unsigned short g_CRCValue;//crcУ���
unsigned short g_CodePage;//�����ַ�����ҳ
unsigned short g_InternationChar;//�����ַ���
unsigned short	g_unicodeType;//unicode������
	#ifdef PRINTER_LABEL
extern void RunFeedLabPaper_order(void);
#endif


extern unsigned short g_QR_enable;
extern unsigned short g_QR_x,g_QR_y;
extern unsigned short g_QR_SpaceCount;
extern void  Delay1ms(unsigned short mdelay);
extern unsigned short g_Char24_17;

//  ****************************************************************************
unsigned char g_returnBuffer[16];
extern unsigned short g_ChineseEnco;
unsigned short utf8_to_GBK(unsigned char utf8[],unsigned short mlen);
unsigned short utf8FindByte(unsigned char utf8H);
//  ****************************************************************************

void ChangeBuffer(void)
{
	unsigned short data;
	unsigned short temp,i;

	for(i=0;i<BUFFER_SHORT_LENGTH;i++)
	{
		data = Buffer_CodeBar[i];

		temp = chInvTable16[data & 0xF];
		temp = temp << 4;
		data = data >> 4;

		temp |= chInvTable16[data & 0xF];
		temp = temp << 4;
		data = data >> 4;

		temp |= chInvTable16[data & 0xF];
		temp = temp << 4;
		data = data >> 4;

		temp |= chInvTable16[data & 0xF];

		Buffer_Dataflash[BUFFER_SHORT_LENGTH - 1 -i] = temp;
	}
}
/*******************************************************************************
  * @��������	UpdateCRC16
  * @����˵��   �����������ݵģãң�У��
  * @�������   crcIn
                byte
  * @�������   ��
  * @���ز���   �ãң�У��ֵ
*******************************************************************************/

unsigned short Update_CRC16(unsigned short crcIn, unsigned char byte)
{
    unsigned int crc = crcIn;
    unsigned int in = byte|0x100;
    do
    {
        crc <<= 1;
        in <<= 1;
        if (in&0x100)
            ++crc;
        if (crc&0x10000)
            crc ^= 0x1021;
    }
    while (!(in&0x10000));
    return crc&0xffffu;
}

unsigned short Cal_CRC16(unsigned char* pbuf, unsigned short mlen)
{
	unsigned short i,m_crc;
		m_crc = 0;
	for(i=0;i<mlen;i++)
	{
		m_crc = Update_CRC16(m_crc,pbuf[i]);
	}
	m_crc = Update_CRC16(m_crc,0);
	m_crc = Update_CRC16(m_crc,0);

	return m_crc;
	
}

/*********************************************************************************************************
** Function name:     unsigned unsigned int __ESC_Order(void)
** Descriptions:       ����ESC����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_Order(void)
{
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__ESC_Order\r\n");
#endif		
	unsigned int m_GetStatus;
	m_GetData = PrinterCore();//�õ���ӡ����
#ifdef DEBUG_CODE_L1
    MyPrintf("ESCm_GetData=%X\r\n",m_GetData);
#endif	
	switch(m_GetData)
	{
		case 0x20:	{m_GetStatus = __ESC_20_Order();}break;
		case 0x21:	{m_GetStatus = __ESC_21_Order();}break;
		case 0x23:	{m_GetStatus = __ESC_23_Order();}break;
		case 0x24:	{m_GetStatus = __ESC_24_Order();}break;

		case 0x27:	{m_GetStatus = __ESC_27_Order();}break;
		case 0x28:	{m_GetStatus = __ESC_28_Order();}break;
		case 0x29:	{m_GetStatus = __ESC_29_Order();}break;
		case 0x2A:	{m_GetStatus = __ESC_2A_Order();}break;
		case 0x2C:	{m_GetStatus = __ESC_2C_Order();}break;
		case 0x2D:	{m_GetStatus = __ESC_2D_Order();}break;
		case 0x2E:	{m_GetStatus = __ESC_2E_Order();}break;
		case 0x2F:	{m_GetStatus = __ESC_2F_Order();}break;

		case 0x31:	{m_GetStatus = __ESC_31_Order();}break;
		case 0x32:	{m_GetStatus = __ESC_32_Order();}break;
		case 0x33:	{m_GetStatus = __ESC_33_Order();}break;
		case 0x36:	{m_GetStatus = __ESC_36_Order();}break;
		case 0x37:	{m_GetStatus = __ESC_37_Order();}break;
		case 0x38:	{m_GetStatus = __ESC_38_Order();}break;
		
		case 0x39:	{m_GetStatus = __ESC_39_Order();}break;		
		
		case 0x3D:	{m_GetStatus = __ESC_3D_Order();}break;

		case 0x40:	{m_GetStatus = __ESC_40_Order();}break;
		case 0x44:	{m_GetStatus = __ESC_44_Order();}break;
		case 0x45:	{m_GetStatus = __ESC_45_Order();}break;
		case 0x47:	{m_GetStatus = __ESC_45_Order();}break;
		case 0x4A:	{m_GetStatus = __ESC_4A_Order();}break;
		case 0x4B:	{m_GetStatus = __ESC_4B_Order();}break;
		case 0x4C:	{m_GetStatus = __OrderReceive();}break;
		case 0x4D:	{m_GetStatus = __ESC_4D_Order();}break;
		
		case 0x51:	{m_GetStatus = __ESC_51_Order();}break;
		case 0x52:	{m_GetStatus = __ESC_52_Order();}break;
		case 0x55:	{m_GetStatus = __ESC_55_Order();}break;
		case 0x56:	{m_GetStatus = __ESC_56_Order();}break;
		case 0x57:	{m_GetStatus = __ESC_57_Order();}break;
		case 0x58:	{m_GetStatus = __ESC_58_Order();}break;
		case 0x5C:	{m_GetStatus = __ESC_5C_Order();}break;
		
		case 0x61:	{m_GetStatus = __ESC_61_Order();}break;
		case 0x63:	{m_GetStatus = __ESC_63_Order();}break;
		case 0x64:	{m_GetStatus = __ESC_64_Order();}break;
		case 0x66:	{m_GetStatus = __ESC_66_Order();}break;
		case 0x69:	{m_GetStatus = __ESC_69_Order();}break;
		case 0x6C:	{m_GetStatus = __ESC_6C_Order();}break;
		case 0x6D:	{m_GetStatus = __OrderReceive();}break;		
		case 0x6E:	{m_GetStatus = __ESC_6E_Order();}break;
		case 0x6F:	{m_GetStatus = __ESC_6F_Order();}break;

		case 0x70:	{m_GetStatus = __ESC_70_Order();}break;
		case 0x72:	{m_GetStatus = __ESC_72_Order();}break;
		case 0x73:	{m_GetStatus = __ESC_73_Order();}break;
		case 0x74:	{m_GetStatus = __ESC_74_Order();}break;
		case 0x76:	{m_GetStatus = __ESC_76_Order();}break;
		case 0x7B:	{m_GetStatus = __ESC_7B_Order();}break;		
		case 0x81:	{m_GetStatus = __ESC_81_Order();}break;
		case 0x82:	{m_GetStatus = __ESC_82_Order();}break;

		case 0xA0:	{m_GetStatus = __ESC_A0_Order();}break;

		case 0xBA:	{m_GetStatus = __ESC_BA_Order();}break;
		case 0xBB:	{m_GetStatus = __ESC_BB_Order();}break;
		case 0xBC:	{m_GetStatus = __ESC_BC_Order();}break;
		case 0xBD:	{m_GetStatus = __ESC_BD_Order();}break;
		case 0xBE:	{m_GetStatus = __ESC_BE_Order();}break;
		case 0xBF:	{m_GetStatus = __ESC_BF_Order();}break;
		default:
			m_GetStatus = PROCESS_IN_LOOP;
	}
	return m_GetStatus;//
}
/*********************************************************************************************************
** Function name:     unsigned unsigned int __FS_Order(void)
** Descriptions:       ����FS����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_Order(void)
{
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__FS_Order\r\n");
#endif		
	unsigned int m_GetStatus;
	m_GetData = PrinterCore();//�õ���ӡ����
#ifdef DEBUG_CODE_L1
    MyPrintf("FSm_GetData=%X\r\n",m_GetData);
#endif	
	switch(m_GetData)
	{
		case 0x04:	{m_GetStatus = __FS_04_Order();}break;
		case 0x21:	{m_GetStatus = __FS_21_Order();}break;
		case 0x26:	{m_GetStatus = __FS_26_Order();}break;
		case 0x2D:	{m_GetStatus = __ESC_2D_Order();}break;
		case 0x2E:	{m_GetStatus = __FS_2E_Order();}break;
		case 0x38:	{m_GetStatus = __FS_38_Order();}break;
		case 0x49:	{m_GetStatus = __FS_49_Order();}break;
		case 0x53:	{m_GetStatus = __FS_53_Order();}break;
		case 0x54:	{m_GetStatus = __FS_54_Order();}break;
		case 0x55:	{m_GetStatus = __FS_55_Order();}break;
		case 0x56:	{m_GetStatus = __FS_56_Order();}break;
		case 0x57:	{m_GetStatus = __FS_57_Order();}break;
		case 0x59:	{m_GetStatus = __FS_59_Order();}break;
		case 0x70:	{m_GetStatus = __FS_70_Order();}break;
		case 0x71:	{m_GetStatus = __FS_71_Order();}break;
		case 0x72:	{m_GetStatus = __FS_72_Order();}break;
		default:
			m_GetStatus = PROCESS_IN_LOOP;
	}
	return m_GetStatus;//
}


/*********************************************************************************************************
** Function name:     unsigned unsigned int __DC2_Order(void)
** Descriptions:       ����FS����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __DC2_Order(void)
{
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__DC2_Order\r\n");
#endif		
	unsigned int m_GetStatus;
	m_GetData = PrinterCore();//�õ���ӡ����
#ifdef DEBUG_CODE_L1
    MyPrintf("DC2m_GetData=%X\r\n",m_GetData);
#endif	
	switch(m_GetData)
	{
		case 0x01:	{m_GetStatus = __DC2_01_Order();}break;		
		case 0x08:	{m_GetStatus = __DC2_08_Order();}break;
		case 0x09:	{m_GetStatus = __DC2_09_Order();}break;
		case 0x11:	{m_GetStatus = __DC2_11_Order();}break;
		case 0x13:	{m_GetStatus = __DC2_13_Order();}break;
		case 0x21:	{m_GetStatus = __DC2_21_Order();}break;

			case 0x1E:	{m_GetStatus = __DC2_1E_Order();}break;
		case 0x1F:	{m_GetStatus = __DC2_1F_Order();}break;		

		case 0x40:	{m_GetStatus = __DC2_40_Order();}break;

		case 0x54:	{m_GetStatus = __DC2_54_Order();}break;
		
		case 0x6A:	{m_GetStatus = __DC2_6A_Order();}break;				
		case 0x6B:	{m_GetStatus = __DC2_6B_Order();}break;		
		case 0x6C:	{m_GetStatus = __GS_6C_Order();}break;
		case 0x6E:	{m_GetStatus = __GS_6E_Order();}break;		
		
		
		
		
		case 0xAA:	{m_GetStatus = __DC2_AA_Order();}break;
		case 0xAB:	{m_GetStatus = __DC2_AB_Order();}break;
		case 0xAC:	{m_GetStatus = __DC2_AC_Order();}break;
		case 0xAD:	{m_GetStatus = __DC2_AD_Order();}break;
		case 0xAE:	{m_GetStatus = __DC2_AE_Order();}break;

		default:
			m_GetStatus = PROCESS_IN_LOOP;
	}
	return m_GetStatus;//
}
/*********************************************************************************************************
** Function name:     unsigned unsigned int __DC0_Order(void)
** Descriptions:       ����FS����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __DC0_Order(void)
{
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__DC0_Order\r\n");
#endif		
	unsigned int m_GetStatus;
	m_GetData = PrinterCore();//�õ���ӡ����
#ifdef DEBUG_CODE_L1
    MyPrintf("DC0m_GetData=%X\r\n",m_GetData);
#endif	
	switch(m_GetData)
	{
		case 0x04:	{m_GetStatus = __DC0_04_Order();}break;		
		case 0x05:	{m_GetStatus = __DC0_05_Order();}break;				
		default:
			m_GetStatus = PROCESS_IN_LOOP;
	}
	return m_GetStatus;//
}

/*********************************************************************************************************
** Function name:     unsigned unsigned int __GS_Order(void)
** Descriptions:       ����FS����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_Order(void)
{
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__GS_Order\r\n");
#endif		
	unsigned int m_GetStatus;
	m_GetData = PrinterCore();//�õ���ӡ����
#ifdef DEBUG_CODE_L1
    MyPrintf("GSm_GetData=%X\r\n",m_GetData);
#endif	
	switch(m_GetData)
	{
		case 0x21:	{m_GetStatus = __GS_21_Order();}break;
		case 0x27:	{m_GetStatus = __ESC_29_Order();}break;	
		case 0x28:	{m_GetStatus = __GS_28_Order();}break;
		
		case 0x2A:	{m_GetStatus = __GS_2A_Order();}break;
		
		
		case 0x2F:	{m_GetStatus = __GS_2F_Order();}break;
		case 0x45:	{m_GetStatus = __GS_45_Order();}break;
		case 0x42:	{m_GetStatus = __GS_42_Order();}break;
		case 0x48:	{m_GetStatus = __GS_48_Order();}break;
		case 0x4C:	{m_GetStatus = __GS_4C_Order();}break;		
		case 0x50:	{m_GetStatus = __GS_50_Order();}break;
		case 0x51:	{m_GetStatus = __GS_51_Order();}break;
		case 0x56:	{m_GetStatus = __GS_56_Order();}break;
		case 0x57:	{m_GetStatus = __GS_57_Order();}break;

		case 0x62:	{m_GetStatus = __GS_62_Order();}break;
		case 0x68:	{m_GetStatus = __GS_68_Order();}break;
		case 0x6B:	{m_GetStatus = __GS_6B_Order();}break;
		
		case 0x6C:	{m_GetStatus = __GS_6C_Order();}break;
		case 0x6E:	{m_GetStatus = __GS_6E_Order();}break;
		
		case 0x72:	{m_GetStatus = __GS_72_Order();}break;
		case 0x74:	{m_GetStatus = __GS_74_Order();}break;
		case 0x76:	{m_GetStatus = __GS_76_Order();}break;
		case 0x77:	{m_GetStatus = __GS_77_Order();}break;
		case 0xAA:	{m_GetStatus = __GS_AA_Order();}break;
		case 0xFA:	{m_GetStatus = __GS_FA_Order();}break;
		default:
			m_GetStatus = PROCESS_IN_LOOP;
	}
	return m_GetStatus;//
}



 void SetPrintData(unsigned char * pSetDAT)
 {
	 unsigned int i;
	 i = 0;
	 while(pSetDAT[i])
	 {
			(*p_REAndSAcount)++;//�������õ������ݸ���
			receive_bufer[(*p_SaveDrREcount)++] = pSetDAT[i++];
			(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;	 
	 }
	 
 }
 
 /*
��ȡstm32�����к�
 12 1E AA 55 A5 5A 08 41 42 43 31 32 33 34 35 00 00 00
*/

unsigned int __DC2_1E_Order(void)
{
	unsigned char mbuf[64];
	unsigned char mbuffer[64];
	unsigned short i,mlen;
	m_GetData =  PrinterCore();
	if(m_GetData != 0xAA)
		return PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
	if(m_GetData != 0x55)
		return PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
	if(m_GetData != 0xA5)
		return PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
	if(m_GetData != 0x5A)
		return PROCESS_CONTINUE;
	mlen =  PrinterCore();
	memset(mbuf,0,64);
	for(i=0;i<mlen;i++)
	{
		mbuf[i] =  PrinterCore();
	}
	mbuf[i] = 0;
	PRINTER_PDL.BT._SetBTName(mbuf);
	memset(mbuffer,0,64);
	if(mlen)
	{
		sprintf(mbuffer,"BT Nanme:%s\r\n\r\n\r\n",mbuf);
	}
	else
	{
		strcpy(mbuffer,"BT Nanme:default\r\n\r\n\r\n");
	}
	SetPrintData(mbuffer);
	return PROCESS_CONTINUE;
}
//12 1F AA 55 A5 5A 04 31 32 33 34 00 00
 unsigned int __DC2_1F_Order(void)
{
	unsigned char mbuf[64];
	unsigned char mbuffer[64];
	unsigned short i,mlen;
	m_GetData =  PrinterCore();
	if(m_GetData != 0xAA)
		return PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
	if(m_GetData != 0x55)
		return PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
	if(m_GetData != 0xA5)
		return PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
	if(m_GetData != 0x5A)
		return PROCESS_CONTINUE;
	mlen =  PrinterCore();
	memset(mbuf,0,64);
	for(i=0;i<mlen;i++)
	{
		mbuf[i] =  PrinterCore();
	}
	mbuf[i] = 0;
	PRINTER_PDL.BT._SetBTKEY(mbuf);
	
	memset(mbuffer,0,64);
	
	if(mlen)
	{
		sprintf(mbuffer,"Password:%s\r\n\r\n\r\n",mbuf);
	}
	else
	{
		strcpy(mbuffer,"Password:NULL\r\n\r\n\r\n");
	}	
	SetPrintData(mbuffer);
	
	return PROCESS_CONTINUE;
}
	/*********************************************************************************************************
** Function name:     unsigned unsigned int __DC0_Order(void)
** Descriptions:       ����FS����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __US_Order(void)
{
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__US_Order\r\n");
#endif		
	unsigned int m_GetStatus;
	m_GetData = PrinterCore();//�õ���ӡ����
#ifdef DEBUG_CODE_L1
    MyPrintf("USm_GetData=%X\r\n",m_GetData);
#endif	
	switch(m_GetData)
	{
		case 0x28:	{m_GetStatus = __US_28_Order();}break;		
		default:
			m_GetStatus = PROCESS_IN_LOOP;
	}
	return m_GetStatus;//
}											
//======================================================	
/*
D30
12 21 B0 00
*/
unsigned short	g_Lab_head_Feed = 0xA537;
extern unsigned short g_GapProEn;
unsigned int __DC2_21_Order(void)
{

	unsigned	short i;

	while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);
	i = PrinterCore();//�õ�����
	i |= PrinterCore() << 8;//�õ�����
	#ifdef RD_TYPE_D30
	i = 0x00E0;
	#endif		
	g_GapProEn = 0xA551;
	if(g_PaperType == 0)
	{
		if(g_Lab_head_Feed == 0xA537)
		{
			g_Lab_head_Feed = 0x5523;
			PRINTER_PDL.SYS._Drive_Power_EN();
			PRINTER_PDL.MOTO._MotoRun_FX(&g_MotoAll,i);
			PRINTER_PDL.SYS._Drive_Power_DIS();
			for(i=0;i<32;i++)
			{
				Delay1ms(2);
				SetFreValue(PRINTER_PDL.SYS._PaperGapDet());
			}
		}
	}
	return PROCESS_CONTINUE;
}

  /*********************************************************************************************************
  ** Function name:       __DC2_21_Order
  ** Descriptions:       ���ñ�ǩģʽ
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      ��������ֽ��ǩֽģʽ
  *********************************************************************************************************/
unsigned int __DC2_40_Order(void)
{
	while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);
	if(PrinterCore()&1)
	{
		g_PaperType = 0 ;
	}
	else
	{
		g_PaperType = 1;
	}

	return PROCESS_CONTINUE;
}

  /*********************************************************************************************************
  ** Function name:       __DC2_54_Order
  ** Descriptions:       ��ӡ�Լ�
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      
  *********************************************************************************************************/
extern void SetSelftestData(void);
unsigned int __DC2_54_Order(void)
{
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Exclude the production self-test command.
 * 2. Keep the parser return convention.
 * 3. Retain legacy command dispatch outside guided builds.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
	SetSelftestData();

#endif
	return PROCESS_CONTINUE;
}
  /*********************************************************************************************************
  ** Function name:       __03_Order
  ** Descriptions:       ��Ч����
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      ��
03 FF 20 00 00 00 00 00 08 00 D4 18 44 45 56 49 43 45 3F 3F 
  *********************************************************************************************************/
extern unsigned char  usb2_send_flag;
const unsigned char ret_Config[]={
0x03,0xFE,0x20,0x00,0x00,0x00,0x00,0x00,0x34,0x00,0xE9,0x3C,0x50,0x52,0x4E,0x20,
0x32,0x31,0x30,0x33,0x20,0x20,0x56,0x45,0x52,0x53,0x49,0x4F,0x4E,0x20,0x48,0x44,
0x34,0x2E,0x30,0x33,0x20,0x32,0x30,0x32,0x31,0x2D,0x31,0x32,0x2D,0x32,0x30,0x64,
0x54,0x46,0x2C,0x50,0x61,0x72,0x61,0x5F,0x52,0x65,0x61,0x64,0x61,0x62,0x6C,0x65,0xFF};
unsigned int __03_Order(void)
{
	unsigned short i,mlen;
	unsigned char mbuffer[128];
		if(PrinterCore() != 0xFF)//FF
		{
			return PROCESS_CONTINUE;
		}
		if(PrinterCore() != 0x20)//20
		{
			return PROCESS_CONTINUE;
		}
		i = PrinterCore();//00
		i += PrinterCore();//00
		i += PrinterCore();//00
		i += PrinterCore();//00
		i += PrinterCore();//00	 
		if(i != 0)//0
		{
			return PROCESS_CONTINUE;
		}
		
	 
		mlen = PrinterCore();//08	 
		PrinterCore();//08	 
#ifdef DEBUG_CODE_L1
     MyPrintf("*8-mlen=%d\r\n",mlen);
#endif		
		mlen += 2;
	
		for(i=0;i<mlen;i++)
		{
			PrinterCore();//08	 
		}
	
		
		memset(mbuffer,0,128);
		i = 0;
		while(ret_Config[i] != 0xFF)
		{
			mbuffer[i] = ret_Config[i];
#ifdef DEBUG_CODE_L1
     MyPrintf("*8-mB=%s\r\n",mbuffer);
#endif			
			i++;
		}
#ifdef DEBUG_CODE_L1
     MyPrintf("*8-mB=%x\r\n",g_ReturnEp);
#endif		
		if(g_ReturnEp == 0xA001)
		{
		 PRINTER_PDL.RS232._SendBuf((unsigned char *)mbuffer,64);
		}
		if(g_ReturnEp == 0xA002)
		{

		 PRINTER_PDL.TTL._SendBuf((unsigned char *)mbuffer,64);
		}	
		if(g_ReturnEp == 0xA003)
		{
			
//			usb2_send_flag	= 0;
		 PRINTER_PDL.USB._ReturnNBytes((unsigned char *)mbuffer,32);
//			while(usb2_send_flag == 0);
//				usb2_send_flag	= 0;
			
			Delay1ms(3);			
			PRINTER_PDL.USB._ReturnNBytes((unsigned char *)mbuffer+32,32);
			
			Delay1ms(3);
		}	
		if(g_ReturnEp == 0xA004)
		{
		 PRINTER_PDL.BT._ReturnNBytes((unsigned char *)mbuffer,64);
		}		 
	return PROCESS_CONTINUE;
 }
 
 
 
 
  /*********************************************************************************************************
  ** Function name:       __03_Order
  ** Descriptions:       ��Ч����
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      ��
  *********************************************************************************************************/
extern unsigned short g_LPSStatus,g_PE_Standard;//ȱֽ�����״̬
 unsigned int __DC0_04_Order(void)
{
	unsigned char mBuffer[4];
	m_GetData =  PrinterCore();
	
	if(m_GetData == 0x01)
	{
		if(PRINTER_PDL.SYS._GetHSStatus())
		{
			mBuffer[0] = 0x1A; //����
		}
		if(g_LPSStatus < g_PE_Standard)
		{
			 mBuffer[0] = 0x1A; //����0x20��ʾȱֽ
		}		
		else
		{
			  mBuffer[0] = 0x12;
		}		
	}
	else if(m_GetData == 0x02)
	{
		 mBuffer[0] = 0x12;
		if(PRINTER_PDL.SYS._GetHSStatus())
		{
			 mBuffer[0] = 0x36;
		}
		else
		{
			if(g_LPSStatus < g_PE_Standard)
			{
				 mBuffer[0] |= 0x20; //����0x20��ʾȱֽ
			}			 
		}
	}
	else if(m_GetData == 0x03)
	{
		 mBuffer[0] = 0x12;		
	}
	else if(m_GetData == 0x04)
	{
		if(PRINTER_PDL.SYS._GetHSStatus())
		{
			 mBuffer[0] = 0x72; //����0x20��ʾȱֽ
		}		
		else
		{
			  mBuffer[0] = 0x12;
		}	
	}
	
	if(g_ReturnEp == 0xA001)
	{
	 PRINTER_PDL.RS232._SendChar(mBuffer[0]);
	}
	if(g_ReturnEp == 0xA002)
	{

	 PRINTER_PDL.TTL._SendChar(mBuffer[0]);
	}	
	if(g_ReturnEp == 0xA003)
	{
	 PRINTER_PDL.USB._ReturnNBytes(mBuffer,1);
	}	
	
	if(g_ReturnEp == 0xA004)
	{
#ifdef DEBUG_CODE_L1
		 MyPrintf("*11-mBDC04=%s\r\n",mBuffer);
#endif		
	 PRINTER_PDL.BT._ReturnNBytes(mBuffer,1);
	}		

	Delay1ms(3);
	return PROCESS_CONTINUE;
} 
 
 /*********************************************************************************************************
** Function name:    unsigned int __GS_72_Order(void)
** Descriptions:     1D 72 ����״̬
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_72_Order(void)
{
	unsigned char mBuffer[4];
	
	m_GetData = PrinterCore();
	
	switch(m_GetData)
	{
		 case 0x01:
		 case 0x31:
				if(PRINTER_PDL.SYS._GetHSStatus())
				{
						mBuffer[0] = 0x6C;
				}
				else
				{
					if(g_LPSStatus < g_PE_Standard)
					{
						 //����0x20��ʾȱֽ
						mBuffer[0] = 0x6C;
					}					
					else
					{
						 //��ֽ
						mBuffer[0] = 0x60;
					}
				}
				break ;
		 case 02:
		 case 32:
					//��ֽ
					mBuffer[0] = 0x0;
				break ;	
	 }
	if(g_ReturnEp == 0xA001)
	{
	 PRINTER_PDL.RS232._SendChar(mBuffer[0]);
	}
	if(g_ReturnEp == 0xA002)
	{

	 PRINTER_PDL.TTL._SendChar(mBuffer[0]);
	}	
	if(g_ReturnEp == 0xA003)
	{
	 PRINTER_PDL.USB._ReturnNBytes(mBuffer,1);
	}	
	Delay1ms(3);
	return PROCESS_CONTINUE;
}
 
 
 
 
 unsigned int __DC0_05_Order(void)
 {
	 
	 PrinterCore();
	 PrinterCore();
	 PrinterCore();
	 
	return PROCESS_CONTINUE;
 }	 
 
 
 /*********************************************************************************************************
** Function name:    unsigned int __ESC_76_Order(void)
** Descriptions:     1D 72 ����״̬
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_76_Order(void)
{
	unsigned char mBuffer[4];
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_76\r\n");
#endif	
	mBuffer[0] = 0;
	if(g_LPSStatus < g_PE_Standard)
	{
		mBuffer[0] |= 1; //����1��ʾȱֽ
	}
	if(s_PrinterMOTOPar.m_PrintEnd != ENABLE_VAR)
	{
		mBuffer[0] |= 2;//=2��ʾ��ӡ����������
	}
	if(g_ReturnEp == 0xA001)
	{
	 PRINTER_PDL.RS232._SendChar(mBuffer[0]);
	}
	if(g_ReturnEp == 0xA002)
	{

	 PRINTER_PDL.TTL._SendChar(mBuffer[0]);
	}	
	if(g_ReturnEp == 0xA003)
	{
	 PRINTER_PDL.USB._ReturnNBytes(mBuffer,1);
	}	
	Delay1ms(3);
	return PROCESS_CONTINUE;
}
 
  unsigned int g_NpProTe485;
 unsigned short g_NpjudgeData;
extern unsigned char GetUpdata(unsigned char * p_dat);
void NpReturnStatus(unsigned char mdatOr)
{
	unsigned char mBuffer[4];
	unsigned short m_ReturnFlag,i;
	unsigned char m_dat;
	g_NpjudgeData = (g_NpjudgeData << 8) | mdatOr;
	g_NpProTe485 = (g_NpProTe485 << 8) | mdatOr;	
	m_ReturnFlag = 0;
	if(g_NpjudgeData == 0x1B76)
	{
		mBuffer[0] = 0;
		if(g_LPSStatus < g_PE_Standard)
		{
			mBuffer[0] |= 1; //����1��ʾȱֽ
		}
		if(s_PrinterMOTOPar.m_PrintEnd != ENABLE_VAR)
		{
			mBuffer[0] |= 2;//=2��ʾ��ӡ����������
		}
		m_ReturnFlag = 1;
	}

	switch(g_NpProTe485 & 0xFFFFFF)
	{
	 case 0x100401:
				if(PRINTER_PDL.SYS._GetHSStatus())
				{
					mBuffer[0] = 0x1A; //����
				}
				if(g_LPSStatus < g_PE_Standard)
				{
					 mBuffer[0] = 0x1A; //����0x20��ʾȱֽ
				}		
				else
				{
						mBuffer[0] = 0x12;
				}	
				m_ReturnFlag = 1;
			break ;
	 case 0x100402:
				 mBuffer[0] = 0x12;
				if(PRINTER_PDL.SYS._GetHSStatus())
				{
					 mBuffer[0] = 0x36;
				}
				else
				{
					if(g_LPSStatus < g_PE_Standard)
					{
						 mBuffer[0] |= 0x20; //����0x20��ʾȱֽ
					}			 
				}
				m_ReturnFlag = 1;
				break ;
	 case 0x100403:
				mBuffer[0] = 0x12;		
				m_ReturnFlag = 1;
				break ;
	 case 0x100404:
				if(PRINTER_PDL.SYS._GetHSStatus())
				{
					 mBuffer[0] = 0x72; //����0x20��ʾȱֽ
				}		
				else
				{
						if(g_LPSStatus < g_PE_Standard)
						{
							 mBuffer[0] = 0x72; //����0x20��ʾȱֽ
						}		
						else
						{
							mBuffer[0] = 0x12;
						}
				}	
				m_ReturnFlag = 1;
				break ;
	 case 0x1D7201:
	 case 0x1D7231:
			if(PRINTER_PDL.SYS._GetHSStatus())
			{
					mBuffer[0] = 0x6C;
			}
			else
			{
				if(g_LPSStatus < g_PE_Standard)
				{
					 //����0x20��ʾȱֽ
					mBuffer[0] = 0x6C;
				}					
				else
				{
					 //��ֽ
					mBuffer[0] = 0x60;
				}
			}
			m_ReturnFlag = 1;
			break ;
	 case 0x1D7202:
	 case 0x1D7232:
				//��ֽ
			mBuffer[0] = 0x0;
			m_ReturnFlag = 1;
			break ;
	 case 0x1D2848:
		 
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}	 
	 
		i = m_dat;
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}	 
		
		i += m_dat<<8;
		if(i != 6)
		{
			return;
		}
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}	 		
		if(m_dat != 48)
		{
			return;
		}
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}	 		
		if(m_dat != 48)
		{
			return;
		}
		
		i = 0;
		g_returnBuffer[i++] =  0x37;
		g_returnBuffer[i++] =  0x33;
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}			
		g_returnBuffer[i++] =  m_dat;
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}			
		g_returnBuffer[i++] =  m_dat;
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}			
		g_returnBuffer[i++] =  m_dat;
		if(GetUpdata(&m_dat) == 0)
		{
			return;
		}			
		g_returnBuffer[i++] =  m_dat;
		if(g_ReturnEp == 0xA001)
		{
			PRINTER_PDL.RS232._SendBuf(g_returnBuffer,i);
		}
		if(g_ReturnEp == 0xA002)
		{
			PRINTER_PDL.TTL._SendBuf(g_returnBuffer,i);
		}	
		if(g_ReturnEp == 0xA003)
		{
		 PRINTER_PDL.USB._ReturnNBytes(g_returnBuffer,i);
		}	
		Delay1ms(3);
	 break ;
	 
	}	
	if(m_ReturnFlag)
	{
		if(g_ReturnEp == 0xA001)
		{
			PRINTER_PDL.RS232._SendChar(mBuffer[0]);
		}
		if(g_ReturnEp == 0xA002)
		{
			PRINTER_PDL.TTL._SendChar(mBuffer[0]);
		}	
		if(g_ReturnEp == 0xA003)
		{
			PRINTER_PDL.USB._ReturnNBytes(mBuffer,1);
		}	
		Delay1ms(3);		
	}
}
 
 
 
 

 // 12 01 53 AA 35 55 00 00 20 01
 // 12 01 53 AA 35 55 00 00 C0 02
	unsigned short g_pinrtStb=600;
unsigned int __DC2_01_Order(void)
{
	unsigned short i;

	i = PrinterCore();//0x53
	if(i != 0x53)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0xAA
	if(i != 0xAA)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x35
	if(i != 0x35)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x55
	if(i != 0x55)
		return PROCESS_CONTINUE;
	
	g_pinrtStb = PrinterCore();
	g_pinrtStb |= PrinterCore() << 8;


	
	
	return PROCESS_CONTINUE;	
}
unsigned int __DC2_09_Order(void)
{
	g_printChar	= 0;			
	return PROCESS_CONTINUE;
}
//12 08 53 AA 35 55 00 04 00 31 32 33 0D
unsigned int __DC2_08_Order(void)
{
	unsigned short i,j,count;
	unsigned short len;
	unsigned int m_NVFlashAddr;
	unsigned short g_ProCrc;
	unsigned short g_receiveCrc;
	unsigned char m_PageBuffer[256];
	unsigned char mData;
	
	g_ProCrc = 0;
	g_receiveCrc = 0xAA00;
	
	
	i = PrinterCore();//0x53
	if(i != 0x53)
		return PROCESS_CONTINUE;
	j = PrinterCore();//0xAA
	if((j-i) != 0x57)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x35
	if(i != 0x35)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x55
	if(i != 0x55)
		return PROCESS_CONTINUE;
	g_ProCrc = 0;
	
	mData = PrinterCore();//�õ�����
	i = mData;//�õ���־��д��ͷ����д��β
	g_ProCrc = Update_CRC16(g_ProCrc,mData);
	

	
	mData = PrinterCore();//�õ�����
	g_ProCrc = Update_CRC16(g_ProCrc,mData);
	len = mData;//�õ�д�����ݵĳ��ȵ�8λ
	mData = PrinterCore();//�õ�����
	g_ProCrc = Update_CRC16(g_ProCrc,mData);
	len |= (mData << 8);//�õ�д�����ݵĳ��ȸ�8λ

	
	if(i == 0)
	{
		m_NVFlashAddr = SETHEAD_ADDR;
	}
	else
	{
		m_NVFlashAddr = SETEND_ADDR;
	}
	if(len)
	{
		
		ERASE_4K(m_NVFlashAddr);
		ERASE_4K(m_NVFlashAddr+0x1000);
	
		count = 0;
		m_PageBuffer[count++] = len;
		m_PageBuffer[count++] = len >> 8;
		for(i=0;i<len;i++)
		{
			mData = PrinterCore();//�õ�����
			m_PageBuffer[count++] = mData;
			g_ProCrc = Update_CRC16(g_ProCrc,mData);
			if(count > 0xFF)
			{
				PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog ��װ�ؿ��Ź���ʱ��
				count = 0;
				AT91F_WritenNBytes(m_NVFlashAddr,m_PageBuffer,256);
				m_NVFlashAddr += 0x100;
			}
		}
		if(count > 0)
		{
			PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog ��װ�ؿ��Ź���ʱ��
			AT91F_WritenNBytes(m_NVFlashAddr,m_PageBuffer,256);
			m_NVFlashAddr += 0x100;		
		}
		g_receiveCrc = PrinterCore();//�õ�����
		mData = PrinterCore();//�õ�����
		
		g_receiveCrc |= (mData << 8);
		
		g_ProCrc = Update_CRC16(g_ProCrc,0);
		g_ProCrc = Update_CRC16(g_ProCrc,0);
		
		
	
		
		
		if(g_receiveCrc != g_ProCrc)
		{
			
			ERASE_4K(m_NVFlashAddr);
			ERASE_4K(m_NVFlashAddr+0x1000);			
		}
	}
	
	return PROCESS_CONTINUE;
}

extern unsigned char bt_name[15];
 const unsigned char SetModeArry[]={"AT+BTMODE=1\r\n"};
unsigned int __DC2_11_Order(void)
 {
	 
	 
#ifdef SET_BT_NAME
	 short i,j,k;
	char buf[32];
	memset(buf,0,32);
	__SETPRIMASK();   // ʹ�ܴ���1�ж�
	g_sysTime = 0;
	__RESETPRIMASK();//��ֹ����1�ж�	 
	while(g_sysTime < 5)
	{
		PRINTER_PDL.SYS._WDG_ReloadCounter();//reload the watchdog ��װ�ؿ��Ź���ʱ��
	}

	sprintf(buf,"AT+NAME=%s\r\n",bt_name);
	i = 0;
	while(buf[i])
	{
		PRINTER_PDL.TTL._SendChar(buf[i++]);
	}

	
	Delay1ms(2000);
	i = 0;
	while(buf[i])
	{
		PRINTER_PDL.TTL._SendChar(buf[i++]);
	}

	Delay1ms(2000);
	
	i = 0;
	while(SetModeArry[i])
	{
		PRINTER_PDL.TTL._SendChar(SetModeArry[i++]);
	}
	Delay1ms(1000);	
	
#endif	
	
	return PROCESS_CONTINUE;
 }

  /*********************************************************************************************************
  ** Function name:       __HT_Order
  ** Descriptions:       ��Ч����
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      ��
  *********************************************************************************************************/
unsigned int __OrderReceive(void)
 {
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__OrderReceive\r\n");
#endif	
	return PROCESS_CONTINUE;
 }
/*
*******************************************************************************************************************
[��ʽ] ASCII��		HT
	   ʮ��������	09
	   ʮ������		9
[����]	�ƶ���ӡλ�õ���һ��ˮƽ��λ���λ�á�
[ע��]	���û��������һ��ˮƽ��λ���λ�ã����������ԡ�
		�����һ��ˮƽ��λ���λ���ڴ�ӡ�����⣬���ӡλ���ƶ���Ϊ[��ӡ�������+1]��
		ͨ��ESC D ��������ˮƽ��λ���λ�á�
		��ӡλ��λ��[��ӡ�������+ 1] ��ʱ���յ��������ӡ��ִ�д�ӡ����������ӡ��ǰ�У���������һ�еĿ�ʼ����ˮƽ��λ��
		��ǰ�л�������ʱ����ӡ��ִ�����ж�����
		��׼ģʽ�£���ӡ����ӡ��ǰ�����ݲ�����ӡλ��������һ�е���ʼλ�á�
		ҳģʽ�£���ӡ�����л��в�����ӡλ��������һ�е���ʼλ�á�
[�ο�] 	ESC D
*******************************************************************************************************************
*/
 unsigned int __HT_Order(void)
 {
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn_HT_Order\r\n");
#endif
	m_GetData = HTValue[HTCount++];
#ifdef DEBUG_CODE_L1
    MyPrintf("HTm_GetData=%X\r\n",m_GetData);
#endif	 
	if (m_GetData != 0)
	{
		m_GetData--;
		m_GetData = m_GetData*(g_HTCharSpace + s_PrintParameters.m_CharSpace);
		if (m_GetData > g_CalcPrintPos)
		{
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
			*p_ListDataDot++ = m_GetData - g_CalcPrintPos;
			g_CalcPrintPos = m_GetData;
		}
	}
	return PROCESS_CONTINUE;
 }
/*
*******************************************************************************************************************
[��ʽ]ASCII��		LF
	  ʮ��������		0A
	  ʮ������		10
[����] ����ӡ�������е����ݴ�ӡ���������Ұ��յ�ǰ�м�࣬�Ѵ�ӡֽ��ǰ�ƽ�һ�С�
[ע��] ������Ѵ�ӡλ������Ϊ�еĿ�ʼλ�á�
[�ο�] ESC 2, ESC 3
 
Description:
-Correctly handle CR, LF, and CR+LF / LF+CR combinations
-Decide whether to start printing now or skip processing
-Set line height
-Prevent double line feed
*******************************************************************************************************************
*/
 unsigned int __OAOD_Order(void) //This function called when the received byte is: LF(0x0A & CR 0x0D)
 {
#ifdef DEBUG_CODE_L1
    MyPrintf("EnterIn__OAOD_Order\r\n");
#endif	 
	if (g_SavePrintPos == g_CalcPrintPos) //(g_SavePrintPos -->Previous print position & g_CalcPrintPos --> Current calculated print position)
	{ //No characters were added since last print.Line is empty
#ifdef DEBUG_CODE_L1
    MyPrintf("OAODm_GetData=%X\r\n",m_GetData);
#endif		
		if((m_GetData == CR_D)) //If CR received
		{
			if((g_0D0AFlag & 0xFF) == LF_D) //This is LF + CR (Prevent double line feed)
			{
				g_0D0AFlag = 0;
				return PROCESS_LOOP;//��ת��ProcessLoop
			}
			g_0D0AFlag = CR_D;  //Remember CR was received/
		}
		if((m_GetData == LF_D)) //if LF Received
		{
			if((g_0D0AFlag & 0xFF) == CR_D) //If previous byte was CR:
			{
				g_0D0AFlag = 0;
				return PROCESS_LOOP;//��ת��ProcessLoop
			}
			g_0D0AFlag = LF_D;
		}
		p_ListPrease->m_PrintLineHigh = g_0D0AHigh;//Ĭ��һ�еĸ߶�Ϊ8;
	}
	else
	{
		if((g_0D0AFlag & 0xFF00) == 0xAA00)
		{
			g_0D0AFlag = m_GetData;
#ifdef DEBUG_CODE_L1
    MyPrintf("OAOD Return PrcLoop\r\n");
#endif			
			return PROCESS_LOOP;//��ת��ProcessLoop
		}
		g_0D0AFlag = m_GetData; //Store current control byte
	}
#ifdef DEBUG_CODE_L1
    MyPrintf("OAOD Return PrcFinish\r\n");
#endif	
	return PROCESS_FINISH;  //Line processing complete. Printing will start now

 }
/*********************************************************************************************************
  ** Function name:       __SO_Order
  ** Descriptions:       ˫���ȴ�ӡ
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      ��
  *********************************************************************************************************/
 unsigned int __SO_Order(void)
 {
	s_PrintParameters.m_HoriZoomOut = 2;
	s_PrintParameters.m_VertZoomOut = 1;
	return PROCESS_CONTINUE;
 }
 /*********************************************************************************************************
   ** Function name:       __DC4_Order
   ** Descriptions:       ȡ��˫����
   ** input parameters:    ��
   ** output parameters:   ��
   ** Returned value:      ��
   *********************************************************************************************************/
  unsigned int __DC4_Order(void)
  {
	s_PrintParameters.m_HoriZoomOut = 1;
	s_PrintParameters.m_VertZoomOut = 1;
	return PROCESS_CONTINUE;
 }
 /*********************************************************************************************************
   ** Function name:       __18_Order
   ** Descriptions:       //ɾ����ӡ����������
   ** input parameters:    ��
   ** output parameters:   ��
   ** Returned value:      ��
   *********************************************************************************************************/
unsigned int __18_Order(void)
  {
	//ɾ����ӡ����������
	return PROCESS_START;
 }
/*********************************************************************************************************
  ** Function name:       __FF_Order
  ** Descriptions:       �ڱ궨λ
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      ��
  *********************************************************************************************************/
 unsigned int __FF_Order(void)
{

	return PROCESS_CONTINUE;
}
/*
*******************************************************************************************************************
[��ʽ]	ASCII��		ESC SP n
		ʮ��������	1B 20 n
		ʮ������		27 32 n
[��Χ]0 �� n ��255
[����]�����ַ����Ҽ��Ϊ[n�������ƶ���λ�������ƶ���λ]Ӣ�硣
[ע��]���ַ��Ŵ�ʱ���Ҽ����֮�Ŵ���ͬ�ı�����
	  ���������õ�ֵ��ҳģʽ�ͱ�׼ģʽ�����໥�����ġ�
	  ����������ƶ���λ��GS Pָ�����ı����������ƶ���λ���ı䵱ǰ�Ҽ�ࡣ
	  GS P ����ɸı�ˮƽ���ʹ�ֱ���˶���λ�����Ǹ�ֵ����С����Сˮƽ�ƶ�����
	  ���ұ���Ϊ��Сˮƽ�ƶ�����ż����λ��
	  ��׼ģʽ�£�ʹ�ú����ƶ���λ��
	  ��ҳģʽ�£���������ķ������ʼλ����ѡ��ʹ�ú����ƶ���λ�������ƶ���λ��
	  ��ѡ��ʽ���£�
	  1������ӡ��ʼλ����ESC T����Ϊ��ӡ��������Ͻǻ����½�ʱ��ʹ�ú����ƶ���λ��
	  2������ӡ��ʼλ����ESC T����Ϊ��ӡ��������½ǻ����Ͻ�ʱ��ʹ�������ƶ���λ��
	  ����Ҽ����31.91���ף�255/203 Ӣ�磩���κγ������ֵ�����ö��Զ�ת��Ϊ����Ҽ�ࡣ
[Ĭ��ֵ] n = 0
[�ο�] GS P
*******************************************************************************************************************
*/
unsigned int __ESC_20_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_20 Data=%X",m_GetData);
#endif	
	s_PrintParameters.m_CharSpace = m_GetData;
	return PROCESS_CONTINUE;
}
/*
*******************************************************************************************************************
[��ʽ]	ASCII��		ESC ! n
		ʮ��������	1B 21 n
		ʮ������		27 33 n
[��Χ]	0 �� n �� 255
[����]	����n ��ֵ�����ַ���ӡģʽ
λ		1/0		ʮ��������		ʮ������		����
0		0		00				0			��׼ASCII����12X24
		1		01				1			��׼ASCII����9X17

1��2	--		--				--			δ����

3		0		00				0			ȡ���Ӵ�ģʽ
		1		08				8			ѡ��Ӵ�ģʽ

4		0		00				0			ȡ������ģʽ
		1		10				16			ѡ�񱶸�ģʽ

5		0		00				0			ȡ������ģʽ
		1		20				32			ѡ�񱶿�ģʽ

6		--		--				--			δ����

7		0		00				0			ȡ���»���ģʽ
		1		80				128			ѡ���»���ģʽ

[ע��]	�������ͱ���ģʽͬʱѡ��ʱ���ַ�ͬʱ�ں��������Ŵ�������
		����HT ���õĿո��˳ʱ����ת90�� ���ַ��������κ��ַ������Լ��»��ߡ�
		�»��߶���ESC - ȷ�������ַ��޹ء�
		��һ���в����ַ�Ϊ���߻���ߣ������ַ��Ե׶˶��롣
		ESC EҲ��ѡ���ȡ���Ӵ�ģʽ�����ִ�е�������Ч��
		ESC �C Ҳ��ѡ���ȡ���»���ģʽ�����ִ�е�������Ч��
		GS ! Ҳ�������ַ���С�����ִ�е�������Ч��
		ģʽ��Ӣ���ַ��ͺ��ֶ���Ч��
		[Ĭ��ֵ] n = 0
		[�ο�] ESC -, ESC E, GS !


*******************************************************************************************************************
**/
//1B 21 n ѡ���ӡģʽ

unsigned int __ESC_21_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_21 Data=%X",m_GetData);
#endif	
	//ѡ������
	s_PrintParameters.m_CharType = TYPE_ENGLISH;
	if((m_GetData & 1) == 0)
	{
		g_Char24_17 = 0;//ASC12x24
	}
	else
	{
		g_Char24_17 = 1;//ASC9x17
	}	
	//ѡ��Ӵ�ģʽ
	if((m_GetData & 8) == 0)
	{
		s_PrintParameters.m_boldface = VALUE_DISABLE;//ȡ���Ӵ�ģʽ
		p_ListPrease->m_ThType = 0;
	}
	else
	{
		s_PrintParameters.m_boldface = VALUE_ENABLE;//ѡ��Ӵ�ģʽ
		p_ListPrease->m_ThType = 1;
	}
	//ѡ�񱶸�ģʽ
	if((m_GetData & 0x10) == 0)
	{
		s_PrintParameters.m_VertZoomOut = 1;//ȡ������
	}
	else
	{
		s_PrintParameters.m_VertZoomOut = 2;//�豸����
	}
	//ѡ�񱶿�ģʽ
	if((m_GetData & 0x20) == 0)
	{
		s_PrintParameters.m_HoriZoomOut = 1;//ȡ������
	}
	else
	{
		s_PrintParameters.m_HoriZoomOut = 2;//���ñ���
	}
	//ѡ���»���
	if((m_GetData & 0x80) == 0)
	{
		s_PrintParameters.m_Score_NOR &= 0x1;//ȡ���»���
	}
	else
	{
		s_PrintParameters.m_Score_NOR &= 0x1;
		s_PrintParameters.m_Score_NOR |= 2;//ѡ���»���
	}
	return PROCESS_CONTINUE;
}


/*
*******************************************************************************************************************

[��ʽ]	ASCII��		ESC $ nL nH
		ʮ��������	1B 24 nL nH
		ʮ������		27 36 nL nH
[��Χ]	0��nL �� 255, 0 ��nH��255
[����]	����ǰλ�����õ��������ף�nL + nH��256���� (����������ƶ���λ)����
[ע��]	�������λ����ָ����ӡ�����⣬��������ԡ�
	  	����������ƶ���λ��GS P ���á�
		��׼ģʽ��ʹ�ú����ƶ���λ��
		��ҳģʽ�£����ݴ�ӡ����ķ���ʹ�ӡ��ʼλ����ѡ��ʹ�ú����ƶ���λ������
		�ƶ���λ����ѡ��ʽ���£�
		1������ӡ��ʼλ����ESC T����Ϊ��ӡ��������Ͻǻ����½�ʱ��ʹ�ú����ƶ���λ��
		2������ӡ��ʼλ����ESC T����Ϊ��ӡ��������½ǻ����Ͻ�ʱ��ʹ�������ƶ���λ��
[�ο�] ESC \, GS $, GS \, GS P
*******************************************************************************************************************
*/
unsigned int __ESC_24_Order(void)
{
 	unsigned short i;
	i =  PrinterCore();
	m_GetData = PrinterCore();
	i += m_GetData << 8;
	m_GetData = i;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_24 Data=%X",m_GetData);
#endif	
	if(m_GetData != 0)
	{
		if(m_GetData > s_PrintParameters.m_Righttpos)
		{
			return PROCESS_FINISH;
		}		
		if (g_SavePrintPos == g_CalcPrintPos)
		{
			g_SavePrintPos = m_GetData;
			p_ListPrease->m_LeftFreeDot = m_GetData;
			g_CalcPrintPos = m_GetData;//��ӡ���ݵ���ʼλ��
			g_SavePrintPos = g_CalcPrintPos;
		}
		if (m_GetData > g_CalcPrintPos)
		{
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
			*p_ListDataDot++ = m_GetData - g_CalcPrintPos;
			g_CalcPrintPos = m_GetData;
		}

	}

	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
   ** Function name:       __ESC27Order
   ** Descriptions:       1B 27 ��ӡ����
   ** input parameters:    ��
   ** output parameters:   ��
   ** Returned value:      ��
   *********************************************************************************************************/
unsigned int __ESC_27_Order(void)
{
	return _Curve_Pro_Order(0x27);
}
/*********************************************************************************************************
   ** Function name:       __ESC27Order
   ** Descriptions:       1B 28 ��ӡ��������
   ** input parameters:    ��
   ** output parameters:   ��
   ** Returned value:      ��
   *********************************************************************************************************/
unsigned int __ESC_28_Order(void)
{
	return _Curve_Pro_Order(0x28);

}
/*********************************************************************************************************
   ** Function name:       __ESC27Order
   ** Descriptions:       1B 29 ��ӡ�߶�
   ** input parameters:    ��
   ** output parameters:   ��
   ** Returned value:      ��
   *********************************************************************************************************/
unsigned int __ESC_29_Order(void)
{
	return _Curve_Pro_Order(0x29);
}
unsigned int _Curve_Pro_Order(unsigned short CurOrder)
{
	unsigned int	m_Reg_R0;
	unsigned short x_Remainder,x_Quotient,x_Value,com;
	unsigned short y_Remainder,y_Quotient,y_Value,z_Value;
	if(g_CurveCountFlag == 0)
	{
		if (g_CalcPrintPos > g_SavePrintPos)////�ж��Ƿ������ʼλ��
		{
			__SETPRIMASK();
			Receive_count += 2;
			//g_Order_count = m_OrderSave ;
			(*p_OcAndGDAdr) = m_OrderSave;
			__RESETPRIMASK();
			//m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
			return PROCESS_FINISH;
		}
	}
	m_len = PrinterCore();//�õ�����
	p_ListPrease->m_PrintLineSpace = 0;
	p_ListPrease->m_LeftFreeDot = 0;
	g_CalcPrintPos = 0;//��ӡ���ݵ���ʼλ��
	g_SavePrintPos = g_CalcPrintPos;		
	if(CurOrder == 0x27)
	{
		m_len |= (PrinterCore() << 8);
	}

	for (m_Wide=0;m_Wide<BUFFER_SHORT_LENGTH;m_Wide++)
	{
		Buffer_CodeBar[m_Wide] = 0;
	}

	if(g_CurveCountFlag == 0)
	{

		*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
		p_MapCurListDataDot = p_ListDataDot;//�õ����ݴ�ŵ��׵�ַ

		*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
		//-------------ͼ�εĿ������п��ܳ���255��
		//*p_ListDataDot++ = (384 << 4) | 1;//�ַ����ȷŴ�
		*p_ListDataDot++ = (PRINT_HEAD_LENGTH << 4) | 1;//�ַ����ȷŴ�
		*p_ListDataDot++ =  0x80 | s_PrintParameters.m_VertZoomOut;//�߶ȸ���Ŵ����仯
		//-------------
		*p_ListDataDot++ = m_UPDown ;//���¶�����ַ����
		g_CurveCountFlag = 0xAA00;
	}
	g_CurveCountFlag++;//�м�������һ
	p_ListPrease->m_PrintLineHigh = g_CurveCountFlag & 0xff;//����һ�еĸ߶�

	p_ListDataDot = p_MapCurListDataDot + 2;
	*p_ListDataDot = ((g_CurveCountFlag & 0xff) << 4) | s_PrintParameters.m_VertZoomOut;//�߶ȸ���Ŵ����仯

	p_ListDataDot = p_MapCurListDataDot + ((g_CurveCountFlag & 0xFF) - 1)*BUFFER_SHORT_LENGTH + 4;//�õ����ݴ�ŵ��׵�ַ
	com = 0;
	while (m_len != 0)
	{
		//�õ����߽�����ַ
		m_Wide  = PrinterCore();//�õ����ݵĵ�8λ
		m_Wide  |= (PrinterCore() << 8) & 0xff00;//�õ����ݵĸ�8λ
		if(m_Wide == 0)
		{
			m_Wide = 1;
		}
		//if(m_Wide > 384)
		if(m_Wide > PRINT_HEAD_LENGTH)
		{
			//m_Wide = 384;
			m_Wide = PRINT_HEAD_LENGTH;
		}
		if(CurOrder == 0x28)
		{
			if(g_cruvefalg == 0xAAAA)
			{
				//�õ�������ʼ��ַ
				if(g_cruve_arry[com] == 0)
				{
					g_cruve_arry[com] = m_Wide;
				}
				m_GetData = g_cruve_arry[com];
				g_cruve_arry[com] = m_Wide;
				com++;
			}
			else
			{
				m_GetData = m_Wide;
			}
		}
		if(CurOrder == 0x29)
		{
			m_GetData  = PrinterCore();//�õ����ݵĵ�8λ
			m_GetData  |= (PrinterCore() << 8) & 0xff00;//�õ����ݵĸ�8λ
			if(m_GetData == 0)
			{
				m_GetData = 1;
			}
			//if(m_GetData > 384)
			if(m_GetData > PRINT_HEAD_LENGTH)
			{
				//m_GetData = 384;
				m_GetData = PRINT_HEAD_LENGTH;
			}
		}
		if(CurOrder == 0x27)
		{
			m_GetData = m_Wide;
		}
		//m_Wide Ϊ���ֵ
		if(m_GetData < m_Wide)
		{
			m_charType = m_GetData;//m_charType ������Сֵ
		}
		else
		{
			m_charType = m_Wide;//�õ���Сֵ
			m_Wide = m_GetData;//�õ����ֵ
		}
		m_charType--;
		m_Wide--;

		x_Remainder = m_charType&0xF;//��ʼ��x ����λ��
		x_Quotient = m_charType>>4;//��ʼ��x ��λ��

		y_Remainder = m_Wide&0xF;//������y ����λ��
		y_Quotient = m_Wide>>4;//������y ��λ��

		x_Value = 0xFFFF >> x_Remainder;//��������λ
		y_Value = 0xFFFF << (15- y_Remainder);//��������ʣ��λ

		//��ȱ�ʾx y��ͬһ���ֶ���
		if(x_Quotient == y_Quotient)
		{
			z_Value = y_Value &  x_Value;//�õ�x y֮������λ
			Buffer_CodeBar[ x_Quotient ] |= z_Value;//�õ��������� ��������ƫ�������������̵�λ��

		}
		else
		{
			//��ʾx y����û����ͬһ���ֶ���
			//�����x y ���������ֶ�

			Buffer_CodeBar[ x_Quotient] |= x_Value;//�����ʼ��x ���ֶ�
			Buffer_CodeBar[ y_Quotient] |= y_Value;//��������y ���ֶ�
			x_Quotient += 1;//ָ����������ֽ�
			while(x_Quotient < y_Quotient)
			{
				Buffer_CodeBar[ x_Quotient++] = 0xFFFF;
			}
		}
		m_len--;
	}
	g_CalcPrintPos = s_PrintParameters.m_positions;//������
	if(p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
	{

		for (m_Wide=0;m_Wide<BUFFER_SHORT_LENGTH;m_Wide++)
		{
			*p_ListDataDot++ = Buffer_CodeBar[m_Wide];
		}
	}
	else
	{
		ChangeBuffer();
		for (m_Wide=0;m_Wide<BUFFER_SHORT_LENGTH;m_Wide++)
		{
			*p_ListDataDot++ = Buffer_Dataflash[m_Wide];
		}
	}
	com = 0xAA0A;
	if(Receive_count != 0)
	{
		m_Reg_R0 = (*p_OcAndGDAdr);
		m_GetData = PrinterCore();//���ε��س�
		if(m_GetData == 0x0D)
		{
			com = 0;
		}
		else if(m_GetData == 0x00)
		{
			com = 0;//???????????????????
		}
		else
		{
			//--��ԭ�������ݸ���������
			__SETPRIMASK();
			(*p_OcAndGDAdr) = m_Reg_R0;
			Receive_count++;
			__RESETPRIMASK();
		}

	}
	if(Receive_count == 0)
	{
		g_CurveCountFlag = 0xAA30;//���û�����ݴ�ӡ�������ݴ�ӡ����
	}
	g_0D0AFlag = com;
	if(g_CurveCountFlag < 0xAA18)
	{
		return PROCESS_CONTINUE;
	}
	else
	{
		g_CurveCountFlag = 0;
		return PROCESS_FINISH;
	}
}
/*********************************************************************************************************
** Function name:       __ESC36Order
** Descriptions:       ���������Զ�����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_23_Order(void)
{
	unsigned short i;
	m_GetData = PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_23 Data=%X",m_GetData);
#endif	
	for(i=0;i<20;i++)
	{
		g_cruve_arry[i] = 0;
	}
	if(m_GetData & 1)
	{
		g_cruvefalg = 0xAAAA;
	}
	else
	{
		g_cruvefalg = 0;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC_6F_Order
** Descriptions:       1B 6E n ���ô�ӡ�������ٶ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_6E_Order(void)
{
	unsigned short i;
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_6E Data=%X\r\n",m_GetData);
#endif	
	//=0 ��ʾ25mm/s !=0 ��ʾ 50mm/s
	i = m_GetData;
	if(i < 25)
	{
		i = 25;
	}
	if(i > 80)
	{
		i = 80;
	}
	g_SpeedChoice = 31250/i;
	while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);
	if (g_SavePrintPos == g_CalcPrintPos)
	{
		p_ListPrease->m_MotoRunTime = g_SpeedChoice;
	}
		return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC_6F_Order
** Descriptions:       1B 6F n ���ô�ӡ�ֱ���
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_6F_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_6F Data=%X\r\n",m_GetData);
#endif	
	m_GetData &= 3;
	if(m_GetData == 2)
	{
		m_GetData = 3;
	}

	g_PrinterDip = m_GetData;

	while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);
	if (g_SavePrintPos == g_CalcPrintPos)
	{
		p_ListPrease->m_PrinterDip	= g_PrinterDip;

		if(g_PrinterDip == 3)
		{
			g_ThType = 0; //�������ȷ�ʽ
		}
		else
		{
			g_ThType = 1;//ȫ�����ȷ�ʽ
		}
		p_ListPrease->m_ThType = g_ThType;
	}
	return PROCESS_CONTINUE;
}

/*
*******************************************************************************************************************
[��ʽ]	ASCII��		ESC * m nL nH d1...dk
		ʮ��������	1B 2A m nL nH d1...dk
		ʮ������		27 42 m nL nH d1...dk
[��Χ]	m = 0, 1, 32, 33
		0 �� nL �� 255
		0 �� nH �� 3
		0 �� d ��255
[����]	ѡ����m ָ����һ��λͼģʽ��λͼ������nL ��nH ȷ����
[ע��]	���m��ֵ�����涨��Χ��nL ���������ݱ���Ϊ��ͨ���ݴ�����
		�����ӡ������nL��nH�������ܵĵ���ΪnL + nH �� 256��
		λͼ������ǰ����Ĳ��ֱ��ص���
*******************************************************************************************************************
*/
unsigned int __ESC_2A_Order(void)
{
	unsigned int	m_Reg_R0;
	if (g_CalcPrintPos >= m_SaverightPos)
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
		return PROCESS_FINISH;
	}
	g_finishFlag = PROCESS_CONTINUE;
	m_charType = PrinterCore();//�õ���ӡ��ʽ
	p_ListPrease->m_PrintLineSpace = 0;
	p_ListPrease->m_MapFlag = 0xAA;
	//***********************
	m_high = (m_charType>> 4)+1;//�õ�ͼ�εĸ߶��ֽ�
	if((m_charType & 0x0f) != 0)
	{
		m_Wide = 1;
	}
	else
	{
		m_Wide = 2;
	}
	//m_Wide = (m_charType & 0x0f)+1;//�õ��Ŵ�ı���
	//***********************
	m_len = PrinterCore();//�õ�ͼ�γ��ȵ�8λ
	m_GetData = PrinterCore();//�õ�ͼ�γ��ȸ�8λ
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_2A Data=%X",m_GetData);
#endif
	m_len |= ((m_GetData << 8) & 0x300);//�õ�ͼ�εĳ���
	//----------------------------
	if ((m_len * m_Wide) > (m_SaverightPos - g_CalcPrintPos))
	{
		m_Reg_R0 = m_SaverightPos - g_CalcPrintPos;//��ӡ����
		m_Reg_R0 = (m_Reg_R0 * DiV_config[m_Wide]) >> 16;//�õ�����
	}
	else
	{
		m_Reg_R0 = m_len;//
	}
	g_mapCount = m_len * m_high;//�������ݳ���
	g_CalcPrintPos += m_Reg_R0 * m_Wide;

	//---�����24����߶ȴ�ӡ�ĳ���Ӧ��Ҫ����3----------------------------------
	//**************************************************************************
	*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
	*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
	//-------------ͼ�εĿ������п��ܳ���255��
	*p_ListDataDot++ = (m_Reg_R0 << 4) | m_Wide;//�ַ����ȷŴ�
	*p_ListDataDot++ = ((m_high*8) << 4) | 1;//ͼ�εĸ߶Ȳ������仯
	//-------------
	if ((g_CalcPrintPos + s_PrintParameters.m_CharSpace) <= m_SaverightPos)
	{
		*p_ListDataDot++ = m_UPDown | s_PrintParameters.m_CharSpace;//���¶�����ַ����
		g_CalcPrintPos += s_PrintParameters.m_CharSpace;
	}
	else
	{
		//m_ProcessFlag = PROCESS_FINISH;
		g_finishFlag = 	PROCESS_FINISH;
		*p_ListDataDot++ = m_UPDown |(m_SaverightPos - g_CalcPrintPos);//���¶�����ַ����
		g_CalcPrintPos = m_SaverightPos;
	}
	if (p_ListPrease->m_PrintLineHigh < (m_high*8) )
	{
		p_ListPrease->m_PrintLineHigh = m_high*8;
	}
	//**************************************************************************
	if (p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
	{
	//**********************̨��*******************************
		if (m_high >1)
		{
			MAPDot24NOR(m_Reg_R0);
		}
		else
		{
			MAPDot8NOR(m_Reg_R0);
		}
	}
	else
	{
	//**********************�����*******************************
		if (m_high >1)
		{
			MAPDot24FX(m_Reg_R0);
		}
		else
		{
			MAPDot8FX(m_Reg_R0);
		}
	}
	while(g_mapCount > 0)
	{
		PrinterCore();
		g_mapCount--;
	}
	p_ListPrease->m_PrintLineSpace = 0;
	return g_finishFlag;

}

/*********************************************************************************************************
** Function name:       __ESC_4D_Order
** Descriptions:       1B 4D ѡ���ַ�
[��ʽ] ASCII �� ESC M n 
ʮ�������� 1B 4D n 
ʮ������ 27 77 n 
[��Χ] n = 0, 1, 48, 49 
[����] ѡ������n 
���� 0,48 ѡ���׼ ASCII ������(12 �� 24) 
1,49 ѡ��ѹ�� ASCII ������(9 �� 17)
*********************************************************************************************************/

unsigned int __ESC_4D_Order(void)
{
	g_Char24_17 = PrinterCore()&1;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_4D Data=%X",g_Char24_17);
#endif	
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:       __ESC4BOrder
** Descriptions:       1B 4B ��ӡͼ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_4B_Order(void)
{
	unsigned int	m_Reg_R0;
	if (g_CalcPrintPos >= m_SaverightPos)
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
		return PROCESS_FINISH;//��ӡһ������
	}
 	g_finishFlag = PROCESS_CONTINUE;
	//***********************
	m_high = 1;//�õ�ͼ�εĸ߶��ֽ�
	m_Wide = s_PrintParameters.m_HoriZoomOut;//�õ��Ŵ�ı���
	//***********************
	m_len = PrinterCore();//�õ�ͼ�γ��ȵ�8λ
	m_GetData = PrinterCore();//�õ�ͼ�γ��ȸ�8λ
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_4B Data=%X",m_GetData);
#endif
	m_len |= ((m_GetData << 8) & 0x300);//�õ�ͼ�εĳ���
	//----------------------------
	if ((m_len * m_Wide) > (m_SaverightPos - g_CalcPrintPos))
	{
		m_Reg_R0 = m_SaverightPos - g_CalcPrintPos;//��ӡ����
		m_Reg_R0 = (m_Reg_R0 * DiV_config[m_Wide]) >> 16;//�õ�����
	}
	else
	{
		m_Reg_R0 = m_len;//
	}
	g_mapCount = m_len;//�������ݳ���
	g_CalcPrintPos += m_Reg_R0 * m_Wide;
	//---�����24����߶ȴ�ӡ�ĳ���Ӧ��Ҫ����3----------------------------------
	//**************************************************************************
	*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
	*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
	//-------------ͼ�εĿ������п��ܳ���255��
	*p_ListDataDot++ = (m_Reg_R0 << 4) | m_Wide;//�ַ����ȷŴ�
	*p_ListDataDot++ =  0x80 | s_PrintParameters.m_VertZoomOut;//�߶ȸ���Ŵ����仯
	//-------------
	if ((g_CalcPrintPos + s_PrintParameters.m_CharSpace) <= m_SaverightPos)
	{
		*p_ListDataDot++ = m_UPDown | s_PrintParameters.m_CharSpace;//���¶�����ַ����
		g_CalcPrintPos += s_PrintParameters.m_CharSpace;
	}
	else
	{
		g_finishFlag = PROCESS_FINISH;
		*p_ListDataDot++ = m_UPDown |(m_SaverightPos - g_CalcPrintPos);//���¶�����ַ����
		g_CalcPrintPos = m_SaverightPos;
	}
	if (p_ListPrease->m_PrintLineHigh < (m_high*8*s_PrintParameters.m_VertZoomOut) )
	{
		p_ListPrease->m_PrintLineHigh = m_high*8*s_PrintParameters.m_VertZoomOut;
	}
	//********************************************************
	if (p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
	{
	//**********************̨��*******************************
		MAPDot8NOR(m_Reg_R0);
		//MAPDot8FX(m_Reg_R0);
	}
	else
	{
	//**********************�����*******************************
		MAPDot8FX(m_Reg_R0);
	}
	while(g_mapCount > 0)
	{
		PrinterCore();
		g_mapCount--;
	}
	p_ListPrease->m_PrintLineSpace = 0;
	return g_finishFlag;
}
/*********************************************************************************************************
** Function name:       __ESC36Order
** Descriptions:       ��ӡС�ַ���
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_36_Order(void)
{
	s_PrintParameters.m_CharType = TYPE_LITTLECHAR;//Ĭ��Ϊ0��ʾ��ӡ���Ǻ���,С��80�ı�ʾ��ӡ�����ַ�
	s_PrintParameters.m_Charlist = 1;//Ĭ�ϴ�ӡ�ַ���1
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC37Order
** Descriptions:       ��ӡС�ַ���
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_37_Order(void)
{
//	s_PrintParameters.m_CharType = TYPE_LITTLECHAR;//Ĭ��Ϊ0��ʾ��ӡ���Ǻ���,С��80�ı�ʾ��ӡ�����ַ�
//	s_PrintParameters.m_Charlist = 2;//Ĭ�ϴ�ӡ�ַ���1
	PrinterCore();
	PrinterCore();
	PrinterCore();
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC39Order
** Descriptions:       
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
ʮ������ ��1B 39 n
ѡ���ӡ��˫�ֽڱ��� 
��n=0 ʱ��ѡ��GBK���� 
��n=1 ʱ��ѡ��UTF8���� 
��n=3 ʱ��ѡ��BIG5���� 
��n=4 ʱ��ѡ��Shift-JIS���� 
��n=5 ʱ��ѡ��EUC-KR����
*********************************************************************************************************/
unsigned int __ESC_39_Order(void)
{
	
	g_ChineseEnco = PrinterCore() & 0xF;//2A
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_39 Data=%X",g_ChineseEnco);
#endif	
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
  ** Function name:       __FF_Order
  ** Descriptions:       �ڱ궨λ
  ** input parameters:    ��
  ** output parameters:   ��
  ** Returned value:      ��
  *********************************************************************************************************/
unsigned int __ESC_38_Order(void)
 {
 	unsigned int	m_Reg_R0;
 	if(s_PrintrConfig.m_ChineseFont == PRINTTYPE_24)
 	{
 		s_PrintParameters.m_CharType = TYPE_CHINESE;
 		s_PrintParameters.m_ChineseCharType = TYPE_CHIN24X24;
 		return PROCESS_CONTINUE;
 	}
 	//m_Reg_R0 = g_Order_count;//Ԥ�ȱ���һ��ȡ���������λ��
 	m_Reg_R0 = (*p_OcAndGDAdr);//Ԥ�ȱ���һ��ȡ���������λ��
 	m_GetData =  PrinterCore();
 	if(m_GetData > 7)
 	{
		__SETPRIMASK();
		Receive_count += 1;
		//g_Order_count = m_Reg_R0 ;
		(*p_OcAndGDAdr) = m_Reg_R0;
		__RESETPRIMASK();
		s_PrintParameters.m_CharType = TYPE_CHINESE;
 	}
 	else
 	{
		m_GetData &= 7;
		if(m_GetData < 6)
		{
			//С��6��ʾ��ӡ���Ǻ���
			s_PrintParameters.m_CharType = TYPE_CHINESE;
			s_PrintParameters.m_ChineseCharType = TYPE_CHIN16X16 + m_GetData;
		}
		else
		{
			//���ڵ���6���ӡ��ASC�ַ�
			s_PrintParameters.m_CharType = TYPE_ENGLISH;
			s_PrintParameters.m_CharRepertoire = TYPE_CHIN16X16 + m_GetData;
		}
 	}
	#ifdef	PRINT_TYPE_48
			s_PrintParameters.m_CharType = TYPE_CHINESE;
			s_PrintParameters.m_ChineseCharType = TYPE_CHIN16X16;
	#endif
	return PROCESS_CONTINUE;
 }

/*********************************************************************************************************
** Function name:       __ESC63Order
** Descriptions:       1B 63 ����������
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_63_Order(void)   //Reads incoming command data from the printer buffer Interprets it & Sets the print direction (Forward or Reverse)
{
#ifdef DEBUG_BT_MESSAGE_ENABLE	
	MyPrintf("---------------__ESC_63_Order----------------------\r\n");
#endif	
	
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_63 g_DriverAFlag=%X",g_DriverAFlag);
#endif		
	if (g_DriverAFlag == 0xaaaa)
	{
		m_GetData =  PrinterCore();
		m_GetData =  PrinterCore();		
	}
	else
	{
		m_GetData =  PrinterCore();
#ifdef SOLUTION_REVERSE_PRINT          //To Avoid reverse printing 
   s_PrintParameters.m_PrintDir = PRINT_DIRECT_NOR;
#else		
		if((m_GetData & 1) == 1)
		{
#ifdef DEBUG_BT_MESSAGE_ENABLE	
	MyPrintf("---------------(FX)----------------------\r\n");
#endif			
			s_PrintParameters.m_PrintDir = PRINT_DIRECT_FX;
		}
		else
		{
			s_PrintParameters.m_PrintDir = PRINT_DIRECT_NOR;
		}
#endif		
		if(g_CalcPrintPos == g_SavePrintPos)
		{
			p_ListPrease->m_PrintDir = s_PrintParameters.m_PrintDir;
			return PROCESS_START;//��ת��ProcessStart
		}
	}
	return PROCESS_CONTINUE;
}

/*
*******************************************************************************************************************
[��ʽ]	ASCII��		ESC J n
		ʮ��������	1B 4A n
		ʮ������		27 74 n
[��Χ]	0 ��n �� 255
[����]	��ӡ���������ݲ���ֽ[ n �� ���������ƶ���λ] Ӣ�硣
[ע��]	��ӡ�����󣬽���ǰ��ӡλ���������ס�
		��ֽ���벻��ESC 2 ��ESC 3�������õ�Ӱ�졣
		����������ƶ���λ��GS P�趨��
		��׼ģʽ�£�ʹ�������ƶ���λ��
		��ҳģʽ�£����ݴ�ӡ����ķ���ʹ�ӡ��ʼλ����ѡ��ʹ�������ƶ���λ�����
		�ƶ���λ����ѡ��ʽ���£�
		1������ӡ��ʼλ����ESC T����Ϊ��ӡ��������Ͻǻ����½�ʱ��ʹ�������ƶ���λ��
		2������ӡ��ʼλ����ESC T����Ϊ��ӡ��������½ǻ����Ͻ�ʱ��ʹ�ú����ƶ���λ��
		�����ֽ������956 mm���������������룬ȡ�����롣
[�ο�] GS P
*******************************************************************************************************************
*/
unsigned int __ESC_4A_Order(void)
{
	if (g_CalcPrintPos > g_SavePrintPos)
	{
		g_MAP_DRIVE = 0xaa;
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
		return PROCESS_FINISH;//��ӡһ������

	}
	g_finishFlag = PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_4A Data=%X",m_GetData);
#endif	
	g_MAP_DRIVE = 0;
	if(m_GetData < 0x19)
	{
		m_GetData = 0;
	}
	else
	{
		m_GetData -= 0x18;
	}
	if(m_GetData != 0)
	{
		p_ListPrease->m_PrintLineHigh = m_GetData;//Ĭ��һ�еĸ߶�Ϊ8;
		g_finishFlag = PROCESS_FINISH;//��ӡһ������

	}
	return g_finishFlag;
}

/*
*******************************************************************************************************************
[��ʽ]	ASCII��		ESC d n
		ʮ��������	1B 64 n
		ʮ������		27 100 n
[��Χ]	0 ��n �� 255
[����]	��ӡ������������ݲ���ǰ��ֽn�У��ַ��У���
[ע��]	�������ӡ���Ĵ�ӡ��ʼλ�����������ס�
		�����Ӱ����ESC 2 ��ESC 3���õ��м�ࡣ
		�����ֽ����Ϊ1016 mm���������ֵ����1016 mmʱ��ȡ���ֵ��
[�ο�] ESC 2, ESC 3
*******************************************************************************************************************
*/
unsigned int __ESC_64_Order(void)
{
	if (g_CalcPrintPos > g_SavePrintPos)
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
		return PROCESS_FINISH;//��ӡһ������
	}
	g_finishFlag = PROCESS_CONTINUE;
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_64 Data=%X",m_GetData);
#endif
	if (m_GetData != 0)
	{
		p_ListPrease->m_PrintLineHigh = m_GetData * g_0D0AHigh;//Ĭ��һ�еĸ߶�Ϊ8;
		g_finishFlag = PROCESS_FINISH;//��ӡһ������
	}
#ifdef DEBUG_CODE_L1
    MyPrintf("ESC_64_g_finishFlag=%X\r\n",g_finishFlag);
#endif	
	return g_finishFlag;
}

/*********************************************************************************************************
** Function name:       __ESC64Order
** Descriptions:       //1B 66 n m ��ӡ�ո�����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_66_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_66 Data=%X",m_GetData);
#endif	
	g_finishFlag = PROCESS_CONTINUE;
	if (m_GetData == 1)
	{
		if (g_CalcPrintPos > g_SavePrintPos)
		{
			__SETPRIMASK();
			Receive_count += 3;
			//g_Order_count = m_OrderSave ;
			(*p_OcAndGDAdr) = m_OrderSave;
			__RESETPRIMASK();
			return PROCESS_FINISH;//��ӡһ������
		}
		m_GetData =  PrinterCore();
		if (m_GetData != 0)
		{
			p_ListPrease->m_PrintLineHigh = m_GetData * g_0D0AHigh;//Ĭ��һ�еĸ߶�Ϊ8;
			return PROCESS_FINISH;//��ӡһ������

		}
	}
	else
	{
		m_GetData =  PrinterCore();
		if (m_GetData != 0)
		{
			m_GetData = (g_HTCharSpace + s_PrintParameters.m_CharSpace) * m_GetData;//�õ��ո�Ŀ���
			if((g_CalcPrintPos + m_GetData)  >= m_SaverightPos)
			{
				g_finishFlag = PROCESS_FINISH;//��ӡһ������
			}
			else
			{
				*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
				*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
				*p_ListDataDot++ = m_GetData;
				g_CalcPrintPos += m_GetData;
			}
		}
	}
	return g_finishFlag;
}
//extern  unsigned short g_ProFlagVelue;
//unsigned short prolabadvle(void)
//{
//	unsigned short i,data_L,data_H,k,j,com;
//	unsigned short m_LabValue_H,m_LabValue_L,m_IFace;
//	PRINTER_PDL.SYS._WDG_ReloadCounter();
//	
////SendChar(data_H);
////SendChar(data_L);
////SendChar(s_PrintrConfig.m_PE_LabValue_H);
//	return 5;

//}
unsigned short g_LabPrintEndF;
unsigned int __ESC_69_Order(void)
{
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_69");
#endif	
	if (g_CalcPrintPos > g_SavePrintPos)
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
		return PROCESS_FINISH;//��ӡһ������
	}	
	
	if(g_PaperType)
	{
		return PROCESS_CONTINUE;
	}
while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);
	p_ListPrease->m_LeftFreeDot = 0;
	p_ListPrease->m_PrintLineHigh = 800;//��ǰ��10cm
	p_ListPrease->m_LableStopFlag = 0xA5A1;

	return PROCESS_FINISH;
}

/*********************************************************************************************************
** Function name:       __ESC6COrder
** Descriptions:       1B 6C n ��������
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_6C_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_6C Data=%X\r\n",m_GetData);
#endif	
	m_GetData = m_GetData *(g_HTCharSpace + s_PrintParameters.m_CharSpace);
	if((s_PrintParameters.m_Righttpos - m_GetData) > 48)
	{
		s_PrintParameters.m_Liftpos = m_GetData;
		if (g_SavePrintPos == g_CalcPrintPos)
		{
			g_SavePrintPos = s_PrintParameters.m_Liftpos;

			p_ListPrease->m_LeftFreeDot = s_PrintParameters.m_Liftpos;
			g_CalcPrintPos = s_PrintParameters.m_Liftpos;//��ӡ���ݵ���ʼλ��
			g_SavePrintPos = g_CalcPrintPos;

		}
		if (s_PrintParameters.m_Liftpos > g_CalcPrintPos)
		{
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
			*p_ListDataDot++ = m_GetData - g_CalcPrintPos;
			g_CalcPrintPos = s_PrintParameters.m_Liftpos;
		}
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC51Order
** Descriptions:       1B 51 n ����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_51_Order(void)
{
	unsigned int	m_Reg_R0;
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_51 Data=%X",m_GetData);
#endif	
	m_GetData = m_GetData *(g_HTCharSpace + s_PrintParameters.m_CharSpace);

	m_Reg_R0 = PRINT_HEAD_LENGTH - (m_GetData + s_PrintParameters.m_LineSpace);

	if (m_Reg_R0 > 48)
	{
		s_PrintParameters.m_Righttpos = PRINT_HEAD_LENGTH - m_GetData;
		if (m_SaverightPos > g_CalcPrintPos)
		{
			m_SaverightPos = s_PrintParameters.m_Righttpos;
		}
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC_31_Order
** Descriptions:       1B 31 n �м��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_31_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_31 Data=%X",m_GetData);
#endif	
	s_PrintParameters.m_LineSpace = m_GetData;
	if (g_SavePrintPos == g_CalcPrintPos)
	{
		p_ListPrease->m_PrintLineSpace = s_PrintParameters.m_LineSpace;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC_55_Order
** Descriptions:       1B 55 n ����Ŵ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_55_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_55 Data=%X",m_GetData);
#endif		
	if((m_GetData < 9) &&(m_GetData >0))
	{
		s_PrintParameters.m_HoriZoomOut = m_GetData;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       __ESC_56_Order
** Descriptions:       1B 56 n ����Ŵ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/

unsigned int __ESC_56_Order(void)
{
//	m_GetData =  PrinterCore();
//	if((m_GetData < 9) &&(m_GetData >0))
//	{
//		s_PrintParameters.m_VertZoomOut = m_GetData;
//	}
	
	m_GetData = PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_56 Data=%X",m_GetData);
#endif		
	if(m_GetData & 1)
	{
		s_PrintParameters.m_RotDegree = 3;	
	}
	else
	{
		s_PrintParameters.m_RotDegree = 0;	
	}
	
	return PROCESS_CONTINUE;
}


/*
��ʽ��ASCII�� ESC V n1 n2 data.1��data.n2
10 ���ƣ� 27 86 n1 n2 data.1��data.n2
16 ���ƣ� 1B 56 n1 n2 data.1��data.n2
n1: �����λ��Ч��
n1.0=1 ʱ����ӡ�����ߴ�ӡ��ǰͼ��
n1.0=0 ʱ����ӡ���������߶ȴ�ӡ��ǰͼ��
n1.1=1 ʱ����ӡ��������ӡ��ǰͼ��
n1.1=0 ʱ����ӡ�����������ȴ�ӡ��ǰͼ��
n2:ÿһ���з������ݵ��ֽ������������ȴ�ӡʱ��n2
����ȡ 72������һ����Ϊ 576 ���㣬ÿ 8 ����һ��
�ֽڣ�8*72����������ӡʱ n2 ���ȡ 36.
Data.1~data.n2��n2 ���ֽ�ͼ�����ݡ�
��ָ�������ˮƽһ����ͼ�����ݴ�ӡ���������Һ��
��������ӡ��


��
1F 28 63 0A 00 1B 40 32 9A 01 00 C4 8F 1B 40
��
53 E7 3D 08 30 96 01 26 
53 00 00 00 00 07 05 51

1F 28 70 00 
*/
const unsigned char ret53[]={0x53,0xE7,0x3D,0x08,0x30,0x96,0x01,0x26,0x53,0x00,0x00,0x00,0x00,0x07,0x05,0x51,0xFF};
const unsigned char ret2870[]={
0x5b,0x50,0x72,0x69,0x6e,0x74,0x65,0x72,0x20,0x50,0x61,0x72,0x61,0x6d,0x65,0x74,
0x65,0x72,0x73,0x5d,0x0d,0x0a,0x56,0x45,0x52,0x53,0x49,0x4f,0x4e,0x3a,0x56,0x45,
0x52,0x53,0x49,0x4f,0x4e,0x20,0x48,0x44,0x34,0x2e,0x30,0x33,0x20,0x32,0x30,0x32,
0x31,0x2d,0x31,0x32,0x2d,0x32,0x30,0x64,0x54,0x46,0x0d,0x0a,
0x4d,0x6f,0x64,0x65,0x6c,0x4e,0x61,0x6d,0x65,0x3a,0x50,0x72,0x69,0x6e,0x74,0x65,
0x72,0x0d,0x0a,0x4d,0x6f,0x64,0x65,0x6c,0x53,0x4e,0x4f,0x3a,0x30,0x30,0x30,0x30,
0x0d,0x0a,0x42,0x61,0x75,0x64,0x72,0x61,0x74,0x65,0x3a,0x31,0x31,0x35,0x32,0x30,
0x30,0x0d,0x0a,0x48,0x65,0x61,0x74,0x20,0x44,0x65,0x6e,0x73,
0x69,0x74,0x79,0x3a,0x4e,0x6f,0x72,0x6d,0x61,0x6c,0x0d,0x0a,0x44,0x65,0x66,0x61,
0x75,0x6c,0x74,0x20,0x63,0x6f,0x64,0x65,0x20,0x70,0x61,0x67,0x65,0x3a,0x47,0x42,
0x31,0x38,0x30,0x33,0x30,0x28,0x32,0x35,0x35,0x29,0x0d,0x0a,0x46,0x6f,0x6e,0x74,
0x54,0x79,0x70,0x65,0x3a,0x31,0x32,0x78,0x32,0x34,0x0d,0x0a,
0x4c,0x69,0x6e,0x65,0x20,0x46,0x65,0x65,0x64,0x20,0x43,0x6d,0x64,0x3a,0x30,0x41,
0x0d,0x0a,0x49,0x64,0x6c,0x65,0x20,0x54,0x69,0x6d,0x65,0x3a,0x30,0x20,0x73,0x65,
0x63,0x0d,0x0a,0x50,0x6f,0x77,0x65,0x72,0x20,0x44,0x6f,0x77,0x6e,0x20,0x54,0x69,
0x6d,0x65,0x3a,0x30,0x20,0x73,0x65,0x63,0x0d,0x0a,0x46,0x65,
0x65,0x64,0x20,0x4d,0x61,0x78,0x3a,0x32,0x30,0x30,0x20,0x6d,0x6d,0x0d,0x0a,0x50,
0x61,0x67,0x65,0x20,0x4d,0x61,0x78,0x3a,0x32,0x30,0x30,0x20,0x6d,0x6d,0x0d,0x0a,
0x4d,0x61,0x78,0x20,0x48,0x65,0x61,0x74,0x20,0x44,0x6f,0x74,0x73,0x3a,0x31,0x32,
0x38,0x0d,0x0a,0x48,0x65,0x61,0x74,0x20,0x6f,0x6e,0x20,0x54,
0x69,0x6d,0x65,0x3a,0x38,0x35,0x30,0x0d,0x0a,0x48,0x65,0x61,0x74,0x20,0x6f,0x66,
0x66,0x20,0x54,0x69,0x6d,0x65,0x3a,0x31,0x30,0x30,0x0d,0x0a,0x53,0x70,0x65,0x65,
0x64,0x4c,0x69,0x6d,0x69,0x74,0x3a,0x37,0x35,0x28,0x37,0x35,0x2e,0x31,0x29,0x20,
0x6d,0x6d,0x2f,0x73,0x0d,0x0a,0x4e,0x6f,0x20,0x50,0x61,0x70,
0x65,0x72,0x20,0x41,0x44,0x3a,0x30,0x78,0x32,0x30,0x20,0x30,0x2e,0x34,0x56,0x0d,
0x0a,0x42,0x6c,0x61,0x63,0x6b,0x20,0x4d,0x61,0x72,0x6b,0x20,0x41,0x44,0x3a,0x30,
0x78,0x38,0x30,0x20,0x31,0x2e,0x36,0x56,0x0d,0x0a,0x4e,0x6f,0x20,0x50,0x61,0x70,
0x65,0x72,0x20,0x43,0x6c,0x65,0x61,0x72,0x20,0x42,0x75,0x66,
0x3a,0x44,0x69,0x73,0x61,0x62,0x6c,0x65,0x0d,0x0a,0x55,0x53,0x42,0x20,0x54,0x79,
0x70,0x65,0x3a,0x50,0x72,0x69,0x6e,0x74,0x65,0x72,0x0d,0x0a,0x55,0x53,0x42,0x20,
0x56,0x49,0x44,0x3a,0x30,0x78,0x34,0x42,0x34,0x33,0x0d,0x0a,0x55,0x53,0x42,0x20,
0x50,0x49,0x44,0x3a,0x30,0x78,0x33,0x35,0x33,0x38,0x0d,0x0a,
0x55,0x53,0x42,0x20,0x56,0x65,0x6e,0x64,0x6f,0x72,0x3a,0x0d,0x0a,0x55,0x53,0x42,
0x20,0x50,0x72,0x6f,0x64,0x75,0x63,0x74,0x3a,0x0d,0x0a,0x5b,0x4c,0x41,0x42,0x45,
0x4c,0x20,0x50,0x61,0x72,0x61,0x6d,0x65,0x74,0x65,0x72,0x73,0x5d,0x0d,0x0a,0x4c,
0x61,0x62,0x65,0x6c,0x20,0x4d,0x6f,0x64,0x65,0x3a,0x4e,0x6f,
0x0d,0x0a,0x47,0x61,0x70,0x20,0x41,0x44,0x3a,0x30,0x78,0x46,0x46,0x20,0x33,0x2e,
0x32,0x56,0x0d,0x0a,0x4d,0x61,0x78,0x20,0x50,0x61,0x67,0x65,0x20,0x4c,0x65,0x6e,
0x3a,0x31,0x35,0x30,0x20,0x6d,0x6d,0x0d,0x0a,0x53,0x65,0x6e,0x73,0x6f,0x72,0x20,
0x44,0x75,0x74,0x79,0x3a,0x37,0x30,0x25,0x0d,0x0a,0x4c,0x65,
0x61,0x73,0x74,0x20,0x41,0x44,0x20,0x64,0x69,0x66,0x66,0x20,0x72,0x65,0x71,0x75,
0x69,0x72,0x65,0x64,0x3a,0x30,0x78,0x31,0x38,0x20,0x30,0x2e,0x33,0x56,0x0d,0x0a,
0x4c,0x61,0x62,0x65,0x6c,0x20,0x4c,0x61,0x6e,0x67,0x75,0x61,0x67,0x65,0x3a,0x4a,
0x50,0x4c,0x0d,0x0a,0x4c,0x61,0x62,0x65,0x6c,0x20,0x43,0x61,
0x6c,0x69,0x62,0x72,0x61,0x74,0x69,0x6f,0x6e,0x3a,0x41,0x55,0x54,0x4f,0x0d,0x0a,
0x46,0x6f,0x72,0x63,0x65,0x20,0x47,0x61,0x70,0x20,0x73,0x65,0x61,0x72,0x63,0x68,
0x3a,0x59,0x65,0x73,0x0d,0x0a,0x5b,0x42,0x54,0x20,0x50,0x61,0x72,0x61,0x6d,0x65,
0x74,0x65,0x72,0x73,0x5d,0x0d,0x0a,0x42,0x54,0x20,0x4d,0x6f,
0x64,0x65,0x3a,0x4e,0x6f,0x6e,0x65,0x0d,0x0a,0x42,0x54,0x20,0x4d,0x6f,0x64,0x75,
0x6c,0x65,0x3a,0x59,0x43,0x31,0x30,0x32,0x31,0x0d,0x0a,0x4e,0x41,0x4d,0x45,0x3a,
0x54,0x38,0x4c,0x2d,0x37,0x30,0x33,0x30,0x0d,0x0a,0x50,0x49,0x4e,0x3a,0x30,0x30,
0x30,0x30,0x0d,0x0a,0x42,0x54,0x20,0x54,0x79,0x70,0x65,0x3a,
0x38,0x30,0x30,0x36,0x30,0x34,0x0d,0x0a,0x42,0x44,0x41,0x3a,0x0d,0x0a,0x42,0x4c,
0x45,0x20,0x50,0x61,0x69,0x72,0x61,0x62,0x6c,0x65,0x3a,0x4e,0x6f,0x0d,0x0a,0x00,
};
unsigned int __US_28_Order(void)
{
	unsigned int	m_Reg_R0;
	//unsigned short  m_vvalue,m_Hvalue;
	unsigned short   i,k,count,m_prile,m_offset;
//	unsigned short m_zerolen;
	unsigned char m_dat;
	unsigned char m_dotBuffer[64];
	unsigned char mbuffer[128];
	if(g_CurveCountFlag == 0)
	{
		if (g_CalcPrintPos > g_SavePrintPos)////�ж��Ƿ������ʼλ��
		{
			__SETPRIMASK();
			Receive_count += 2;
			//g_Order_count = m_OrderSave ;
			(*p_OcAndGDAdr) = m_OrderSave;
			__RESETPRIMASK();
			//m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
			return PROCESS_FINISH;
		}
	}
	m_Reg_R0 = PrinterCore();
	if(m_Reg_R0 == 0x63)
	{//1F 28 63 0A 00 1B 40 32 9A 01 00 C4 8F 1B 40
		
		count = PrinterCore();
		PrinterCore();
		for(i=0;i<count;i++)
		{
			PrinterCore();
		}
		memset(mbuffer,0,128);
		i = 0;
		while(ret53[i] != 0xFF)
		{
			mbuffer[i] = ret53[i];
			i++;
		}
		
		if(g_ReturnEp == 0xA001)
		{
		 PRINTER_PDL.RS232._SendBuf((unsigned char *)mbuffer,i);
		}
		if(g_ReturnEp == 0xA002)
		{

		 PRINTER_PDL.TTL._SendBuf((unsigned char *)mbuffer,i);
		}	
		if(g_ReturnEp == 0xA003)
		{
			
		 PRINTER_PDL.USB._ReturnNBytes((unsigned char *)mbuffer,i);

		}	
		Delay1ms(3);
		return PROCESS_CONTINUE;		
	}
	if(m_Reg_R0 == 0x70)
	{//1F 28 63 0A 00 1B 40 32 9A 01 00 C4 8F 1B 40
		k = 0;
		i = 0;
		while(ret2870[k] != 0)
		{
			
			mbuffer[i] = ret2870[k];
			k++;
			i++;
			
			if(i > 31)
			{
				
				if(g_ReturnEp == 0xA001)
				{
				 PRINTER_PDL.RS232._SendBuf((unsigned char *)mbuffer,i);
				}
				if(g_ReturnEp == 0xA002)
				{

				 PRINTER_PDL.TTL._SendBuf((unsigned char *)mbuffer,i);
				}	
				if(g_ReturnEp == 0xA003)
				{
					
				 PRINTER_PDL.USB._ReturnNBytes((unsigned char *)mbuffer,i);
				}	
				memset(mbuffer,0,128);
	 			i = 0;
				Delay1ms(3);		
			}
		}

		if(i)
		{
			mbuffer[i++] = 0;
			if(g_ReturnEp == 0xA001)
			{
			 PRINTER_PDL.RS232._SendBuf((unsigned char *)mbuffer,i);
			}
			if(g_ReturnEp == 0xA002)
			{

			 PRINTER_PDL.TTL._SendBuf((unsigned char *)mbuffer,i);
			}	
			if(g_ReturnEp == 0xA003)
			{
				
			 PRINTER_PDL.USB._ReturnNBytes((unsigned char *)mbuffer,i);
			}	
			Delay1ms(3);	
		}
		return PROCESS_CONTINUE;		
	}	
	
	
	if(PrinterCore() != 0x50)
	{
		return PROCESS_CONTINUE;
	}
	m_len = PrinterCore();//�õ�һ���ֽڸ���
	m_len |= PrinterCore()<< 8;//�õ�����

//	m_vvalue = 1;
//	m_Hvalue = 1;
//	

	m_Reg_R0 = PrinterCore();
	

	
	memset(m_dotBuffer,0,64);
	count = m_Reg_R0/2;
	m_offset = 0;
	
	if(m_Reg_R0 == 0)
	{
		for (k=0;k<(m_len-1);k++)
		{
			m_dotBuffer[m_offset++] = PrinterCore();

		}		
	}
	else
	{
		for (i=0;i<count;i++)
		{
			m_dat = PrinterCore();
			m_prile = PrinterCore();
			for (k=0;k<m_prile;k++)
			{
				m_dotBuffer[m_offset++] = m_dat;
				if(m_offset > (BUFFER_SHORT_LENGTH*2))
				{
					break;
				}
			}
			
		}
	}
	m_offset = 0;
	for (i=0;i<BUFFER_SHORT_LENGTH;i++)
	{
		Buffer_CodeBar[i] = m_dotBuffer[m_offset++] << 8;
		Buffer_CodeBar[i] |= m_dotBuffer[m_offset++];
	}

	count = 24;
	m_Wide = 48;
	if(g_CurveCountFlag == 0)
	{

		*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
		p_MapCurListDataDot = p_ListDataDot;//�õ����ݴ�ŵ��׵�ַ

		*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
		//-------------ͼ�εĿ������п��ܳ���255��
		*p_ListDataDot++ = ( PRINT_HEAD_LENGTH << 4) | 1;//�ַ����ȷŴ�
		*p_ListDataDot++ =  0x80 | 1;//�߶ȸ���Ŵ����仯
		//-------------
		*p_ListDataDot++ = 0 ;//���¶�����ַ����
		g_CurveCountFlag = 0xAA00;
	}
	p_ListPrease->m_PrintLineSpace = 0;
	g_CurveCountFlag++;//�м�������һ
	p_ListPrease->m_PrintLineHigh = (g_CurveCountFlag & 0xff)*1;//����һ�еĸ߶�

	p_ListDataDot = p_MapCurListDataDot + 2;
	*p_ListDataDot = ((g_CurveCountFlag & 0xff) << 4) | 1;//�߶ȸ���Ŵ����仯

	p_ListDataDot = p_MapCurListDataDot + ((g_CurveCountFlag & 0xFF) - 1)*BUFFER_SHORT_LENGTH + 4;//�õ����ݴ�ŵ��׵�ַ



	g_CalcPrintPos = s_PrintParameters.m_positions;//������

	for (i=0;i<BUFFER_SHORT_LENGTH;i++)
	{
		*p_ListDataDot++ = Buffer_CodeBar[i];
	}

	if(g_CurveCountFlag < 0xAA18)
	{
		return PROCESS_CONTINUE;
	}
	else
	{
		g_CurveCountFlag = 0;
		return PROCESS_FINISH;
	}
}


/*********************************************************************************************************
** Function name:     unsigned int __ESC_57_Order(void)
** Descriptions:       1B 57 n ������Ŵ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_57_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_57 Data=%X",m_GetData);
#endif		
	if((m_GetData < 9) &&(m_GetData >0))
	{
		s_PrintParameters.m_VertZoomOut = m_GetData;
		s_PrintParameters.m_HoriZoomOut = m_GetData;
	}
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:       unsigned int __ESC_58_Order(void)
** Descriptions:       1B 58 n ������ͬ�Ŵ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_58_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_58 Data=%X",m_GetData);
#endif		
	if((m_GetData < 9) &&(m_GetData >0))
	{
		s_PrintParameters.m_HoriZoomOut = m_GetData;
	}
	m_GetData =  PrinterCore();
	if((m_GetData < 9) &&(m_GetData >0))
	{
		s_PrintParameters.m_VertZoomOut = m_GetData;
	}
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned int __ESC_5C_Order(void)
** Descriptions:      1B 5C  nL nH �Ժ���������ƶ���λ���ú������λ�ơ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
[��ʽ] ASCII �� ESC \ nL nH 
ʮ�������� 1B 5C nL nH 
ʮ������ 27 92 nL nH 
[��Χ] 0 �� nl �� 255��0 �� nH �� 255 
[����] �Ժ���������ƶ���λ���ú������λ�ơ�
�������ӡλ�����õ��൱ǰλ��[(nL + nH �� 256) �� ����������ƶ��� λ]����
[ע��] ? �����ɴ�ӡ��������ý������ԡ� 
����ӡλ�������ƶ�ʱ��nL + nH �� 256 = N�� 
����ӡλ�������ƶ�ʱ���ò��룺nL + nH �� 256 = 65536 - N��
��ӡ��ʼλ�ôӵ�ǰλ���ƶ���[N �� �����ƶ���λ���������ƶ���λ]�� 
����������ƶ���λ�� GS P �������á� ? �ڱ�׼ģʽ�£�ʹ�ú����ƶ���λ
*********************************************************************************************************/
unsigned int __ESC_5C_Order(void)
{
 	unsigned short i;
	i =  PrinterCore();
	m_GetData = PrinterCore();
	i += m_GetData << 8;
	m_GetData = i;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_5C Data=%X",m_GetData);
#endif		
	if((g_CalcPrintPos + m_GetData) > 380)
	{
		return PROCESS_CONTINUE;
	}
	if(m_GetData != 0)
	{
		//**************************************************************************
		*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
		*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
		*p_ListDataDot++ = m_GetData;
		g_CalcPrintPos += m_GetData;

	}
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:       unsigned int __ESC_44_Order(void)
** Descriptions:       //1B 44 n ����ˮƽ���ֵ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_44_Order(void)
{
	unsigned int	m_Reg_R0;
	for(m_Reg_R0=0;m_Reg_R0<20;m_Reg_R0++)
	{
		HTValue[m_Reg_R0] = 0;
	}
	m_Reg_R0 = 0;
	while (1)
	{
		m_GetData =  PrinterCore();
		if(m_GetData == 0)
		{
			break;
		}
		HTValue[m_Reg_R0++] = m_GetData;
	}
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:       unsigned int __ESC_44_Order(void)
** Descriptions:       //1B 45 n ����ˮƽ���ֵ
[��ʽ] ASCII �� ESC E n 
ʮ�������� 1B 45 n 
ʮ������ 27 69 n 
[��Χ] 0 �� n �� 255 
[����] ѡ���ȡ���Ӵ�ģʽ 
�� n �����λΪ 0 ʱ��ȡ���Ӵ�ģʽ��
�� n �����λΪ 1 ʱ��ѡ��Ӵ�ģʽ�� 
[ע��] 
n ֻ�����λ��Ч�� 

*********************************************************************************************************/
unsigned int __ESC_45_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_45 Data=%X",m_GetData);
#endif	
	//ѡ��Ӵ�ģʽ
	if((m_GetData & 1) == 0)
	{
		p_ListPrease->m_ThType = 0;
		s_PrintParameters.m_boldface = VALUE_DISABLE;//ȡ���Ӵ�ģʽ
	}
	else
	{
		p_ListPrease->m_ThType = 1;
		s_PrintParameters.m_boldface = VALUE_ENABLE;//ѡ��Ӵ�ģʽ
	}
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:       unsigned int __ESC_40_Order(void)
** Descriptions:       1B 40 ��ʼ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_40_Order(void)
{
	PrinterParameterInt();
	g_CRCValue = 0;
	return PROCESS_START;
}

/*********************************************************************************************************
[��ʽ]	ASCII��		ESC p m t1 t2
		ʮ��������	1B 70 m t1 t2
		ʮ������		27 112 m t1 t2
[��Χ]	m = 0, 1, 48, 49 0 �� t1 �� 255, 0 �� t2 �� 255
[����]	�����t1 ��t2 �趨��Ǯ�俪�����嵽��m ָ�������ţ�
		M		��������
		0,48	Ǯ�����������2
		1,49	Ǯ�����������5
[ע��]	Ǯ�俪������ߵ�ƽʱ��Ϊ[ t1 �� 2 ms]���͵�ƽʱ��Ϊ[ t2 �� 2 ms]��
		���t2 < t1,�͵�ƽʱ��Ϊ[ t1 �� 2 ms]��
[�ο�] DLE DC4
*********************************************************************************************************/
extern void  Delay1ms(unsigned short mdelay);
unsigned int __ESC_70_Order(void)
{
	unsigned short m_Htime,m_Ltime;
//	unsigned short i,j,k;

	PrinterCore();//�õ�Ǯ��������
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_70\r\n");
#endif
	m_Htime = PrinterCore();//�õ�����ʱ��

	m_Ltime = PrinterCore();//�õ�����ʱ��

	
//	PRINTER_PDL.SYS._BOX_EN();
//	Delay1ms(m_Htime*2);			
//	PRINTER_PDL.SYS._BOX_DIS();
//	Delay1ms(m_Ltime*2);	
//	


	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_72_Order(void)
** Descriptions:       1B 72 n ���ô�ӡ���
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_72_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_72 Data=%X\r\n",m_GetData);
#endif	
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_73_Order(void)
** Descriptions:       	1B 73 +/- ����/��С��ǰ�������
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_73_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_73 Data=%X\r\n",m_GetData);
#endif	
	if(m_GetData == 0x2D)//+
	{
		//��ʾ+
		m_GetData =  PrinterCore();
		g_THDeep = m_GetData * 10;
		g_THDeep |= 0x8000;//��ʾ--
	}
	else if(m_GetData == 0x2B)//-
	{
		m_GetData =  PrinterCore();
		g_THDeep = m_GetData * 10;
	}
	else
	{
		m_GetData =  PrinterCore();
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_2D_Order(void)
** Descriptions:       	1B 2D n �ϻ���
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_2D_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_2D Data=%X",m_GetData);
#endif
	s_PrintParameters.m_Score_NOR &= 2;
	
	if(m_GetData & 3)
	{
		s_PrintParameters.m_Score_NOR |= 1;	
		
		
		s_PrintParameters.m_Score_NOR |= (m_GetData & 3) << 4;	
	}
	
	return PROCESS_CONTINUE;
}

unsigned int __ESC_2F_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_2F Data=%X",m_GetData);
#endif	
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_2E_Order(void)
** Descriptions:       1B 2E n �»���
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_2E_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_2E Data=%X",m_GetData);
#endif
	s_PrintParameters.m_Score_NOR &= 1;
	
	if(m_GetData & 3)
	{
		s_PrintParameters.m_Score_NOR |= 2;	
		
		
		s_PrintParameters.m_Score_NOR |= (m_GetData & 3) << 4;	
	}

	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_2C_Order(void)
** Descriptions:       	1B 2C n �������ط�ʽ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_2C_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_2C Data=%X",m_GetData);
#endif	
	if(m_GetData & 1)
	{
		FlowFlag |= 0x40;
	}
	else
	{
		FlowFlag &= 0x3F;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_81_Order(void)
** Descriptions:       	1B 2E n ���û�������ģʽ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_81_Order(void)
{
	unsigned int	m_Reg_R0;
	m_Reg_R0 =  PrinterCore();//�޸�λ�ø���	
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_81 Data=%X\r\n",m_Reg_R0);
#endif

	Buffer_writer_I = &(p_ListPrease->m_ListBuffer[700]);
	p_PrCon = &s_PrintrConfig.m_InterFace;
	for(m_Wide=0;m_Wide<m_Reg_R0;m_Wide++)
	{
		m_GetData =  PrinterCore();
		m_len = (PrinterCore() << 8);
		m_len |= PrinterCore();
		p_PrCon[m_GetData] = m_len;
	}

#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE		//SavePrinterConfig() is commented out, as saving printer configuration to flash is not required and the paper feed issue is resolved.
//	SavePrinterConfig();  //(Modify: Kajal 28 Mar 2026)
#endif

	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:       unsigned int __ESC_82_Order(void)
** Descriptions:       ��ǩ��ֽ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_82_Order(void)
{
	unsigned short i;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_82\r\n");
#endif	
	while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);

//	SendChar(g_PaperRunToOut>>8);
//	SendChar(g_PaperRunToOut);
	p_ListPrease->m_LableFeedFlag = ENABLE_VAR;
	i = g_PaperRunToOut/4;//Ĭ��һ�еĸ߶�Ϊ8;
	p_ListPrease->m_PrintLineHigh  = i;
	if(i == 0)
	{
		p_ListPrease->m_PrintLineHigh  = 1;
	}
	return PROCESS_FINISH;

}

/*********************************************************************************************************
** Function name:       unsigned int __ESC_83_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_83_Order(void)
{
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_83\r\n");
#endif

	return PROCESS_FINISH;
}




/*********************************************************************************************************
** Function name:       unsigned int __ESC_61_Order(void)
** Descriptions:       1B 61 n ����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_61_Order(void)
{
	m_GetData =  PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_61 Data=%X",m_GetData);
#endif		
	m_GetData &= 3;
	if(m_GetData < 3)
	{
		s_PrintParameters.m_alignType = m_GetData;
	//	if(g_SavePrintPos == g_CalcPrintPos)
		{
			g_alignType = m_GetData;
		}
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_3D_Order(void)
** Descriptions:       1B 3D n ������ӡ��־
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_3D_Order(void)
{
	m_GetData = PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_3D Data=%X",m_GetData);
#endif	
	if(m_GetData & 1)
	{
		g_DriverAFlag = 0xaaaa;
	}
	else
	{
		g_DriverAFlag = 0;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_32_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_32_Order(void)
{
	s_PrintParameters.m_LineSpace = 6;
	p_ListPrease->m_PrintLineSpace = 6;
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_33_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_33_Order(void)
{
	
	m_GetData = PrinterCore();	
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_33 Data=%X",m_GetData);
#endif	
	if(m_GetData > 24)
	{
		m_GetData -= 24;
	}
	else
	{
		m_GetData = 0;
	}
	s_PrintParameters.m_LineSpace = m_GetData;
	p_ListPrease->m_PrintLineSpace = m_GetData;
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:       unsigned int __ESC_52_Order(void)
[����]     ѡ������ַ���
[��ʽ]     ASCII��         ESC     R    n
ʮ��������       1B     52    n
ʮ������         27     82    n
[��Χ]     0 <= n <= 13
[����]     �����±�ѡ��n��ֵ���ù����ַ���
n		�ַ���
0		����
1		����
2		�¹�
3		Ӣ��
4		���� I
5		���
6		�����
7		������I
8		�ձ�
9		Ų��
10		���� II
11		������ II
12		��������
13		����
14		˹��������
15		�й�
*********************************************************************************************************/


unsigned int __ESC_52_Order(void)
{
	m_GetData = PrinterCore();
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_52 Data=%X",m_GetData);
#endif	
	g_InternationChar = m_GetData & 0xF;



	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_74_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_74_Order(void)
{
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_74\r\n");
#endif
	PrinterCore();
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_7B_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
[��ʽ] ASCII �� ES { n 
ʮ�������� 1B 7B n 
ʮ������ 27 123 n 
[��Χ] 0 �� n �� 255 
[����] ѡ��/ȡ�����ô�ӡģʽ�� 
�� n �����λΪ 0 ʱ��ȡ�����ô�ӡģʽ�� 
�� n �����λΪ 1 ʱ��ѡ���ô�ӡģʽ�� 
[ע��] 
ֻ�� n �����λ��Ч�� 
������ֻ�ڱ�׼ģʽ�µ�������Ч�� 
��������ҳģʽ�£�ֻ�ı��ڲ���־λ�� 
�������ҳģʽ��ӡ��Ӱ�졣 
�ڵ��ô�ӡģʽ�£���ӡ���Ƚ�Ҫ��ӡ������ת 180 ��Ȼ���ӡ�� [Ĭ��ֵ] n
*********************************************************************************************************/
unsigned int __ESC_7B_Order(void)  //It will be printed as { on paper
{
	m_GetData =  PrinterCore();
#ifdef SOLUTION_REVERSE_PRINT          //To Avoid reverse printing (Modification: 07 April 2026)
   s_PrintParameters.m_PrintDir = PRINT_DIRECT_NOR;
#else	
	if((m_GetData & 1) == 1)
	{
		s_PrintParameters.m_PrintDir = PRINT_DIRECT_FX;
	}
	else
	{
		s_PrintParameters.m_PrintDir = PRINT_DIRECT_NOR;
	}
#endif	
	if(g_CalcPrintPos == g_SavePrintPos)
	{
		p_ListPrease->m_PrintDir = s_PrintParameters.m_PrintDir;
		return PROCESS_START;//��ת��ProcessStart
	}
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:       unsigned int __ESC_1D_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_1D_Order(void)
{
	m_GetData = PrinterCore();
	while( m_GetData != 0x0D)
	{
		m_GetData = PrinterCore();
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_A0_Order(void)
** Descriptions:       ����ʹ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_A0_Order(void)
{
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_A0\r\n");
#endif	
	while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);
	p_ListPrease->m_MotoRunDir = MOTO_REVERSE;
	#ifdef DEBUG  //4th Log  PF 16:45
	p_ListPrease->m_PrintLineHigh = 9/4;//Ĭ��һ�еĸ߶�Ϊ8;
#else 	
	p_ListPrease->m_PrintLineHigh = s_PrintrConfig.m_HotLineTOOUT/4;//Ĭ��һ�еĸ߶�Ϊ8;
#endif	
	return PROCESS_FINISH;
}

/*********************************************************************************************************
** Function name:       unsigned int __ESC_BA_Order(void)
** Descriptions:       ����ַд����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
1B BA 53 AA 35 55 A0 A1 A2 A3 ...... (4K����)
1B BA 53 AA 35 55 00 00 1C 00
*********************************************************************************************************/
unsigned int __ESC_BA_Order(void)
{
	unsigned int	m_Reg_R0;
	unsigned short i,j,data;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BA \r\n");
#endif
	i = PrinterCore();//0x53
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BA Data=%X\r\n",i);
#endif	
	if(i != 0x53)
		return PROCESS_CONTINUE;
	j = PrinterCore();//0xAA
	if((j-i) != 0x57)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x35
	if(i != 0x35)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x55
	if(i != 0x55)
		return PROCESS_CONTINUE;

	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss = m_Reg_R0 ;
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += (m_Reg_R0 << 8);
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += (m_Reg_R0 << 16);
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += m_Reg_R0 << 24;

//	ERASE_4K(m_GetDataAddrss);

	for(j=0;j<8;j++)
	{
		m_Reg_R0 = 0;
		for (i=0;i<256;i++)
		{
			m_GetData = PrinterCore() & 0xff;
			g_CRCValue += m_GetData;
			m_GetData = m_GetData << 8;
			data = PrinterCore() & 0xff;;
			g_CRCValue += data;
			m_GetData |= data;

			Buffer_writer_I[m_Reg_R0++] = m_GetData;
		}
		PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog ��װ�ؿ��Ź���ʱ��
		AT91F_DataFlashPageWrite (m_GetDataAddrss,Buffer_writer_I);
		m_GetDataAddrss += 512;
	}




	PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog ��װ�ؿ��Ź���ʱ��
	return PROCESS_CONTINUE;

}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_BC_Order(void)
** Descriptions:       ����ʹ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/

unsigned int __ESC_BC_Order(void)
{
	unsigned short i,k,j,com;
	unsigned int	m_Reg_R0;
	m_GetData = PrinterCore();//0x53
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BC m_Data=%X\r\n",m_GetData);
#endif	
	m_Reg_R0 = PrinterCore();//0xAA
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BC Reg_Data=%X\r\n",m_Reg_R0);
#endif		
	m_GetData = m_Reg_R0 - m_GetData;
	if(m_GetData == 0x57)
	{
		PRINTER_PDL.SYS._WDG_ReloadCounter();
		

		

		p_PrCon = &s_PrintrConfig.m_InterFace;
		for(i=0;i<CONFIG_PAR_LENGTH;i++)
		{
			j = 12;
			for(com=0;com<4;com++)
			{
				k = (*(p_PrCon + i)>>j ) & 0x0F;
				if(k < 0xA)
				{
					k += 0x30;
				}
				else
				{
					k += 0x37;
				}
				//receive_bufer[(*p_REAndSAcount)++] = k;
				(*p_REAndSAcount)++;//�������õ������ݸ���
				receive_bufer[(*p_SaveDrREcount)++] = k;
				(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;

				j -= 4;
			}
		}
		//receive_bufer[(*p_REAndSAcount)++] = 0x0D;
		//receive_bufer[(*p_REAndSAcount)++] = 0x0D;
		for(com=0;com<4;com++)
		{
			(*p_REAndSAcount)++;//�������õ������ݸ���
			receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
			(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
		}
		s_PrintParameters.m_HoriZoomOut = 2;//����Ŵ���Ϊ1
		s_PrintParameters.m_VertZoomOut = 2;//�����ӡ�Ŵ�Ϊ1
		s_PrintParameters.m_CharType = TYPE_LITTLECHAR;//Ĭ��Ϊ0��ʾ��ӡ���Ǻ���,С��80�ı�ʾ��ӡ�����ַ�
		s_PrintParameters.m_Charlist = 1;//Ĭ�ϴ�ӡ�ַ���1

	}
	return PROCESS_CONTINUE;

}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_BB_Order(void)
** Descriptions:       ����ʹ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __ESC_BB_Order(void)
{
	unsigned int	m_Reg_R0;
	m_GetData = PrinterCore();//0x53
	m_Reg_R0 = PrinterCore();//0xAA
	m_GetData = m_Reg_R0 - m_GetData;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BB m_GetData=%X\r\n",m_GetData);
#endif	
	if(m_GetData == 0x57)
	{
		PrinterConfigInt();
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE		//SavePrinterConfig() is commented out, as saving printer configuration to flash is not required and the paper feed issue is resolved. 
		//SavePrinterConfig();          //(Modify: Kajal 28 Mar 2026)
#endif		
	}
	return PROCESS_CONTINUE;

}

/*********************************************************************************************************
** Function name:       unsigned int __ESC_BD_Order(void)
** Descriptions:       ����ʹ��,����һ������������
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
1B BD A0 A1 A2 A3
*********************************************************************************************************/
unsigned int __ESC_BD_Order(void)
{
	unsigned short i,j;
	unsigned int	m_Reg_R0;
	Buffer_writer_I = &(s_ListParmeter_B.m_ListBuffer[700]);//����ָ��λ��

	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss = m_Reg_R0 ;
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += (m_Reg_R0 << 8);
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += (m_Reg_R0 << 16);
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += m_Reg_R0 << 24;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BD m_Reg_R0=%X\r\n",m_Reg_R0);
#endif
	for(j=0;j<8;j++)
	{
		AT91F_DataFlashADDRRead(m_GetDataAddrss+(256*j) ,256,Buffer_writer_I);//�õ�����
		for (i=0;i<256;i++)
		{

//			SendChar(Buffer_writer_I[i]>>8);
//			SendChar(Buffer_writer_I[i]);
		}

	}
	return PROCESS_CONTINUE;

}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_BE_Order(void)
** Descriptions:       ��������ʹ��,��ӡCRCֵ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
1B BD A0 A1 A2 A3
*********************************************************************************************************/
const char upgrade_list[]={"The upgrade is complete!\r\r\r"};
unsigned int __ESC_BE_Order(void)
{
	unsigned short k,j,com,i;
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BE\r\n");
#endif	
	j = 12;
	i = 0;
	CodeBarStr[i++] = 'C';
	CodeBarStr[i++] = 'R';
	CodeBarStr[i++] = 'C';
	CodeBarStr[i++] = '=';

	for(com=0;com<4;com++)
	{
		k = (g_CRCValue >>j ) & 0x0F;
		if(k < 0xA)
		{
			k += 0x30;
		}
		else
		{
			k += 0x37;
		}
		CodeBarStr[i++] = k;

		j -= 4;
	}
	CodeBarStr[i++] = 0x0D;
	j = 0;
	while(upgrade_list[j] != 0)
	{
		CodeBarStr[i] = upgrade_list[j];
		i++;
		j++;

	}
	s_PrintOrderstr.m_GetdataPos = i;
	s_PrintOrderstr.pSpecialposition = CodeBarStr;
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:       unsigned int __ESC_BF_Order(void)
** Descriptions:      ����falsh�ۼӺ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
1B BA 53 AA 35 55 A0 A1 A2 A3 ...... (4K����)
1B BA 53 AA 35 55 00 00 1C 00
*********************************************************************************************************/
unsigned int __ESC_BF_Order(void)
{
	unsigned int	m_Reg_R0;
	unsigned short i,j;
	unsigned int get_len;

	i = PrinterCore();//0x53
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BF Data=%X\r\n",i);
#endif	
	if(i != 0x53)
		return PROCESS_CONTINUE;
	j = PrinterCore();//0xAA
	if((j-i) != 0x57)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x35
	if(i != 0x35)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x55
	if(i != 0x55)
		return PROCESS_CONTINUE;

	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss = m_Reg_R0 ;
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += (m_Reg_R0 << 8);
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += (m_Reg_R0 << 16);
	m_Reg_R0 = PrinterCore() & 0xff;
	m_GetDataAddrss += m_Reg_R0 << 24;

	m_Reg_R0 = PrinterCore() & 0xff;
	get_len = m_Reg_R0 ;
	m_Reg_R0 = PrinterCore() & 0xff;
	get_len += (m_Reg_R0 << 8);
	m_Reg_R0 = PrinterCore() & 0xff;
	get_len += (m_Reg_R0 << 16);
	m_Reg_R0 = PrinterCore() & 0xff;
	get_len += m_Reg_R0 << 24;

	g_CRCValue = cal_crc(m_GetDataAddrss,get_len);
#ifdef DEBUG_CODE_L1
	 MyPrintf("**ESC_BF g_CRCValue=%X\r\n",g_CRCValue);
#endif
	PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog ��װ�ؿ��Ź���ʱ��
	return PROCESS_CONTINUE;

}

// *********************************************************************************************************
// *********************************************************************************************************
// *********************************************************************************************************
// ******************************����Ϊ1C�����������***************************************************************************
// *********************************************************************************************************
// *********************************************************************************************************
// *********************************************************************************************************


/* ********************************************************************************************************
** Function name:     unsigned int __FS_49_Order(void)
** Descriptions:       1C 49 n�ַ���ת
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
******************************************************************************************************** */
unsigned int __FS_49_Order(void)
{
	m_GetData = PrinterCore();
	s_PrintParameters.m_RotDegree = m_GetData & 0x3;
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned int __FS_72_Order(void)
** Descriptions:       1C 72  ѡ�����±�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_72_Order(void)
{
	m_GetData = PrinterCore();
	s_PrintParameters.m_AlignUPDown = 0;
	if (m_GetData != 0)
	{
		s_PrintParameters.m_AlignUPDown = 0x8000;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __FS_53_Order(void)
** Descriptions:       1C 53 n ����ʱ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_53_Order(void)
{
#ifdef TIME_PRINTER
	unsigned short i;
	for(i=0;i<7;i++)
	{
		CodeBarStr[i] =  PrinterCore();
	}

	Set_timer(CodeBarStr);
	CleanAlarm();
#endif
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __FS_54_Order(void)
** Descriptions:       1C 54 n ��ӡʱ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_54_Order(void)
{
#ifdef TIME_PRINTER
	unsigned char asc_dat_h,asc_dat_l;
	unsigned char   data=0;
	ReturnTime(CodeBarStr);
 	m_GetData =  PrinterCore();
	switch(m_GetData)
	{
		case 8:			//����
			data=CodeBarStr[6];
			break;
		case 7:			//����
			data=CodeBarStr[5];
			break;
		case 5:			//����
			data=CodeBarStr[4];
			break;
		case 4:			//��ʱ
			data=CodeBarStr[2];
			break;
		case 3:
			data=CodeBarStr[1];
			break;
		case 2:
			data=CodeBarStr[0];
			break;
		case 6 :
			data=CodeBarStr[3];
			break;
		default:
			data=0xff;
	}
	if(data != 0xff)
	{
		asc_dat_h=(data>>4)+0x30;

		asc_dat_l=(data&0x0f)+0x30;

	}
	CodeBarStr[0] = asc_dat_h;
	CodeBarStr[1] = asc_dat_l;
	s_PrintOrderstr.m_GetdataPos = 2;
	s_PrintOrderstr.pSpecialposition = CodeBarStr;
#endif
	return PROCESS_CONTINUE;

}

/*********************************************************************************************************
** Function name:     unsigned int __FS_55_Order(void)
** Descriptions:       1C 55 n ����ʱ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_55_Order(void)
{
//	unsigned char i;
#ifdef TIME_PRINTER
	ReturnTime(CodeBarStr);
	PRINTER_PDL.RS232._SendChar(CodeBarStr[6]);//��
	PRINTER_PDL.RS232._SendChar(CodeBarStr[5]);//��
	PRINTER_PDL.RS232._SendChar(CodeBarStr[4]);//��
	PRINTER_PDL.RS232._SendChar(CodeBarStr[2]);//ʱ
	PRINTER_PDL.RS232._SendChar(CodeBarStr[1]);//��
	PRINTER_PDL.RS232._SendChar(CodeBarStr[0]);//��
	PRINTER_PDL.RS232._SendChar(CodeBarStr[3]);//����
#endif
	return PROCESS_CONTINUE;
}



/*********************************************************************************************************
** Function name:     unsigned int __FS_57_Order(void)
** Descriptions:       1C 57 n ������Ŵ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_57_Order(void)
{
	m_GetData =  PrinterCore();
	if((m_GetData < 9) &&(m_GetData >0))
	{
		s_PrintParameters.m_VertZoomOut = m_GetData;
		s_PrintParameters.m_HoriZoomOut = m_GetData;
	}
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned int __FS_59_Order(void)
** Descriptions:       1C 59 nL nH���ô�ӡunicode����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_59_Order(void)
{
	g_unicodeType = PrinterCore();//�õ����ȵ�8λ	
	g_unicodeType |= (PrinterCore() << 8) & 0xff00;
	return PROCESS_CONTINUE;
}


void ProUnicodeChar(void)
{
	unsigned short m_CharCodeLow;
	unsigned int	m_Reg_R0;
	unsigned char prounBuffer[6];
#ifdef DEBUG_CHAR_PRINTING	
// MyPrintf("g_unicodeType=%X\t\t From ProUnicodeChar\r\n",g_unicodeType);
#endif	
	if(g_unicodeType > 0)
	{
		g_unicodeType--;
		m_GetData = PrinterCore();//�õ��ַ���8λ
#ifdef DEBUG_CHAR_PRINTING	
// MyPrintf("m_GetData=%X\t\t From ProUnicodeChar\r\n",m_GetData);
#endif		
		m_CharCodeLow = PrinterCore();//�õ����ֵ�8λ����

		if(m_GetData == 0)
		{
			//�õ�ascii���ַ
			m_CharCodeLow = m_CharCodeLow << 1;//�����ַ
			m_GetDataAddrss = 0x110000 + m_CharCodeLow;

			ReadNBytes(m_GetDataAddrss,prounBuffer,2);//����1���ֽ�
			m_UnicodeToGBK[0] = prounBuffer[1] & 0xff;
			s_PrintOrderstr.m_GetdataPos = 1;
			s_PrintOrderstr.pSpecialposition = m_UnicodeToGBK;
		}
		else
		{
			m_Reg_R0 = m_GetData  << 8;
			m_Reg_R0 += m_CharCodeLow;
			m_Reg_R0 = m_Reg_R0 << 1;
			m_GetDataAddrss = 0x110000 + m_Reg_R0;
			ReadNBytes(m_GetDataAddrss,prounBuffer,2);//����1���ֽ�

			m_UnicodeToGBK[0] = prounBuffer[0] & 0xff;
			m_UnicodeToGBK[1] = prounBuffer[1] & 0xff;
			s_PrintOrderstr.m_GetdataPos = 2;
			s_PrintOrderstr.pSpecialposition = m_UnicodeToGBK;
		}
	}

}

/*********************************************************************************************************
** Function name:     unsigned int __FS_56_Order(void)
** Descriptions:       1C 56 ��ֱ�Ʊ�����ӡ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
ASCII ��FS V
ʮ���� ��28 86 m LP1...LPm n IP1...IPn FT1 D11...D1k 0...FTn Dn1...Dnk 0
ʮ������ ��1C 56 m LP1...LPm n IP1...IPn FT1 D11...D1k 0...FTn Dn1...Dnk 0
m ������������0 �� m �� 17��
LP1...LPm �����������꣺0 �� LPm �� 48��
n ����������0 �� n �� 16��
IP1...IPn �������꣺0 �� IPn �� 45��
FT1 ��һ��������������ͣ�������ɶ�ѡ��
λ 		���� 		ֵ
				0		1
0 		�� �� 	ȡ�� 	�趨
1 		�� �� 	ȡ�� 	�趨
2 		�»���	ȡ�� 	�趨
3 		����	ȡ��	�趨
4-7 �� ��
ע�⣺�˴������岻��ESC !������ƣ�Ҳ����Ӱ��ESC !���
D11...D1k 0 ��һ���������ݣ�0x00Ϊ������־��0 �� k �� 20��
����
FTn ��n��������������ͣ�˵��ͬFT1��
Dn1...Dnk 0 ��n���������ݣ�0x00Ϊ������־��0 �� k �� 20��
ע��
*�����Դ�ӡֽ��ֽ�����ұ�Ϊ0�ο���
*�����ֽ�������Ҫ��ȣ���0x00�������ɣ�ÿ���������10�����֣�20���ַ������ɽ��ܶ��ƼӴ������ַ�������
*����Ҫ��ӡ����߿�ʱ��m = 0����LP1...LPm������Ҫ���
1C 56 00
05
00 03 06 09 0C
01 31 32 33 34 35 00
00 36 37 38 39 3A 00
00 40 41 42 43 44 00
00 45 46 47 48 49 00
00 4A 4B 4C 4D 4E 00
0D
*********************************************************************************************************/
#define LIST_DATA_LENGTH	30//����洢���ݵĳ���
#define LIST_DATA_STATUE	1//����洢����ǰ���ݸ�ʽ���ֽڸ���
#define LIST_TERM_COUNT		16//����ı��������Ŀ��
#define LIST_SACOUNT_MAX	8//��������ѭ�������
#define LIST_SAVE_LENGTH	((LIST_DATA_LENGTH + LIST_DATA_STATUE)*LIST_TERM_COUNT)//�������ݵ���󳤶�
unsigned short g_ListControlFor;//�ַ������ָ�ʽ
unsigned short g_ListPrintFinish;//�Ƿ��ӡ���

unsigned char g_ListSaveToFlashCount;//���ݴ洢��FLashλ��ƫ��������

unsigned char g_ListPrintSpace[20];//

unsigned short g_ListTable[BUFFER_SHORT_LENGTH];//

unsigned short g_Min,g_Max;
unsigned int __FS_56_Order(void)
{
	unsigned int m_ListSaveAddr;
	unsigned short i,temp1,temp2,temp3,j;
	//unsigned short * p_SetDatArry;
	unsigned char dat_temp[32];
	g_Min = 0xFF;
	g_Max = 0x00;
	Buffer_writer_I = &(p_ListPrease->m_ListBuffer[300]);

	m_GetData =  PrinterCore();
	if(m_GetData == 0)
	{
		g_Min = 0x00;
	}
	//----��ӡ���߸���
	for(i=0;i<BUFFER_SHORT_LENGTH;i++)
	{
		g_ListTable[i] = 0;
	}
	if((m_GetData>0)&&(m_GetData < 18))
	{
		//�õ���ӡ���ߵĸ���
		for(i=0;i<m_GetData;i++)
		{
			temp1 = PrinterCore() * 8;//�õ�λ�ñ�
			if(g_Min > temp1)
			{
				g_Min = temp1;
			}
			if(g_Max < temp1)
			{
				g_Max = temp1;
			}


			if(temp1 != 0)
			{
				temp1--;
			}
			temp1 = (PRINT_HEAD_LENGTH - 1 - temp1);
			temp2 = (temp1 / 16);
			temp3 = (temp1 % 16);
			g_ListTable[temp2] |= (1 << (15- temp3));
		}
	}
	temp2 =  PrinterCore();//�õ���ӡ��Ŀ��
	for(i = 0;i<20;i++)
	{
		g_ListPrintSpace[i] = 0xFF;//�õ�λ�ñ�
	}
	if((temp2>0)&&(temp2 < 17))
	{
		//��������
		for(i = 0;i<temp2;i++)
		{
			g_ListPrintSpace[i] = PrinterCore();//�õ�λ�ñ�
		}
	}
	for(i = 0;i < 256;i++)
	{
		Buffer_writer_I[i] = 0;
	}
	temp1 = 0;
	if((temp2>0)&&(temp2 < 17))
	{
		//�洢��������
		for(i = 0;i<temp2;i++)
		{
			temp1 = i * 16;

			for(temp3 = 0;temp3 < 32;temp3++)
			{
				dat_temp[temp3] = 0;
			}
			temp3 = 0;
			m_GetData = PrinterCore();//�õ���ӡ��Ŀ���� ��ʽ
			dat_temp[temp3++] = m_GetData;
			while(1)
			{
				m_GetData = PrinterCore();//�õ���ӡ��Ŀ����
				dat_temp[temp3++] = m_GetData;//�õ���ӡ��Ŀ����
				if(m_GetData ==0)
				{
					break;
				}
			}
			j = 0;
			for(temp3 = 0;temp3 < 16;temp3++)
			{

				Buffer_writer_I[temp1] = dat_temp[j++] << 8;
				Buffer_writer_I[temp1++] |= dat_temp[j++];
			}
		}
	}
	if(g_ListSaveToFlashCount == 0)
	{
		ERASE_4K(LIST_DATA_ADDR);//�����ַ�����Ż�����
	}



	m_ListSaveAddr = LIST_DATA_ADDR + g_ListSaveToFlashCount * 512;//�õ�������ݵ�ַ
	AT91F_DataFlashPageWrite(m_ListSaveAddr,Buffer_writer_I);


	CodeBarStr[0] = 0x12;
	CodeBarStr[1] = 0xAC;
	CodeBarStr[2] = 0x12;
	CodeBarStr[3] = 0xAA;
	CodeBarStr[4] = g_ListSaveToFlashCount;//�洢����
	CodeBarStr[5] = temp2;//��ӡ����
	CodeBarStr[6] = 0;//��ӡ���ڼ���
	CodeBarStr[7] = 0;

	for(i=8;i<40;i++)
	{
		CodeBarStr[i] = 0;
	}
	g_ListPrintFinish = 0;//�ܹ���ӡ����
	for(i=0;i<temp2;i++)
	{
		g_ListPrintFinish |= (1 << i);
	}
	for(i=0;i<BUFFER_SHORT_LENGTH;i++)
	{
		p_ListPrease->m_LineProArry[i] = g_ListTable[i];
	}



	s_PrintOrderstr.m_GetdataPos = 8;
	s_PrintOrderstr.pSpecialposition = CodeBarStr;

	g_ListSaveToFlashCount++;
	g_ListSaveToFlashCount &= 7;


	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __DC2_AA_Order(void)
** Descriptions:       �����λ�ô�ӡ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/

unsigned int __DC2_AA_Order(void)
{
	unsigned short reg0,reg1,reg3,temp_L,temp_H,m_temp_H,m_temp_M,m_temp_L;
	unsigned short j,k;
	unsigned char * p_ParGet;
	unsigned int  m_ListGetAddr;
	unsigned char ChaChiBuffer[32];
	p_ParGet = &CodeBarStr[8];//�õ�����ָ��

	if(s_PrintrConfig.m_ChineseLib == TYPE_GB2312)//�ж�ϵͳ�ֿ�
	{
		m_temp_H = 0xA1;
		m_temp_M = 0;
		m_temp_L = 0xA1;
	}
	else
	{
		m_temp_H = 0x81;
		m_temp_M = 0x7F;
		m_temp_L = 0x40;

	}

	reg3 = PrinterCore();//�õ���ӡ���ݴ洢������
	reg0 = PrinterCore();//�õ���ӡ��������
	reg1 = PrinterCore();//�õ���ӡ�ĵ�ǰ����

	g_PrintListOrNorm = 0xAA55;

	m_GetData = g_ListPrintSpace[reg1];
	if(m_GetData != 255)
	{
		m_GetData = m_GetData * 8;
		if (m_GetData > g_CalcPrintPos)
		{
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
			*p_ListDataDot++ = m_GetData - g_CalcPrintPos;
			g_CalcPrintPos = m_GetData;
		}
	}


	m_ListGetAddr = LIST_DATA_ADDR + reg3 * 512;//�����ַ���ŵ�����

	m_ListGetAddr += (reg1 * 32);//�����������ڵ�λ��


	ReadNBytes(m_ListGetAddr,ChaChiBuffer,32);//����32���ֽ�
/*
	for(j=0;j<32;j++)
	{
		SendChar(ChaChiBuffer[j]);
	}*/


	p_ParGet += (reg1 * 2);//�ñ������ݴ�����ʽ

	j = *p_ParGet;//�õ����ݴ�ŵ�ƫ����
	j++;//�õ�ʵ�����ݴ�ŵ�ƫ���� ��Ϊ��һ���ֽڴ�ŵ����������������

	temp_H = ChaChiBuffer[j];//�õ�����,�п�����һ��С��0x80���ַ�,Ҳ�п�����һ������

	g_ListControlFor = (ChaChiBuffer[0] & 0x00FF);//�õ������ַ���ӡ�ĸ�ʽ
	k = 0;
	if(temp_H == 0)
	{


		g_ListPrintFinish &= ~(1 << reg1);


		if(g_ListPrintFinish == 0x00)
		{
			//��ʾ��ӡ���
			CodeBarStr[0] = 0x12;
			CodeBarStr[1] = 0xAC;
			CodeBarStr[2] = 0x12;
			CodeBarStr[3] = 0xAB;
			CodeBarStr[4] = 0x00;
			s_PrintOrderstr.m_GetdataPos = 5;
			s_PrintOrderstr.pSpecialposition = CodeBarStr;
			return PROCESS_CONTINUE;
		}
	}
	else
	{
		if(s_PrintParameters.m_CharType == TYPE_ENGLISH)
		{
			CodeBarStr[k++] = temp_H;
			*p_ParGet += 1;//�ַ�λ��+1
			*(p_ParGet + 1) = 0;//�ַ�Ĭ��Ϊ0			
		}
		else
		{
			if(temp_H < m_temp_H)//�ж��Ƿ����ַ�
			{
				//��ʾ���ַ�
				CodeBarStr[k++] = temp_H;
				*p_ParGet += 1;//�ַ�λ��+1
				*(p_ParGet + 1) = 0;//�ַ�Ĭ��Ϊ0
			}
			else
			{
				CodeBarStr[k++] = temp_H;
				//��ʾ�����Ǻ���,��Ҫ�鿴����һ���ֽ��Ƿ����Ҫ��
				temp_L = ChaChiBuffer[j+1]	  ;
				if ((temp_L < m_temp_L)||(temp_L == m_temp_M))
				{
					//��ʾ���Ǻ���
					CodeBarStr[k++] = 0x00;//��0��ʾ���Ǻ���
					*p_ParGet += 1;//�ַ�λ��+1
					*(p_ParGet + 1) = 0;//�ַ�Ĭ��Ϊ0
				}
				else
				{
					CodeBarStr[k++] = temp_L;//�õ����ֵĺ�һ���ַ�
					//��Ҫ�ж��Ǵ�ӡĳһ������
					j = *(p_ParGet + 1);//�õ����ִ�ӡ���°�����־
					if(j == 0)
					{
						//��ʾ��ӡ��ǰ���ֵ��ϰ���

						//��ӡ���ݵ�λ�ò���
						*(p_ParGet + 1) = 1;//�´�ѭ����ӡ�°���

					}
					else
					{
						g_ListControlFor |= 0x0100;//��ʾ��ӡ���ֵ��°���
						//��ӡ��ǰ���ֵ��°�������ƫ����Ҫ����2
						*p_ParGet += 2;//����λ�ü�2
						*(p_ParGet + 1) = 0;//��ӡ�ϰ���
					}
				}

			}
		}
	}

	reg1++;
	if(reg1 > (reg0 -1 ))
	{
		reg1 = 0;
		CodeBarStr[k++] = 0x0D;
	}
	CodeBarStr[k++] = 0x12;
	CodeBarStr[k++] = 0xAA;
	CodeBarStr[k++] = reg3;//�洢����
	CodeBarStr[k++] = reg0;//��ӡ����
	CodeBarStr[k++] = reg1;//��ӡ���ڼ���

	s_PrintOrderstr.m_GetdataPos = k;
	s_PrintOrderstr.pSpecialposition = CodeBarStr;

	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __DC2_AD_Order(void)
** Descriptions:       ����DUMPģʽ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __DC2_AD_Order(void)
{

	while(s_PrinterMOTOPar.m_StopPrint == DISABLE_VAR	)
	{

	};
	g_DetPaperNoprint = 0;//��ͣ����־
	g_DetPaperGapSpace = 0;//��ֽ��λ�ü���־
	return PROCESS_CONTINUE;
}
unsigned int __DC2_13_Order(void)
{
	//12 13 53 AA
	#ifdef PRINTER_LABEL
	unsigned int	m_Reg_R0;
	m_GetData = PrinterCore();//0x53
	m_Reg_R0 = PrinterCore();//0xAA
	m_GetData = m_Reg_R0 - m_GetData;
	if(m_GetData == 0x57)
	{
		//RunFeedLabPaper_order();
	}
	#endif

	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __DC2_AD_Order(void)
** Descriptions:       ����DUMPģʽ
** input parameters:    ��
** output parameters:   ��
** Returned value:      �� 12 AE 53 AA 35 55
*********************************************************************************************************/
unsigned int __DC2_AE_Order(void)
{
	unsigned short i,j;
	i = PrinterCore();//0x53
	if(i != 0x53)
		return PROCESS_CONTINUE;
	j = PrinterCore();//0xAA
	if((j-i) != 0x57)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x35
	if(i != 0x35)
		return PROCESS_CONTINUE;
	i = PrinterCore();//0x55
	if(i != 0x55)
		return PROCESS_CONTINUE;

//	SendChar('O');
//	SendChar('K');
	for(i=0;i<0x1000;i++);

//	#ifdef RD_USART1_EN
//		USART1_InitConfig(0xAAAA);
//	#endif
//	#ifdef RD_USART2_EN
//		USART2_InitConfig(0xAAAA);
//	#endif
//	#ifdef RD_USART3_EN
//		USART3_InitConfig(0xAAAA);
//	#endif

	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __FS_38_Order(void)
** Descriptions:       ���ô�ӡӢ���ַ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __DC2_AB_Order(void)
{
	unsigned char i;
	for(i=0;i<BUFFER_SHORT_LENGTH;i++)
	{
		g_ListTable[i] = 0;
	}
	if(g_SavePrintPos == g_CalcPrintPos)
	{
		for(i=0;i<BUFFER_SHORT_LENGTH;i++)
		{
			p_ListPrease->m_LineProArry[i] = 0;
		}
	}
	g_PrintListOrNorm = 0;
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __FS_38_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __DC2_AC_Order(void)
{
	unsigned short Crev1_min,Crev2_max,i,j;
	if((g_Max|g_Min) == 0)
	{
		return PROCESS_CONTINUE;
	}
	*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
	*p_ListDataDot++ = PRINT_CURVE;//��ӡ����ͷ
	//-------------ͼ�εĿ������п��ܳ���255��
	*p_ListDataDot++ = p_ListPrease->m_PrintDir;//��ӡ����
	p_ListSave = p_ListDataDot;
	p_ListPrease->m_PrintLineHigh = 1;//����Ŵ���

	for (m_Wide=BUFFER_SHORT_LENGTH;m_Wide>0;m_Wide--)
	{
		*p_ListSave++ = 0;
	}
	//	SendChar(g_Max);
	//	SendChar(g_Min);

	Crev1_min = g_Max;
	Crev2_max = g_Min;
	if(Crev1_min != 0)
	{
		Crev1_min--;
	}

	Crev1_min = (PRINT_HEAD_LENGTH - 1 - Crev1_min);

	if(Crev2_max != 0)
	{
		Crev2_max--;
	}

	Crev2_max = (PRINT_HEAD_LENGTH - 1 - Crev2_max) + 1;
	PRINTER_PDL.SYS._WDG_ReloadCounter();
	while(Crev1_min < Crev2_max)
	{

		i = (Crev1_min >> 4);
		j = (Crev1_min & 0xF);
		*(p_ListDataDot + i) |= (1 << (15- j));
		Crev1_min++;

	}
	g_CalcPrintPos = s_PrintParameters.m_positions;//������
	p_ListDataDot += BUFFER_SHORT_LENGTH;
	return PROCESS_FINISH;
}

/*********************************************************************************************************
** Function name:     unsigned int __FS_38_Order(void)
** Descriptions:       ���ô�ӡӢ���ַ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_38_Order(void)
{
	s_PrintParameters.m_CharType = TYPE_ENGLISH;
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __FS_21_Order(void)
** Descriptions:       
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��

λ 	1/0 	ʮ�������� 	ʮ������ 	���� 
0,1 	? 	-- 	-- 	δ���� 
2 	0 	00 	0 	ȡ������ 
	1 	04 	4 	ѡ�񱶿� 
3 	0 	00 	0 	ȡ������ 
	1 	08 	8 	ѡ�񱶸� 
4-6 	? 	--- 	--- 	δ���� 
7 	0 	00 	0 	ȡ���»��� 
	1 	80 	128 	ѡ���»��� 

*********************************************************************************************************/

unsigned int __FS_21_Order(void)
{
	m_GetData =  PrinterCore();
	//ѡ������

	//ѡ�񱶸�ģʽ
	if((m_GetData & 0x8) == 0)
	{
		s_PrintParameters.m_VertZoomOut = 1;//ȡ������
	}
	else
	{
		s_PrintParameters.m_VertZoomOut = 2;//�豸����
	}
	//ѡ�񱶿�ģʽ
	if((m_GetData & 0x4) == 0)
	{
		s_PrintParameters.m_HoriZoomOut = 1;//ȡ������
	}
	else
	{
		s_PrintParameters.m_HoriZoomOut = 2;//���ñ���
	}
	//ѡ���»���
	if((m_GetData & 0x80) == 0)
	{
		s_PrintParameters.m_Score_NOR &= 0x1;//ȡ���»���
	}
	else
	{
		s_PrintParameters.m_Score_NOR &= 0x1;
		s_PrintParameters.m_Score_NOR |= 2;//ѡ���»���
	}
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned int __FS_26_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_26_Order(void)
{
	s_PrintParameters.m_CharType = TYPE_CHINESE;
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __FS_2E_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_2E_Order(void)
{
	s_PrintParameters.m_CharType = TYPE_ENGLISH;
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __FS_04_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
//��Ȩ���У������ٴﴴ�¿Ƽ����޹�˾
//1C 04 AA 55 A5 5A 11 77 77 77 2E 72 64 2D 63 6E 2E 63 6F 6D 00
*********************************************************************************************************/
unsigned int __FS_04_Order(void)
{
//��ӡ��˾��Ϣ
unsigned int	m_Reg_R0;
unsigned short com,i;
	com = 0;
	mapHigh = m_GetData * 8;
	while(1)
	{
		m_GetData =  PrinterCore();
		if(m_GetData != 0xAA)
			break;
		m_GetData =  PrinterCore();
		if(m_GetData != 0x55)
			break;
		m_GetData =  PrinterCore();
		if(m_GetData != 0xA5)
			break;
		m_GetData =  PrinterCore();
		if(m_GetData != 0x5A)
			break;
		m_GetData =  PrinterCore();
		if(m_GetData != 0x11)
			break;
		com = 0x55;
		break;
	}
	i =0;
	while(com != 0)
	{
		m_GetData =  PrinterCore();
		m_Reg_R0 = COM_P[i++];
		if(m_Reg_R0 == 0x00)
		{
			Receive_count = 0;
			g_Order_count = 0;
			g_Receive_count = 0;
			i=0;
			while(COM_P1[i])
			{
				receive_bufer[Receive_count++] = COM_P1[i++]+mapHigh;
			}
			receive_bufer[Receive_count++] = 0x0D;
			i=0;
			while(COM_P[i])
			{
				receive_bufer[Receive_count++] = COM_P[i++]+0x10;
			}
			receive_bufer[Receive_count++] = 0x0D;
			receive_bufer[Receive_count++] = 0x0D;
			receive_bufer[Receive_count++] = 0x0D;
			receive_bufer[Receive_count++] = 0x0D;
			g_Receive_count = Receive_count;
			break;
		}
		if((m_Reg_R0+0x10) != m_GetData)
		{
			break;
		}
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __FS_70_Order(void)
** Descriptions:       1C 70 ��ӡNVλͼ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_70_Order(void)
{
	if (g_CalcPrintPos > g_SavePrintPos)////�ж��Ƿ������ʼλ��
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
		//m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
		return PROCESS_FINISH;
	}
	//��ʽ����ͼ��
	m_GetData = PrinterCore();//�õ�ͼ�α��
	Buffer_writer_I = &(p_ListPrease->m_ListBuffer[700]);
	if(m_GetData == 0)
	{
		PrinterCore();//
		return PROCESS_IN_LOOP;
	}
	m_GetData -= 1;
	m_GetData = m_GetData * 4;//�õ���ַƫ����

//	Getdata_ok = 0;
	AT91F_DataFlashADDRRead(NV_MAP_LIST_ADDR + m_GetData,2,Buffer_writer_I);
//	while(Getdata_ok == 0);
	g_NVMapPrintAddr = Buffer_writer_I[0] << 16;
	g_NVMapPrintAddr += Buffer_writer_I[1];
	if(g_NVMapPrintAddr == 0xFFFFFFFF)
	{
		return PROCESS_IN_LOOP;
	}
	m_GetData = PrinterCore();//�õ�ͼ�θ�ʽ������

	if((m_GetData == 0) || (m_GetData == 48))
	{
		m_charType = 0x11;//��4λΪ�� �� 4λΪ��
	}
	else if((m_GetData == 1) || (m_GetData == 49))
	{
		m_charType = 0x21;//��4λΪ�� �� 4λΪ��
	}
	else if((m_GetData == 2) || (m_GetData == 50))
	{
		m_charType = 0x12;//��4λΪ�� �� 4λΪ��
	}
	else
	{
		m_charType = 0x22;//��4λΪ�� �� 4λΪ��
	}

	AT91F_DataFlashADDRRead(g_NVMapPrintAddr,2,Buffer_writer_I);


	m_len = Buffer_writer_I[0];//�õ��ܿ���
	m_high = Buffer_writer_I[1] * 8;
	

	

	if((m_len == 0) ||(m_high == 0))
	{
		return PROCESS_IN_LOOP;
	}
	if(m_len == 0xFFFF)
	{
		return PROCESS_IN_LOOP;
	}
	if(m_high == 0xFFFF)
	{
		return PROCESS_IN_LOOP;
	}

	m_CharWide = BUFFER_SHORT_LENGTH * 2;
	if((m_charType & 0xf0) == 0x20)
	{
		m_CharWide = BUFFER_SHORT_LENGTH;
	}
	if (m_len > m_CharWide)
	{
		m_Wide = m_CharWide;
	}
	else
	{
		m_Wide = m_len;
	}

	g_NVMapPrintAddr += 4;//�վݴ�ŵ�ַ

	CodeBarStr[0] = 0x1D;
	CodeBarStr[1] = 0xFA;
	CodeBarStr[2] = m_charType;
	CodeBarStr[3] = m_len;//ʵ�����ݴ�ſ����ֽ���
	CodeBarStr[4] = m_Wide;//��ӡ�����ֽ���
	CodeBarStr[5] = (m_high >> 8) & 0xff;//��ӡ�߶�
	CodeBarStr[6] = m_high & 0xff;//��ӡ�߶�
	m_GetData = 0;
	s_PrintOrderstr.m_GetdataPos = 7;
	s_PrintOrderstr.pSpecialposition = CodeBarStr;
	s_PrintParameters.m_CharType = TYPE_ENGLISH;
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:    unsigned int __FS_71_Order(void)
** Descriptions:       1C 71���ض��NVλͼ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __FS_71_Order(void)
{
	/*
	Define NV bit image
	FS q n [xL xH yL yH d1...dk]1...[ xL xH yL yH d1...dk]n
	1C 71 n [xL xH yL yH d1...dk]1...[ xL xH yL yH d1...dk]n
	Total defined data area = 150K bytes
	n ����ͼ���ܸ���
	xL xH ������� �ֽ�  ���ȵ��� (xH*256 + xL)*8;
	 yL yH ����߶� �ֽ� �߶ȵ��� (yH*256 + yL)*8;

	*/
	unsigned int	m_Reg_R0;
	unsigned short k,i,com;
	Buffer_writer_I = &(p_ListPrease->m_ListBuffer[700]);
	Erase_Sector = 0;
	k = PrinterCore();//ͼ�θ���
	for (i=0;i<256;i++)
	{
		Buffer_writer_I[i]= 0;
	}
	if(k == 0)
	{

		AT91F_DataFlashPageWrite (NV_MAP_LIST_ADDR,Buffer_writer_I);//����NVMAP��ַ��Ϣ
		return PROCESS_IN_LOOP;
	}
	m_GetDataAddrss = (U32)NV_MAP_TEMP_BUFF;

	for(mapHigh=0;mapHigh < k;mapHigh++ )
	{
		//NVMAP_TEMP_Addr NVMAP_SAVE_Addr

		NVMAP_TEMP_Addr[mapHigh] = m_GetDataAddrss;//���ݱ�����ʱ��ַ

		m_Wide = PrinterCore();//�õ�ͼ�εĿ��� ���� �� m_Wide �� 8;
		m_Wide += PrinterCore() << 8;

		m_high = PrinterCore();//�õ��߶��ֽ����߶ȵĵ���Ϊ m_high �� 8
		m_high += PrinterCore() << 8;

		NVMAP_WL_List[mapHigh*2] = m_Wide;//����
		NVMAP_WL_List[mapHigh*2+1] = m_high;//�߶�


		m_len = m_Wide * m_high * 8;//�õ��ֽ��ܳ���
		m_CharWide = m_Wide * 8;//�õ�ͼ�ο���


		m_Reg_R0 = 0;

		m_Charhigh = m_high >> 1;
		if((m_high & 1)== 1)
		{
			m_Charhigh++;
		}
		for (com=0;com<m_CharWide;com++)
		{
			m_len = 0;
			for(m_CharDegree=0;m_CharDegree<m_Charhigh;m_CharDegree++)
			{
				m_GetData = (PrinterCore() << 8) & 0xff00;
				m_len++;
				if(m_len < m_high)
				{
					m_GetData |= PrinterCore() & 0x00ff;
				}
				m_len++;
				Buffer_writer_I[m_Reg_R0++] = m_GetData;
				if(m_Reg_R0 > 255)
				{
					PRINTER_PDL.SYS._LED_Stauts_Trig();
					
					m_Reg_R0 = 0;
					AT91F_DataFlashPageWrite (m_GetDataAddrss,Buffer_writer_I);
					//for(i=0;i<0x13BFF;i++);//�ڵ���0x13BFF��ʱԼ����50ms
					m_GetDataAddrss += 0x200;
				}
			}
		}
		if (m_Reg_R0>0)
		{

			PRINTER_PDL.SYS._LED_Stauts_Trig();
			AT91F_DataFlashPageWrite (m_GetDataAddrss,Buffer_writer_I);
			//for(i=0;i<0x13BFF;i++);//�ڵ���0x13BFF��ʱԼ����50ms
			m_GetDataAddrss += 0x200;
		}
	}

	g_MAP_ADDR_G = NV_MAP_BUFF_ADDR;

	for(mapHigh=0;mapHigh < k;mapHigh++ )
	{

		m_Wide = NVMAP_WL_List[mapHigh*2];//����
		m_high = NVMAP_WL_List[mapHigh*2+1];//�߶�

		if((m_Wide * 8)  > PRINT_HEAD_LENGTH)
		{
			m_Wide = 48;
		}
		//================��������======================================
		NVMAP_SAVE_Addr[mapHigh] = g_MAP_ADDR_G;

		m_GetDataAddrss = NVMAP_TEMP_Addr[mapHigh];

		PRINTER_PDL.SYS._LED_Stauts_Trig();
		ProcessNVBitMap(m_GetDataAddrss,g_MAP_ADDR_G,m_Wide,m_high,&(p_ListPrease->m_ListBuffer[0]));
	}
	//����ͼ��������ʼ��ַ
	for (i=0;i<256;i++)
	{
		Buffer_writer_I[i]= 0;
	}
	i=0;
	for(mapHigh=0;mapHigh < k;mapHigh++ )
	{
		Buffer_writer_I[i++] = (NVMAP_SAVE_Addr[mapHigh] >> 16) & 0xffff;
		Buffer_writer_I[i++] = NVMAP_SAVE_Addr[mapHigh] & 0xffff;
	}
	PRINTER_PDL.SYS._LED_Stauts_Trig();
	AT91F_DataFlashPageWrite (NV_MAP_LIST_ADDR,Buffer_writer_I);//����NVMAP��ַ��Ϣ
//	AT91F_WDTRestart(pWDTC) ;
	//for(i=0;i<0x13BFF;i++);//�ڵ���0x13BFF��ʱԼ����50ms
//	AT91F_WDTRestart(pWDTC) ;
	//SET_H_LED;						// turn LED1 (DS1) on

	PRINTER_PDL.SYS._LED_Stauts_OFF();


	return PROCESS_CONTINUE;
}

// *********************************************************************************************************
// *********************************************************************************************************
// *********************************************************************************************************
// ******************************����Ϊ1D�����������***************************************************************************
// *********************************************************************************************************
// *********************************************************************************************************
// *********************************************************************************************************
/*
*******************************************************************************************************************
[��ʽ]	ASCII��		GS ! n
		ʮ��������	1D 21 n
		ʮ������		29 33 n
[��Χ] 0 �� n �� 255 ��1 �� ����Ŵ��� �� 8��1 �� ����Ŵ��� �� 8�� 
[����] һ�� byte �� 8 λ���� 0 �� 2 λѡ���ַ��߶ȣ�4 �� 6 λѡ���ַ�����



*******************************************************************************************************************
**/
//1B 21 n ѡ���ӡģʽ

unsigned int __GS_21_Order(void)
{
	m_GetData =  PrinterCore();

	//ѡ���

	s_PrintParameters.m_VertZoomOut = (m_GetData&0x7) + 1;//�豸����

	//ѡ���

	s_PrintParameters.m_HoriZoomOut = ((m_GetData >> 4)&0x7) + 1;//ȡ������


	return PROCESS_CONTINUE;
}


/* ********************************************************************************************************
** Function name:     unsigned int __GS_76_Order(void)
** Descriptions:       ��ӡ��դͼ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
******************************************************************************************************** */
unsigned int __GS_76_Order(void)
{
	if (g_CalcPrintPos > g_SavePrintPos)
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
	//	m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
		return PROCESS_FINISH;
		//goto ProcessEnd;
	}
	m_GetData = PrinterCore();

	if(m_GetData == 0x30)
	{
		//��ʽ����ͼ��

		m_GetData = PrinterCore();//�õ�ͼ�θ�ʽ������
		if((m_GetData == 0) || (m_GetData == 48))
		{
			m_charType = 0x11;//��4λΪ�� �� 4λΪ��
		}
		else if((m_GetData == 1) || (m_GetData == 49))
		{
			m_charType = 0x21;//��4λΪ�� �� 4λΪ��
		}
		else if((m_GetData == 2) || (m_GetData == 50))
		{
			m_charType = 0x12;//��4λΪ�� �� 4λΪ��
		}
		else
		{
			m_charType = 0x22;//��4λΪ�� �� 4λΪ��
		}

		m_len = PrinterCore();//���ȵ�8λ
		m_Wide = PrinterCore() ;//���ȸ�8λ
		m_len += m_Wide << 8;//�õ��ܿ���
		m_Wide = BUFFER_SHORT_LENGTH * 2 ;
		if((m_charType & 0xf0) == 0x20)
		{
			m_Wide = BUFFER_SHORT_LENGTH;
		}
		if (m_len > m_Wide)
		{
			m_Wide = m_len - m_Wide;
			m_len = m_len - m_Wide;
		}
		else
		{
			m_Wide = 0;
		}


		CodeBarStr[0] = 0x1D;
		CodeBarStr[1] = 0xAA;
		CodeBarStr[2] = m_charType;
		CodeBarStr[3] = m_len;//��ӡ����
		CodeBarStr[4] = m_Wide;//�����ֽ�
		CodeBarStr[5] = PrinterCore();//��ӡ�߶�
		CodeBarStr[6] = PrinterCore();//��ӡ�߶�
		m_GetData = 0;
		s_PrintOrderstr.m_GetdataPos = 7;
		s_PrintOrderstr.pSpecialposition = CodeBarStr;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __GS_AA_Order(void)
** Descriptions:       ��ӡλͼ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_AA_Order(void)
{
	unsigned short i,com,k;
	unsigned int	m_Reg_R0;
	unsigned char m_Bydat;
	//**************************************************************************
	*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
	*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
	//-------------ͼ�εĿ������п��ܳ���255��
	m_charType = PrinterCore();//�õ��Ŵ�ϵ��
	m_len =  PrinterCore();//�õ���ӡ����ϵ��
	m_Reg_R0 = m_len * 8;
	p_ListPrease->m_MapFlag = 0xAA;
	m_Wide = (m_charType >> 4) & 0xf;
	k = m_Wide;
	*p_ListDataDot++ = (m_Reg_R0 << 4) | m_Wide;//�ַ����ȷŴ�
	m_Wide = PrinterCore();//�õ������ֽ�

	mapHigh = PrinterCore();//�߶ȵ�8λ
	mapHigh += (PrinterCore() << 8);//�߶ȸ�8λ

	if (mapHigh > 24)
	{
		if ((mapHigh - 24) < 24)
		{
			g_mapCount = mapHigh >> 1;
		}
		else
		{
			g_mapCount = 24;
		}
	}
	else
	{

		g_mapCount = mapHigh;
	}
	m_high = mapHigh - g_mapCount;

	m_charType = m_charType & 0xf;//�߶ȷŴ���

	*p_ListDataDot++ = ((g_mapCount) << 4) | m_charType;//ͼ�εĸ߶Ȳ������仯
	*p_ListDataDot++ = 0;
	//-------------

	g_CalcPrintPos += m_Reg_R0 * k;

	p_ListPrease->m_PrintLineHigh = g_mapCount * m_charType;

	for (i=0;i<g_mapCount;i++)
	{
		for (com=0;com < m_len;com++)
		{
//			if((PRINTER_PDL.BT._GetConnect() == 0xA1) || (Receive_count != 0) )
//			{
				
				m_Bydat = PrinterCore();
//			}
//			else
//			{
//				m_Bydat = 0;
//			}
				
				
			
			if ((com &1) == 0)
			{
				m_GetData = m_Bydat;
			}

			if ((com &1) == 1)
			{
				*p_ListDataDot++ = (m_GetData << 8) | m_Bydat;
			}

		}
		if ((m_len &1) == 1)
		{
			*p_ListDataDot++ = m_GetData;
		}
		for (com=0;com<m_Wide;com++)
		{
			PrinterCore();
		}
	}
	if (m_high != 0)
	{
		CodeBarStr[5] = m_high & 0xff;//��ӡ�߶�
		CodeBarStr[6] = (m_high>>8) & 0xff;//��ӡ�߶�
		m_GetData = 0;
		s_PrintOrderstr.m_GetdataPos = 7;
		s_PrintOrderstr.pSpecialposition = CodeBarStr;
	}
	p_ListPrease->m_PrintLineSpace = 0;
	
//	if((PRINTER_PDL.BT._GetConnect() != 0xA1) && (Receive_count == 0) )
//	{
//		s_PrintOrderstr.m_GetdataPos = 0;
//	}
	
	
	return PROCESS_FINISH;
}



/*********************************************************************************************************
** Function name:     unsigned int __GS_28_Order(void)
** Descriptions:       ��ӡQR����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
 ASCII�� GS ( 1 ml mh v e [d] 
ʮ���ƣ� 29 40 49 ml mh v e [d] 
ʮ�����ƣ� 1D 28 31 ml mh v e [d] 
˵����1��mh��256+ml �����ֽ������� v,e�� 2��v=1��9��QR ��汾�ţ�0 ��ʾ�Զ�ѡ��汾��
3��e=0��3��ECC ��������(���ζ�Ӧ L:7%, M:15%,Q:25%,H:30%) 
4��[d] ����(��������)�� 5��QR �����ģ��Ĵ�СΪһά����խ���ߴ�� 3 ����
*********************************************************************************************************/
char	QRStrBuffer[1024];//���뻺����
unsigned char g_QRLevel,g_Version;
unsigned short g_QRLen;
QRcode *qrcode=NULL;
unsigned int __GS_28_Order(void)
{

	int i,k;

	unsigned int	m_Reg_R0;

	unsigned char m_pL,m_pH,m_cn,m_fn;
	
	
	if (g_CalcPrintPos > g_SavePrintPos)////�ж��Ƿ������ʼλ��
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
	//	m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
		return  PROCESS_FINISH;
	}
	m_charType = PrinterCore();
	#ifdef QR_ENCODE_ENABLE	
//	s_CodeBarCon.m_CharSpace;
	if(m_charType == 49)
	{
		m_Wide = PrinterCore();
		m_Wide += (PrinterCore() << 8)&0xff00;	
	
		s_PrintParameters.m_QRZoom = 4;		
//		while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR)
//		{
//		}
		//for(i=0;i<1024;i++)
		//{
		//	QRStrBuffer[i] = 0;
		//}
		m_Reg_R0 = PrinterCore();//�õ��汾��
		mapHigh  = PrinterCore();//�õ������ȼ�


		//m_Wide -= 2;
		for(i=0;i<m_Wide;i++)
		{
			QRStrBuffer[i] = PrinterCore();
		}

		QRStrBuffer[i] = 0;
		
		QRcode_free(qrcode);
		qrcode = QRcode_encodeString(QRStrBuffer, m_Reg_R0,(QRecLevel)mapHigh, QR_MODE_8, 1);
		if(qrcode != NULL)
		{
			//***************************************************
			if(s_CodeBarCon.m_BarSpace > g_CalcPrintPos)
			{
				*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
				*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
				*p_ListDataDot++ = s_CodeBarCon.m_BarSpace - g_CalcPrintPos;
				g_CalcPrintPos = s_CodeBarCon.m_BarSpace;
			}
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
			//-------------ͼ�εĿ������п��ܳ���255��
			*p_ListDataDot++ = (qrcode->width << 4) | s_PrintParameters.m_QRZoom;//�ַ����ȷŴ�
			*p_ListDataDot++ = ((qrcode->width+4) << 4) | s_PrintParameters.m_QRZoom;//�߶ȸ���Ŵ����仯
			//-------------
			*p_ListDataDot++ = 0;
			if (p_ListPrease->m_PrintLineHigh < ((qrcode->width+4)  * s_PrintParameters.m_QRZoom) )
			{
				p_ListPrease->m_PrintLineHigh = ((qrcode->width+4)  * s_PrintParameters.m_QRZoom);
			}
			//**************************************************************************

			m_Reg_R0 = ((qrcode->width)>> 4);
			if((qrcode->width) & 0xf)
			{
				m_Reg_R0++;
			}
			p_QRListDataDot = p_ListDataDot;
			for(i=0;i<2000;i++)
			{
				*p_QRListDataDot++ = 0;
			}

			g_CalcPrintPos += qrcode->width *  s_PrintParameters.m_QRZoom;

			if (p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
			{//̨��
				for (i = 0; i < qrcode->width; ++i)
				{
					for (k = 0; k < qrcode->width; ++k)
					{
						if(qrcode->data[i*qrcode->width+k]&0x01)
						{
							p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
							m_Wide = k >> 4;
							p_QRListDataDot += m_Wide;
							m_Wide = k & 0xf;
							m_GetData = *p_QRListDataDot;
							m_GetData |= 1 <<  (15-m_Wide);
							*p_QRListDataDot = m_GetData;
						}
					}
					if(qrcode->width & 0xf)
					{
						p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
						k = qrcode->width >> 4;
						p_QRListDataDot += k;
						m_GetData = *p_QRListDataDot ;
						k = 16 - (qrcode->width & 0xf);
						*p_QRListDataDot = m_GetData >> k;
					}
				}
			}
			else
			{//�����
				for (i = 0; i < qrcode->width; ++i)
				{
					for (k = 0; k < qrcode->width; ++k)
					{
						if(qrcode->data[(qrcode->width - i - 1)*qrcode->width+(qrcode->width - k - 1)]&0x01)
						{
							p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
							m_Wide = k >> 4;
							p_QRListDataDot += m_Wide;
							m_Wide = k & 0xf;
							m_GetData = *p_QRListDataDot;
							m_GetData |= 1 <<  (15-m_Wide);
							*p_QRListDataDot = m_GetData;
						}
					}
					if(qrcode->width & 0xf)
					{
						p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
						k = qrcode->width >> 4;
						p_QRListDataDot += k;
						m_GetData = *p_QRListDataDot ;
						k = 16 - (qrcode->width & 0xf);
						*p_QRListDataDot = m_GetData >> k;
					}
				}
				
			}
			p_ListDataDot += m_Reg_R0 * (qrcode->width+4);
			QRcode_free(qrcode);
			return PROCESS_FINISH;
		}

	}
#endif

	if(m_charType == 0x48)
	{
		i = PrinterCore();
		i += PrinterCore()<<8;
		if(i != 6)
		{
			return PROCESS_CONTINUE;
		}
		if(PrinterCore() != 48)
		{
			return PROCESS_CONTINUE;
		}
		if(PrinterCore() != 48)
		{
			return PROCESS_CONTINUE;
		}
		
		i = 0;
		g_returnBuffer[i++] =  0x37;
		g_returnBuffer[i++] =  0x22;
		g_returnBuffer[i++] =  PrinterCore();
		g_returnBuffer[i++] =  PrinterCore();
		g_returnBuffer[i++] =  PrinterCore();
		g_returnBuffer[i++] =  PrinterCore();
		if(g_ReturnEp == 0xA001)
		{
			PRINTER_PDL.RS232._SendBuf(g_returnBuffer,i);
		}
		if(g_ReturnEp == 0xA002)
		{
			PRINTER_PDL.TTL._SendBuf(g_returnBuffer,i);
		}	
		if(g_ReturnEp == 0xA003)
		{
		 PRINTER_PDL.USB._ReturnNBytes(g_returnBuffer,i);
		}	
		Delay1ms(3);
	}
	else if(m_charType == 0x6B)
	{
		m_pL = PrinterCore();//pL
		m_pH = PrinterCore();//pH
		m_cn = PrinterCore();//cn
		m_fn = PrinterCore();//fn
		
		//QR�룺ѡ���ͺ� (cn = 49 , fn = 65)
		if((m_cn==49)&&(m_fn == 65))
		{
			
			PrinterCore();//n1
			PrinterCore();//n2
		}
		//QR�룺�趨ģ���С (cn = 49 , fn = 67)
		else if((m_cn==49)&&(m_fn == 67))
		{
			
			m_Reg_R0 = PrinterCore();//n
			if(m_Reg_R0 == 0)
			{
				m_Reg_R0 = 3;
			}
			s_PrintParameters.m_QRZoom = m_Reg_R0;
		}
		//QR�룺ѡ�����У���ȼ� (cn = 49 , fn = 69)
		else if((m_cn==49)&&(m_fn == 69))
		{
			
			g_QRLevel = PrinterCore() & 3;//n
			g_Version = 0;
		}		
		//QR�룺������Ŵ洢��������� (cn = 49 , fn = 80)
		else if((m_cn==49)&&(m_fn == 80))
		{
			if(PrinterCore() != 48)
			{
				return PROCESS_CONTINUE;
			}
			g_QRLen = 	(m_pL + m_pH*256) - 3;
			memset(QRStrBuffer,0,1024);
			
			for(i=0;i<g_QRLen;i++)
			{
				QRStrBuffer[i] = PrinterCore();
			}
			//������ά��

			
			QRcode_free(qrcode);
			qrcode = QRcode_encodeString(QRStrBuffer, g_Version,(QRecLevel) g_QRLevel, QR_MODE_8, 1);
			if(qrcode != NULL)
			{
				//***************************************************
				g_QR_enable = 0x123;

				return PROCESS_CONTINUE;
			}				
			
		}
		//QR�룺��ӡ���Ŵ洢����ķ������� (cn = 49 , fn = 81)
		else if((m_cn==49)&&(m_fn == 81))
		{
			if(PrinterCore() != 48)
			{
				return PROCESS_CONTINUE;
			}
			//��ӡ��ά��
		//	g_QR_enable |= 0xA000;
		//	g_QR_SpaceCount = 0;
			if(g_QR_enable == 0x123)
			{
				g_QR_enable = 0;
				//***************************************************
				if(s_CodeBarCon.m_BarSpace > g_CalcPrintPos)
				{
					*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
					*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
					*p_ListDataDot++ = s_CodeBarCon.m_BarSpace - g_CalcPrintPos;
					g_CalcPrintPos = s_CodeBarCon.m_BarSpace;
				}
				//**************************************************************************
				*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
				*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
				//-------------ͼ�εĿ������п��ܳ���255��
				*p_ListDataDot++ = (qrcode->width << 4) | s_PrintParameters.m_QRZoom;//�ַ����ȷŴ�
				*p_ListDataDot++ = ((qrcode->width+4) << 4) | s_PrintParameters.m_QRZoom;//�߶ȸ���Ŵ����仯
				//-------------
				*p_ListDataDot++ = 0;
				if (p_ListPrease->m_PrintLineHigh < ((qrcode->width+4)  * s_PrintParameters.m_QRZoom) )
				{
					p_ListPrease->m_PrintLineHigh = ((qrcode->width+4)  * s_PrintParameters.m_QRZoom);
				}
				//**************************************************************************

				m_Reg_R0 = ((qrcode->width)>> 4);
				if((qrcode->width) & 0xf)
				{
					m_Reg_R0++;
				}
				p_QRListDataDot = p_ListDataDot;
				for(i=0;i<2000;i++)
				{
					*p_QRListDataDot++ = 0;
				}

				g_CalcPrintPos += qrcode->width *  s_PrintParameters.m_QRZoom;

				if (p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
				{//̨��
					for (i = 0; i < qrcode->width; ++i)
					{
						for (k = 0; k < qrcode->width; ++k)
						{
							if(qrcode->data[i*qrcode->width+k]&0x01)
							{
								p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
								m_Wide = k >> 4;
								p_QRListDataDot += m_Wide;
								m_Wide = k & 0xf;
								m_GetData = *p_QRListDataDot;
								m_GetData |= 1 <<  (15-m_Wide);
								*p_QRListDataDot = m_GetData;
							}
						}
						if(qrcode->width & 0xf)
						{
							p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
							k = qrcode->width >> 4;
							p_QRListDataDot += k;
							m_GetData = *p_QRListDataDot ;
							k = 16 - (qrcode->width & 0xf);
							*p_QRListDataDot = m_GetData >> k;
						}
					}
				}
				else
				{//�����
					for (i = 0; i < qrcode->width; ++i)
					{
						for (k = 0; k < qrcode->width; ++k)
						{
							if(qrcode->data[(qrcode->width - i - 1)*qrcode->width+(qrcode->width - k - 1)]&0x01)
							{
								p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
								m_Wide = k >> 4;
								p_QRListDataDot += m_Wide;
								m_Wide = k & 0xf;
								m_GetData = *p_QRListDataDot;
								m_GetData |= 1 <<  (15-m_Wide);
								*p_QRListDataDot = m_GetData;
							}
						}
						if(qrcode->width & 0xf)
						{
							p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
							k = qrcode->width >> 4;
							p_QRListDataDot += k;
							m_GetData = *p_QRListDataDot ;
							k = 16 - (qrcode->width & 0xf);
							*p_QRListDataDot = m_GetData >> k;
						}
					}
					
				}
				p_ListDataDot += m_Reg_R0 * (qrcode->width+4);
				//m_ProcessFlag = PROCESS_FINISH;
				QRcode_free(qrcode);
				return PROCESS_FINISH;
			}			
			
		}
		//QR�룺���ͷ��Ŵ洢����ķ������ݴ�С��Ϣ (cn = 49 , fn = 82)
		else if((m_cn==49)&&(m_fn == 82))
		{
			if(PrinterCore() != 48)
			{
				return PROCESS_CONTINUE;
			}
			//������ά��
			QRcode_free(qrcode);
			qrcode = QRcode_encodeString(QRStrBuffer, g_Version, (QRecLevel)g_QRLevel, QR_MODE_8, 1);
			if(qrcode != NULL)
			{
				//***************************************************
				g_QR_enable = 0x123;

				return PROCESS_CONTINUE;
			}		
		}
		
	}		
	
	
	
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned int __GS_6B_Order(void)
** Descriptions:       ��ӡһά����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_6B_Order(void)
{
#ifdef QR_ENCODE_ENABLE
	int i,k;
	char	QRStrBuffer[1024];//���뻺����

	unsigned int	m_Reg_R0;
#endif
#ifdef PDF417_ENCODE_ENABLE
	unsigned int	m_Reg_R0;
	int i,k,m,m_pdfSize;
	int cols;
	pdf417param p;
	char	PDFStrBuffer[1024];//���뻺����
#endif

	if (g_CalcPrintPos > g_SavePrintPos)////�ж��Ƿ������ʼλ��
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
	//	m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
		return  PROCESS_FINISH;
	}
//	s_CodeBarCon.m_CharSpace;
	m_charType = PrinterCore();//�õ�����������
	if (m_charType == 0x49)//code128
	{
//		CODE128_encode

		m_charType = 0;
		if(ProcessCode128() != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if((m_charType == 2) ||(m_charType == 67)) //EAN13
	{
		if (ProcessEAN13(m_charType) != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if((m_charType == 3) ||(m_charType == 68)) //EAN8
	{
		if (ProcessEAN8(m_charType) != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if((m_charType == 0) ||(m_charType == 65)) //UPC-A
	{
		if (ProcessUPCA(m_charType) != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if((m_charType == 1) ||(m_charType == 66)) //UPC-E
	{
		if (ProcessUPCE(m_charType) != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if((m_charType == 4) ||(m_charType == 69)) //UPC-E
	{
		if (ProcessCODE39(m_charType) != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if(m_charType == 72) //CODE93
	{
		if (ProcessCODE93() != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if((m_charType == 5) ||(m_charType == 70))//ITF25
	{
		if (ProcessITF25(m_charType) != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}
	if((m_charType == 6) ||(m_charType == 71))//CODABAR
	{
		if (ProcessCODABAR(m_charType) != 0)
		{
			s_PrintOrderstr.m_GetdataPos = 0;
		}
		else
		{
			m_charType = 0xaa;
		}
	}

	if (m_charType == 0xAA)//���봦��
	{
		m_charType = s_CodeBarCon.m_CharSpace ;
		if (p_ListPrease->m_PrintDir ==PRINT_DIRECT_FX)
		{
			m_charType = 3 - m_charType;
		}
		if(m_charType == 1)//�ȴ�ӡ�����ַ�
		{
			CodeBarStr[s_PrintOrderstr.m_GetdataPos++] = 0x1D;
			CodeBarStr[s_PrintOrderstr.m_GetdataPos++] = 0x6B;
			CodeBarStr[s_PrintOrderstr.m_GetdataPos++] = 0xFF;
		}
		else if(m_charType == 2)//���ӡ�����ַ�
		{
			m_charType = 0xff;

		}
		else//����ӡ�����ַ�
		{
			s_PrintOrderstr.m_GetdataPos = 0;
			m_charType = 0xff;
		}

	}
	if (m_charType == 0xff)//��ӡ����
	{
		*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
		*p_ListDataDot++ = PRINT_CURVE;//��ӡ����ͷ
		//-------------ͼ�εĿ������п��ܳ���255��
		*p_ListDataDot++ = p_ListPrease->m_PrintDir;//��ӡ����
		p_ListPrease->m_PrintLineHigh =  s_CodeBarCon.m_BarHigh;//����Ŵ���

		if(p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
		{
			for(m_charType = 0;m_charType < BUFFER_SHORT_LENGTH;m_charType++)
			{
				*p_ListDataDot++ = Buffer_CodeBar[m_charType];
			}
		}
		else
		{
			ChangeBuffer();
			for(m_charType = 0;m_charType < BUFFER_SHORT_LENGTH;m_charType++)
			{
				*p_ListDataDot++ = Buffer_Dataflash[m_charType];
			}

		}

		g_CalcPrintPos = s_PrintParameters.m_positions;//������
		return PROCESS_FINISH;
	}
#ifdef QR_ENCODE_ENABLE
	if((m_charType == 32) ||(m_charType == 97))//CODABAR
	{
		while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR)
		{
		}
		//for(i=0;i<1024;i++)
		//{
		//	QRStrBuffer[i] = 0;
		//}
		m_Reg_R0 = PrinterCore();//�õ��汾��
		mapHigh  = PrinterCore();//�õ������ȼ�


		if(m_charType == 32)
		{
			m_Wide = 0;
			i = 0;
			m_GetData = 1;
			while(m_GetData != 0)
			{
				m_GetData = PrinterCore();
				QRStrBuffer[i++] = m_GetData;
				m_Wide++;
			}
			m_Wide--;
		}
		else
		{
			m_Wide = PrinterCore();
			m_Wide += (PrinterCore() << 8)&0xff00;
			for(i=0;i<m_Wide;i++)
			{
				QRStrBuffer[i] = PrinterCore();
			}
		}
		QRStrBuffer[i] = 0;
		QRcode_free(qrcode);
		qrcode = QRcode_encodeString(QRStrBuffer, m_Reg_R0, (QRecLevel)mapHigh, QR_MODE_8, 1);
		if(qrcode != NULL)
		{
			//***************************************************
			if(s_CodeBarCon.m_BarSpace > g_CalcPrintPos)
			{
				*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
				*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
				*p_ListDataDot++ = s_CodeBarCon.m_BarSpace - g_CalcPrintPos;
				g_CalcPrintPos = s_CodeBarCon.m_BarSpace;
			}
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
			//-------------ͼ�εĿ������п��ܳ���255��
			*p_ListDataDot++ = (qrcode->width << 4) | s_PrintParameters.m_QRZoom;//�ַ����ȷŴ�
			*p_ListDataDot++ = ((qrcode->width+4) << 4) | s_PrintParameters.m_QRZoom;//�߶ȸ���Ŵ����仯
			//-------------
			*p_ListDataDot++ = 0;
			if (p_ListPrease->m_PrintLineHigh < ((qrcode->width+4)  * s_PrintParameters.m_QRZoom) )
			{
				p_ListPrease->m_PrintLineHigh = ((qrcode->width+4)  * s_PrintParameters.m_QRZoom);
			}
			//**************************************************************************

			m_Reg_R0 = ((qrcode->width)>> 4);
			if((qrcode->width) & 0xf)
			{
				m_Reg_R0++;
			}
			p_QRListDataDot = p_ListDataDot;
			for(i=0;i<2000;i++)
			{
				*p_QRListDataDot++ = 0;
			}

			g_CalcPrintPos += qrcode->width *  s_PrintParameters.m_QRZoom;

			if (p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
			{//̨��
				for (i = 0; i < qrcode->width; ++i)
				{
					for (k = 0; k < qrcode->width; ++k)
					{
						if(qrcode->data[i*qrcode->width+k]&0x01)
						{
							p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
							m_Wide = k >> 4;
							p_QRListDataDot += m_Wide;
							m_Wide = k & 0xf;
							m_GetData = *p_QRListDataDot;
							m_GetData |= 1 <<  (15-m_Wide);
							*p_QRListDataDot = m_GetData;
						}
					}
					if(qrcode->width & 0xf)
					{
						p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
						k = qrcode->width >> 4;
						p_QRListDataDot += k;
						m_GetData = *p_QRListDataDot ;
						k = 16 - (qrcode->width & 0xf);
						*p_QRListDataDot = m_GetData >> k;
					}
				}
			}
			else
			{//�����
				for (i = 0; i < qrcode->width; ++i)
				{
					for (k = 0; k < qrcode->width; ++k)
					{
						if(qrcode->data[(qrcode->width - i - 1)*qrcode->width+(qrcode->width - k - 1)]&0x01)
						{
							p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
							m_Wide = k >> 4;
							p_QRListDataDot += m_Wide;
							m_Wide = k & 0xf;
							m_GetData = *p_QRListDataDot;
							m_GetData |= 1 <<  (15-m_Wide);
							*p_QRListDataDot = m_GetData;
						}
					}
					if(qrcode->width & 0xf)
					{
						p_QRListDataDot = p_ListDataDot + m_Reg_R0 * (i+4);
						k = qrcode->width >> 4;
						p_QRListDataDot += k;
						m_GetData = *p_QRListDataDot ;
						k = 16 - (qrcode->width & 0xf);
						*p_QRListDataDot = m_GetData >> k;
					}
				}
				
			}
			p_ListDataDot += m_Reg_R0 * (qrcode->width+4);
			//m_ProcessFlag = PROCESS_FINISH;
				QRcode_free(qrcode);
			return PROCESS_FINISH;
		}

	}
#endif
#ifdef PDF417_ENCODE_ENABLE
	if((m_charType == 33) ||(m_charType == 99))//CODABAR
	{


		if(m_charType == 33)
		{
			m_Wide = 0;
			i = 0;
			m_GetData = 1;
			while(m_GetData != 0)
			{
				m_GetData = PrinterCore();
				PDFStrBuffer[i++] = m_GetData;
				m_Wide++;
			}
			m_Wide--;
		}
		else
		{
			m_Wide = PrinterCore();
			m_Wide += (PrinterCore() << 8)&0xff00;
			for(i=0;i<m_Wide;i++)
			{
				PDFStrBuffer[i] = PrinterCore();
			}
		}
		PDFStrBuffer[i] = 0;

	//	SendChar(0xaa);
		pdf417init(&p);
		p.text = PDFStrBuffer;
		p.options = PDF417_INVERT_BITMAP;
		paintCode(&p);
		if (p.error)
		{
			pdf417free(&p);
		}
		else
		{
			cols = p.bitColumns / 8 + 1;

		//	SendChar(cols);
		//	SendChar(p.lenBits);
		//	SendChar(p.lenBits >> 8);


			if((p.lenBits % cols) != 0 )
			{
				cols--;
			}
			m_pdfSize = cols * 8;
			m_high = p.lenBits/cols;

			//***************************************************
			if(s_CodeBarCon.m_BarSpace > g_CalcPrintPos)
			{
				*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
				*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
				*p_ListDataDot++ = s_CodeBarCon.m_BarSpace - g_CalcPrintPos;
				g_CalcPrintPos = s_CodeBarCon.m_BarSpace;
			}
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
			//-------------ͼ�εĿ������п��ܳ���255��
			*p_ListDataDot++ = (m_pdfSize << 4) | 2;//�ַ����ȷŴ�
			*p_ListDataDot++ = (m_high << 4) | 8;//�߶ȸ���Ŵ����仯
			//-------------
			*p_ListDataDot++ = 0;
			if (p_ListPrease->m_PrintLineHigh < (m_high  * 8) )
			{
				p_ListPrease->m_PrintLineHigh = (m_high  * 8);
			}
			m = 0;

		//	for (k = 0; k < p.lenBits; ++k)
		//	{
		//		SendChar((int)p.outBits[k] & 0xff);
		//	}
			for(i=0;i<m_high;i++)
			{
				PRINTER_PDL.SYS._WDG_ReloadCounter();
				for(k=0;k<cols;k++)
				{
					m_GetData = ((unsigned char)p.outBits[m++]);

					if((k&1)==0)
					{
						m_Reg_R0 = (~m_GetData)&0xFF;
					}
					if(k&1)
					{
						m_Reg_R0 = m_Reg_R0 << 8;
						m_GetData = (~m_GetData)&0xFF;;
						m_Reg_R0 |= m_GetData;
						*p_ListDataDot++ = m_Reg_R0;
					}
				}
				if(cols & 1)
				{
					*p_ListDataDot++ = m_Reg_R0;
				}

			}
			g_CalcPrintPos += m_pdfSize *  2;

		    pdf417free(&p);
		    return PROCESS_FINISH;
	 	}
	}
#endif
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __DC2_6A_Order(void)
** Descriptions:      ��ת
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��

0 --- 0
1 --- 90
2 --- 180
3 --- 270
*********************************************************************************************************/


unsigned int __DC2_6A_Order(void)
{
	

	g_BarCodeDegree =  PrinterCore() & 3;
	
	
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __GS_6B_Order(void)
** Descriptions:      ��������
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/


unsigned int __DC2_6B_Order(void)
{
	m_GetData = PrinterCore();
	m_GetData |= PrinterCore()<<8;
	if(m_GetData < 360)
	{
		g_BarCode_x = m_GetData;
	}
	m_GetData = PrinterCore();
	m_GetData |= PrinterCore()<<8;
	g_BarCode_y	= m_GetData;
		
	g_BarCode_SpaceCount = 0;
	
	
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_6C_Order(void)
** Descriptions:      ��������
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/


unsigned int __GS_6C_Order(void)
{
	m_GetData = PrinterCore();
	m_GetData |= PrinterCore()<<8;
	if(m_GetData < 360)
	{
		g_QR_x = m_GetData;
	}
	m_GetData = PrinterCore();
	m_GetData |= PrinterCore()<<8;
	g_QR_y	= m_GetData;
		
	g_QR_SpaceCount = 0;
	
	
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_6B_Order(void)
** Descriptions:       ��ӡһά����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
1B 73 2D 18 1D 48 01 12 6A 03 12 6B 20 00 00 00 1D 6E 49 0E 7B 41 34 30 30 30 2D 38 35 30 2D 38 38 30 0D 0D 0D 0D 0D 0D 0D 0D 0D 0D 0D 0D 0D 0D 0D 

1D 48 02 12 6A 00 12 6B 00 00 00 00 1D 6E 49 0E 7B 41 34 30 30 30 2D 38 35 30 2D 38 38 30 0D
*********************************************************************************************************/




unsigned int __GS_6E_Order(void)
{
	unsigned short m_alignType;
#ifdef QR_ENCODE_ENABLE
	int i;
	char	QRStrBuffer[1024];//���뻺����

	unsigned int	m_Reg_R0;
#endif
	s_CodeBarCon.m_BarSpace = 0;
	m_charType = PrinterCore();//�õ�����������
	while(s_PrinterMOTOPar.m_StopPrint != ENABLE_VAR);
	m_alignType = g_alignType;
	g_alignType = 0;
	if (m_charType == 0x49)//code128
	{
//		CODE128_encode
		if(ProcessCode128() == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}
	}
	if((m_charType == 2) ||(m_charType == 67)) //EAN13
	{
		if (ProcessEAN13(m_charType) == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}
	}
	if((m_charType == 3) ||(m_charType == 68)) //EAN8
	{
		if (ProcessEAN8(m_charType) == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}

	}
	if((m_charType == 0) ||(m_charType == 65)) //UPC-A
	{
		if (ProcessUPCA(m_charType) == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}

	}
	if((m_charType == 1) ||(m_charType == 66)) //UPC-E
	{
		if (ProcessUPCE(m_charType) == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}

	}
	if((m_charType == 4) ||(m_charType == 69)) //UPC-E
	{
		if (ProcessCODE39(m_charType) == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}

	}
	if(m_charType == 72) //CODE93
	{
		if (ProcessCODE93() == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}

	}
	if((m_charType == 5) ||(m_charType == 70))//ITF25
	{
		if (ProcessITF25(m_charType) == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}

	}
	if((m_charType == 6) ||(m_charType == 71))//CODABAR
	{
		if (ProcessCODABAR(m_charType) == 0)
		{
			//
			g_BarCodeLen = g_BarLen;
			g_BarCode_enable = 0xA123;
			g_BarCode_SpaceCount = 0;
			g_BarCodeHigh = s_CodeBarCon.m_BarHigh + g_BarCharHigh + BAR_CHAR_SPACE;
			SetCharToBarCodeBuf();
			g_BarCodeHigh_Pro = g_BarCodeHigh;
			if(g_BarCodeDegree&1)
			{
					g_BarCodeHigh_Pro = g_BarCodeLen;
			}
		}

	}
	s_PrintOrderstr.m_GetdataPos = 0;
	s_PrintOrderstr.pSpecialposition = 0;				

	
	g_alignType = m_alignType;
#ifdef QR_ENCODE_ENABLE
	if((m_charType == 32) ||(m_charType == 97))//CODABAR
	{
		m_Reg_R0 = PrinterCore();//�õ��汾��
		mapHigh  = PrinterCore();//�õ������ȼ�

		if(m_charType == 32)
		{
			m_Wide = 0;
			i = 0;
			m_GetData = 1;
			while(m_GetData != 0)
			{
				m_GetData = PrinterCore();
				QRStrBuffer[i++] = m_GetData;
				m_Wide++;
			}
			m_Wide--;
		}
		else
		{
			m_Wide = PrinterCore();
			m_Wide += (PrinterCore() << 8)&0xff00;
			for(i=0;i<m_Wide;i++)
			{
				QRStrBuffer[i] = PrinterCore();
			}
		}
		QRStrBuffer[i] = 0;



		QRcode_free(qrcode);
		qrcode = QRcode_encodeString(QRStrBuffer, m_Reg_R0, (QRecLevel)mapHigh, QR_MODE_8, 1);
		if(qrcode != NULL)
		{
			//***************************************************
			g_QR_enable = 0xA123;
			g_QR_SpaceCount = 0;
			//m_ProcessFlag = PROCESS_FINISH;
			return PROCESS_CONTINUE;
		}

	}
#endif
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_42_Order(void)
** Descriptions:      1D 42  n  ��ӡ����
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_42_Order(void)
{
	m_GetData = PrinterCore();
	s_PrintParameters.m_Inverse = m_GetData & 1;
	
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_48_Order(void)
** Descriptions:      1D 48  n  ��ӡ�����ַ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��

[��ʽ] ASCII �� GS H n 
ʮ�������� 1D 48 n 
ʮ������ 29 72 n 
[��Χ] 0 �� n �� 3, 48 �� n �� 51 
[����] ��ӡ����ʱ��Ϊ HRI �ַ�ѡ���ӡλ�á� 
n ָ�� HRI ��ӡλ�ã� 
n ��ӡλ�� 
0, 48 ����ӡ 
1, 49 �����Ϸ� 
2, 50 �����·� 
3, 51 �����ϡ��·�����ӡ

*********************************************************************************************************/
unsigned int __GS_48_Order(void)
{
	m_GetData = PrinterCore();
	s_CodeBarCon.m_CharSpace = m_GetData & 3;
	if((m_GetData & 3) == 0)
	{
		g_BarCharHigh = 0;
	}
	else if((m_GetData & 3) == 3)
	{
		g_BarCharHigh = 48;
	}
	else
	{
		g_BarCharHigh = 24;
	}
	
	
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned int __GS_4C_Order(void)
** Descriptions:      1D 4C  nL nH �������հ׵�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
�� nL �� nH ������߾ࣻ 
��߾�����Ϊ[(nL + nH �� 256) 
�ڱ�׼ģʽ�£�������ֻ�������ײ���Ч�� 
������ó����������ô�ӡ���ȣ���ȡ�����ô�ӡ���ȡ� 
����������ƶ���λ���� GS P �������õģ��ı�����ͺ����ƶ���λ��Ӱ�쵱 ǰ����߾ࡣ
*********************************************************************************************************/
unsigned int __GS_4C_Order(void)
{
 	unsigned short i;
	i =  PrinterCore();
	m_GetData = PrinterCore();
	i += m_GetData << 8;
	m_GetData = i;
	if(m_GetData != 0)
	{
		if (m_GetData > g_CalcPrintPos)
		{
			//**************************************************************************
			*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
			*p_ListDataDot++ = PRINT_SPACE;//��ӡ����ͷ
			*p_ListDataDot++ = m_GetData - g_CalcPrintPos;
			g_CalcPrintPos = m_GetData;
			p_ListPrease->m_PrintLineHigh = 24;//Ĭ��һ�еĸ߶�Ϊ8;
			s_PrintParameters.m_Liftpos = m_GetData;
		}

	}
	else
	{

		p_ListPrease->m_LeftFreeDot = s_PrintParameters.m_Liftpos;
		g_CalcPrintPos = s_PrintParameters.m_Liftpos;//��ӡ���ݵ���ʼλ��
		g_SavePrintPos = g_CalcPrintPos;		

	}
	return PROCESS_CONTINUE;
}





/*********************************************************************************************************
** Function name:     unsigned int __GS_57_Order(void)
** Descriptions:      1D 48  n  ��ӡ�����ַ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_57_Order(void)
{
	m_GetData = PrinterCore();
	if((m_GetData > 0)&&(m_GetData<8))
	{
		s_PrintParameters.m_QRZoom = m_GetData;
	}
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __GS_51_Order(void)
** Descriptions:      ���ú���������ƶ���λ 
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_50_Order(void)
{
	
	PrinterCore();
	PrinterCore();

	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __GS_51_Order(void)
** Descriptions:      1D 51  n  ��ӡ����λ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_51_Order(void)
{
	m_GetData = PrinterCore();
	s_CodeBarCon.m_BarSpace = m_GetData&0xff;
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:    unsigned int __GS_77_Order(void)
** Descriptions:      1D 77  n  ��ӡ�������
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_77_Order(void)
{
	m_GetData = PrinterCore();
	if (m_GetData == 0)
	{
		m_GetData = 1;
	}
	s_CodeBarCon.m_Barwide = m_GetData & 0xF;
	s_PrintParameters.m_QRZoom = m_GetData & 0xF;
	return PROCESS_CONTINUE;
}
/*********************************************************************************************************
** Function name:     unsigned int __GS_68_Order(void)
** Descriptions:       1D 68  n  ��ӡ����߶�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_68_Order(void)
{
	m_GetData = PrinterCore();
	if (m_GetData == 0)
	{
		m_GetData = 50;
	}
	s_CodeBarCon.m_BarHigh = m_GetData&0x7F;
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned int __GS_56_Order(void)
** Descriptions:       ��ֽ��ֽ
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_56_Order(void)
{
	m_GetData = PrinterCore();
	if(m_GetData < 65)
	{
		return PROCESS_CONTINUE;
	}
	
	PrinterCore();
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:    unsigned int __GS_74_Order(void)
** Descriptions:     1D 74
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
Specification A
n	Code Page 													n 	Code Page
0 	Normal* 													32 	Codepage 1252 (Windows Latin-1)
1 	CodePage437 (USA, Std. Europe) 		33 	Codepage 1250 (Windows Latin-2)
2 	Katakana 													34 	Codepage 1251 (Windows Cyrillic)
3 	CodePage437 (USA, Std. Europe) 		64 	Codepage 3840 (IBM-Russian)
4 	Codepage 858 (Multilingual) 			65 	Codepage 3841 (Gost)
5 	Codepage 852 (Latin-2) 						66 	Codepage 3843 (Polish)
6 	Codepage 860 (Portuguese) 				67 	Codepage 3844 (CS2)
7 	Codepage 861 (Icelandic) 					68 	Codepage 3845 (Hungarian)
8 	Codepage 863 (Canadian French) 		69 	Codepage 3846 (Turkish)
9 	Codepage 865 (Nordic) 						70 	Codepage 3847 (Brazil-ABNT)
10	Codepage 866 (Cyrillic Russian) 	71 	Codepage 3848 (Brazil-ABICOMP)
11 	Codepage 855 (Cyrillic Bulgarian) 72 	Codepage 1001 (Arabic)
12 	Codepage 857 (Turkey) 						73 	Codepage 2001 (Lithuanian-KBL)
13 	Codepage 862 (Israel (Hebrew) ) 	74 	Codepage 3001 (Estonian-1)
14 	Codepage 864 (Arabic) 						75 	Codepage 3002 (Estonian-2)
15 	Codepage 737 (Greek) 							76 	Codepage 3011 (Latvian-1)
16 	Codepage 851 (Greek) 							77 	Codepage 3012 (Latvian-2)
17 	Codepage 869 (Greek) 							78 	Codepage 3021 (Bulgarian)
18 	Codepage 928 (Greek) 							79 	Codepage 3041 (Maltese)
19 	Codepage 772 (Lithuanian) 				255 User Setting Blank Code Page
20 	Codepage 774 (Lithuanian)
21 	Codepage 874 (Thai)



*********************************************************************************************************/


unsigned int __GS_74_Order(void)
{
	m_GetData = PrinterCore();
	if(m_GetData < 22)
	{
		g_CodePage = m_GetData;
	}
	else if((31 < m_GetData) && (m_GetData < 35))
	{
		g_CodePage = m_GetData - 10;//-32 + 22
	}
	else if((63 < m_GetData) && (m_GetData < 80))
	{
		g_CodePage = m_GetData - 39;// - 64 + 25
	}
	else if( m_GetData == 35)
	{
		g_CodePage = 41;// - 64 + 25
	}
	else if( m_GetData == 30)
	{
		g_CodePage = 30;// - 64 + 25
	}
	else if( m_GetData == 31)
	{
		g_CodePage = 31;// - 64 + 25
	}
	else
	{
		g_CodePage = 0;
	}

	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_62_Order(void)
** Descriptions:       1D 62
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_62_Order(void)
{
	PrinterCore();
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_45_Order(void)
** Descriptions:
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_45_Order(void)
{
	PrinterCore();
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_2F_Order(void)
** Descriptions:       ��ӡ�Զ���ͼ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_2F_Order(void)
{
	if (g_CalcPrintPos > g_SavePrintPos)////�ж��Ƿ������ʼλ��
	{
		__SETPRIMASK();
		Receive_count += 2;
		//g_Order_count = m_OrderSave ;
		(*p_OcAndGDAdr) = m_OrderSave;
		__RESETPRIMASK();
	//	m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
		return PROCESS_FINISH;
	}
	Buffer_writer_I = &(p_ListPrease->m_ListBuffer[700]);
	//��ʽ����ͼ��
	m_GetData = PrinterCore();//�õ�ͼ�θ�ʽ������
	if((m_GetData == 0) || (m_GetData == 48))
	{
		m_charType = 0x11;//��4λΪ�� �� 4λΪ��
	}
	else if((m_GetData == 1) || (m_GetData == 49))
	{
		m_charType = 0x21;//��4λΪ�� �� 4λΪ��
	}
	else if((m_GetData == 2) || (m_GetData == 50))
	{
		m_charType = 0x12;//��4λΪ�� �� 4λΪ��
	}
	else
	{
		m_charType = 0x22;//��4λΪ�� �� 4λΪ��
	}
	AT91F_DataFlashADDRRead(TEMP_MAP_BUFF_ADDR,2,Buffer_writer_I);


	m_len = Buffer_writer_I[0];//�õ��ܿ���
	m_high = Buffer_writer_I[1] * 8;

	if((m_len == 0) ||(m_high == 0))
	{
		return PROCESS_IN_LOOP;
	}
	if(m_len == 0xFFFF)
	{
		return PROCESS_IN_LOOP;
	}
	if(m_high == 0xFFFF)
	{
		return PROCESS_IN_LOOP;
	}

	m_CharWide = BUFFER_SHORT_LENGTH * 2;
	if((m_charType & 0xf0) == 0x20)
	{
		m_CharWide = BUFFER_SHORT_LENGTH;
	}

	if (m_len > m_CharWide)
	{
		m_Wide = m_CharWide;
	}
	else
	{
		m_Wide = m_len;
	}

	g_NVMapPrintAddr = TEMP_MAP_BUFF_ADDR + 4;//�վݴ�ŵ�ַ

	CodeBarStr[0] = 0x1D;
	CodeBarStr[1] = 0xFA;
	CodeBarStr[2] = m_charType;
	CodeBarStr[3] = m_len;//ʵ�����ݴ�ſ����ֽ���
	CodeBarStr[4] = m_Wide;//��ӡ�����ֽ���
	CodeBarStr[5] = (m_high >> 8) & 0xff;//��ӡ�߶�
	CodeBarStr[6] = m_high & 0xff;//��ӡ�߶�
	m_GetData = 0;
	s_PrintOrderstr.m_GetdataPos = 7;
	s_PrintOrderstr.pSpecialposition = CodeBarStr;
	return PROCESS_CONTINUE;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_FA_Order(void)
** Descriptions:       ��ӡ�洢ͼ��
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_FA_Order(void)
{
	unsigned short i;
	unsigned int	m_Reg_R0;
	*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer;
	*p_ListDataDot++ = PRINT_MAP;//��ӡ����ͷ
	//-------------ͼ�εĿ������п��ܳ���255��
	m_charType = PrinterCore();//�õ��Ŵ�ϵ��
	Buffer_writer_I = &(p_ListPrease->m_ListBuffer[700]);
	m_len =  PrinterCore();//�õ�һ�����ݵĿ��� �ֽ���

	m_CharWide = m_len >> 1;
	m_CharWide += m_len & 1;
	m_Wide = PrinterCore();//��ӡ��ʵ�ʿ��ȣ� �ֽ���

	m_Reg_R0 = m_Wide * 8;//�õ���ӡ���ȵ�ʵ�ʿ���

	*p_ListDataDot++ = (m_Reg_R0 << 4) | ((m_charType >> 4) & 0xf);//�ַ����ȷŴ�


	mapHigh = (PrinterCore() << 8);//�߶ȸ�8λ
	mapHigh += PrinterCore();//�߶ȵ�8λ

	if (mapHigh > 30)//56
	{
		if ((mapHigh - 30) < 24)
		{
			g_mapCount = mapHigh >> 1;
		}
		else
		{
			g_mapCount = 30;
		}
	}
	else
	{
		g_mapCount = mapHigh;
	}
	m_high = mapHigh - g_mapCount;

	g_CalcPrintPos += m_Reg_R0 * ((m_charType >> 4) & 0xf);
	m_charType = m_charType & 0xf;//�߶ȷŴ���

	*p_ListDataDot++ = ((g_mapCount) << 4) | m_charType;//ͼ�εĸ߶Ȳ������仯
	*p_ListDataDot++ = 0;
	//-------------


	p_ListPrease->m_PrintLineHigh = g_mapCount * m_charType;


	i = m_Wide >> 1;
	i += m_Wide & 1;

	if(m_Wide == m_len)
	{
		m_Reg_R0 = g_mapCount * i;
		AT91F_DataFlashADDRRead(g_NVMapPrintAddr,m_Reg_R0,p_ListDataDot);
		g_NVMapPrintAddr += m_Reg_R0 *2 ;
		p_ListDataDot += m_Reg_R0;
	}
	else
	{
		while(g_mapCount > 0)
		{
			AT91F_DataFlashADDRRead(g_NVMapPrintAddr,i,p_ListDataDot);
			g_NVMapPrintAddr += m_CharWide * 2;
			p_ListDataDot += i;
			g_mapCount--;
		}
	}

	if (m_high != 0)
	{
		CodeBarStr[5] = (m_high>>8) & 0xff;//��ӡ�߶�
		CodeBarStr[6] = (m_high) & 0xff;//��ӡ�߶�
		m_GetData = 0;
		s_PrintOrderstr.m_GetdataPos = 7;
		s_PrintOrderstr.pSpecialposition = CodeBarStr;
	}
	p_ListPrease->m_PrintLineSpace = 0;

	return PROCESS_FINISH;
}


/*********************************************************************************************************
** Function name:     unsigned int __GS_2A_Order(void)
** Descriptions:       1D 2A  n  ͼ�����س���
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
*********************************************************************************************************/
unsigned int __GS_2A_Order(void)
{
	/*
	[����] �����´�λͼ
	[��ʽ] ASCII�� GS * x y d1��dk
	ʮ�������� 1D 2A x y d1��dk
	ʮ������ 29 42 x y d1��dk
	[��Χ] 1 �� x �� 255
	1 �� y �� 8
	x �� y �� 1536
	0 �� d �� 255
	k=x*y*8 ��0x3000
	[����] ��x ��y ָ���ĵ��������´�λͼ��
	. x*8 Ϊˮƽ���������
	. y*8 Ϊ��ֱ���������
	[ע��] . ���x . y ������ָ����Χ�����ֹ�����
	. d ��ʾλͼ���ݡ�����(d) ָ����ӡλΪ1������ӡλΪ0��
	m_charType
	m_Reg_R0
	m_Reg_R0
	*/
	unsigned int	m_Reg_R0;
	 unsigned short i,com;
	m_Wide = PrinterCore();//�õ�ͼ�εĿ��� ���� �� m_Wide �� 8;
	m_high = PrinterCore();//�õ��߶��ֽ����߶ȵĵ���Ϊ m_high �� 8
	m_len = m_Wide * m_high * 8;//�õ��ֽ��ܳ���
	m_CharWide = m_Wide * 8;//�õ�ͼ�ο���
	Buffer_writer_I = &(p_ListPrease->m_ListBuffer[700]);
	//=��ͼ��������������һ��������====================
	Erase_Sector = 0;
	for (i=0;i<256;i++)
	{
		Buffer_writer_I[i]= 0;
	}
	if((m_Wide == 0) || (m_high == 0) )
	{
		AT91F_DataFlashPageWrite (TEMP_MAP_BUFF_ADDR,Buffer_writer_I);//����NVMAP��ַ��Ϣ
		//for(i=0;i<0x13BFF;i++);//�ڵ���0x13BFF��ʱԼ����50ms
		return PROCESS_IN_LOOP;
	}

	//=================================================


	//======����12.5K���� ���Դ�����============================================
	if(m_len > 0x3100)
	{
		while(m_len > 0)
		{
			PrinterCore();//��������
		}
	}
	else
	{
		m_GetDataAddrss = (U32)NV_MAP_TEMP_BUFF;
		m_Reg_R0 = 0;
		for (i=0;i<256;i++)
		{
			Buffer_writer_I[i]= 0;
		}
		m_Reg_R0 = 0;

		m_Charhigh = m_high >> 1;
		if((m_high & 1)== 1)
		{
			m_Charhigh++;
		}
		for (com=0;com<m_CharWide;com++)
		{
			m_len = 0;
			for(m_CharDegree=0;m_CharDegree<m_Charhigh;m_CharDegree++)
			{
				m_GetData = (PrinterCore() << 8) & 0xff00;
				m_len++;
				if(m_len < m_high)
				{
					m_GetData |= PrinterCore() & 0x00ff;
				}
				m_len++;
				Buffer_writer_I[m_Reg_R0++] = m_GetData;
				if(m_Reg_R0 > 255)
				{
					m_Reg_R0 = 0;
					AT91F_DataFlashPageWrite (m_GetDataAddrss,Buffer_writer_I);
					m_GetDataAddrss += 0x200;
				}
			}
		}
		if (m_Reg_R0>0)
		{
			AT91F_DataFlashPageWrite (m_GetDataAddrss,Buffer_writer_I);
		}

		if((m_Wide * 8)  > PRINT_HEAD_LENGTH)
		{
			m_Wide = 48;
		}

		//================��������======================================
		ProcessNVBitMap(NV_MAP_TEMP_BUFF,TEMP_MAP_BUFF_ADDR,m_Wide,m_high,&(p_ListPrease->m_ListBuffer[0]));

	}
	return PROCESS_CONTINUE;
}

/*********************************************************************************************************
** Function name:     unsigned unsigned int __PrcessCharCh(void)
** Descriptions:       ��ӡ�ַ�
** input parameters:    ��
** output parameters:   ��
** Returned value:      ��
Description:
1)Reads one character from print data
2)Determines font type (9�17, 12�24, 6�8, Chinese)
3)Loads dot-matrix bitmap from font tables
4)Applies user settings:
   Bold
   Inverse
   Underline
   Rotation
   Zoom
   Spacing
5)Checks if the character fits in current line
6)Transforms the dots (rotate/scale)
7)Stores processed dots into print buffer
8)Returns status whether printing this line is finished or should continue
*********************************************************************************************************/
unsigned int __PrcessCharCh(void)
{

	/*
		�ַ�ͼ�δ�Ÿ�ʽ
	WORD-0		��ӡ�������ͱ�ʶ
	WORD-1		ͼ�ηŴ�����
	WORD-2		ͼ�εĸ߶�      ��8λͼ��ԭʼ�߶�,��8λͼ�ηŴ���
	WORD-3		���¶��� �ּ�� ���λΪ���������־ ��15λΪ�ּ��
	WORD-4		�������ݴ�� ���շŴ�����������
	*/
	unsigned int i,m_CharIndexAddr;
	unsigned int DotArry[32];
	unsigned short m_HoriZoomOut,m_VertZoomOut,m_temp_H,m_temp_M,m_temp_L;
	unsigned short m_Score,m_CharSpace,m_ChineseCharType,m_CharRepertoire,m_ChineseLib,m_boldface,m_Inverse,m_ListScore;
	unsigned short*	p_S_ListDataDot;
	unsigned short*	p_T_ListDataDot;//�����������ַ�ͼ�εĴ��λ��
	unsigned char ReadData[3];
	unsigned int	m_Reg_R0;
	unsigned char m_flagflashl;
	unsigned char m_CharSpro;
	unsigned short m_CodePage;
	unsigned short m_ChinCode;
	unsigned short m_GetDatCount;
	g_finishFlag = PROCESS_CONTINUE; //Resets printing flags and counters
	m_GetDatCount = 1;

	g_printChar = 0xAA55; //Prepares for reading one character


	m_flagflashl = 0;

	m_CodePage = g_CodePage;

	if(g_PrintListOrNorm != 0xAA55) //Normal printing so load all font parameters 
	{
		m_ChineseCharType = s_PrintParameters.m_ChineseCharType;
		m_CharRepertoire = s_PrintParameters.m_CharRepertoire;
		m_CharDegree = s_PrintParameters.m_RotDegree;
		m_CharSpace = s_PrintParameters.m_CharSpace;
		m_boldface = s_PrintParameters.m_boldface;
		
		m_Inverse = s_PrintParameters.m_Inverse;
		
		m_VertZoomOut = s_PrintParameters.m_VertZoomOut;//
		m_HoriZoomOut = s_PrintParameters.m_HoriZoomOut;
		m_ChineseLib = s_PrintrConfig.m_ChineseLib;
		m_charType = s_PrintParameters.m_CharType;//�õ��ַ�����
		m_Score = 0;
		if(s_PrintParameters.m_PrintDir == PRINT_DIRECT_FX)
		{
			if(s_PrintParameters.m_Score_NOR & 1)
			{
				m_Score |= 2;
			}
			if(s_PrintParameters.m_Score_NOR & 2)
			{
				m_Score |= 1;
			}
			m_Score |= s_PrintParameters.m_Score_NOR & 0xF0;
		}
		else
		{
			m_Score = s_PrintParameters.m_Score_NOR;
		}
	}
	else //List-mode printing 
	{
		/*
λ 		���� 		ֵ
				0		1
0 		�� �� 	ȡ�� 	�趨
1 		�� �� 	ȡ�� 	�趨
2 		�»���	ȡ�� 	�趨
3 		����	ȡ��	�趨
		*/ //Simplified bold,inverse,underline from g_ListControlFor
		m_Score = 0;
		g_Char24_17 = 0;
		m_boldface = VALUE_DISABLE;
		if(g_ListControlFor & 2)
		{
			m_boldface = VALUE_ENABLE;
		}		
		m_Inverse = 0;
		if(g_ListControlFor & 8)
		{
			m_Inverse = 1;		
		}
		m_ListScore = 0;
		if(g_ListControlFor & 4)
		{
			m_ListScore = 1;
		}
		if(g_ListControlFor & 1)
		{
			m_Inverse = 0;			
			m_boldface = VALUE_DISABLE;
		}
		m_ChineseCharType = s_PrintParameters.m_ChineseCharType;
		m_CharRepertoire = s_PrintParameters.m_CharRepertoire;
		m_CharDegree = 1; //Fixed rotation
		m_CharSpace = 0;  //Spacing = 0


		m_VertZoomOut = 1;// Fined zoom
		m_HoriZoomOut = 1;
		m_ChineseLib = s_PrintrConfig.m_ChineseLib;
		m_charType = s_PrintParameters.m_CharType;//�õ��ַ�����
	}

	if(g_Char24_17 == 1) //Select font size //(Font size modification control from here)
	{
		m_CharRepertoire = TYPE_ASC9X17; //CharWide = 9, CharHigh
	}
	else
	{
		m_CharRepertoire = TYPE_ASC12X24;
	}
	m_CharSpro = m_GetData;
	
	if(g_DumpReceiveFlage != 0xAAAA)
	{
		m_charType = TYPE_ENGLISH;//TYPE_LITTLECHAR -----> (If want to change the font selection by firmware: This is used to modify the Font Type (Chinese,Little char,English etc)
	}
	
	
	if(m_charType == TYPE_ENGLISH)
	{
		
		
		
	if(m_CharRepertoire == TYPE_ASC9X17)
		{
			m_Charhigh = 17;  //Height
			m_CharWide = 9;  //width
			m_high = 17;
			m_Wide = 9;
			m_GetDataAddrss = (m_GetData - 0x20) * 30 ; //9*17 = 153 dots / 8 = 19.125 bytes ---->(1 byte=8 bits)  
                       //Font 9X17 size = 30 bytes per character ----> because 17 rows x (2 bytes or aligned column) = 34 --->padded/packed -->30 bytes
		}		
		else
		{
			m_Charhigh = 24;
			m_CharWide = 12;
			m_high = 24;
			m_Wide = 12;
			m_GetDataAddrss = (U32)((m_GetData - 0x20) * 36 );
			//font 12X24 size = 36 bytes per character (12*24 = 288 dots, each dot is 1 bit --->convert bits to bytes ==> 288 bits / 8 = 36 bytes)
		}
	}
	if (m_charType == TYPE_LITTLECHAR) //special case for tiny font (6x8 character size)
	{

		m_Charhigh = 8;
		m_CharWide = 6;
		m_high = 8;
		m_Wide = 6;
		m_len = m_GetData - 0x20;
		m_len = m_len << 1;
		if (s_PrintParameters.m_Charlist == 1)
		{
			DotArry[0] = CHAR_6X8_1[m_len] & 0xFF000000;
			DotArry[1] = (CHAR_6X8_1[m_len] &0x00FF0000)<<8;
			DotArry[2] = (CHAR_6X8_1[m_len] &0x0000FF00)<<16;
			DotArry[3] = (CHAR_6X8_1[m_len] &0x000000FF)<<24;
			DotArry[4] = CHAR_6X8_1[m_len+1]&0xFF000000;
			DotArry[5] = (CHAR_6X8_1[m_len+1]&0x00FF0000)<<8;
		}
		else
		{
			DotArry[0] = CHAR_6X8_2[m_len] & 0xFF000000;
			DotArry[1] = (CHAR_6X8_2[m_len] &0x00FF0000)<<8;
			DotArry[2] = (CHAR_6X8_2[m_len] &0x0000FF00)<<16;
			DotArry[3] = (CHAR_6X8_2[m_len] &0x000000FF)<<24;
			DotArry[4] = CHAR_6X8_2[m_len+1]&0xFF000000;
			DotArry[5] = (CHAR_6X8_2[m_len+1]&0x00FF0000)<<8;
		}

		m_len = 3;
	}
	if (p_ListPrease->m_PrintDir == PRINT_DIRECT_FX)
	{
		//���нǶ���̨���ӡ����Ϊ׼
		//����ӡ������̨�����180��
		m_CharDegree = (m_CharDegree + 2) & 3; //if printer direction is reverse rotate 180 degree
	}   //If final degree is 90� or 270�, swap width/height.
	if ((m_CharDegree & 1) == 1)
	{
		m_Reg_R0 = m_Charhigh ;
		m_Charhigh = m_CharWide;
		m_CharWide = m_Reg_R0;
	}

//Below loop checks line overflow.(for 384 dots width ----> 384/12(font width) ~~ 32 characters per line)
	if ((g_CalcPrintPos + (m_CharWide * m_HoriZoomOut)) > m_SaverightPos)
	{

		if(s_PrintOrderstr.m_DataFlag == 0)
		{
			__SETPRIMASK();
//			if (m_charType == TYPE_CHINESE)
//				Receive_count += m_GetDatCount;
//			else
				Receive_count += m_GetDatCount;
			//g_Order_count = m_OrderSave ;
			(*p_OcAndGDAdr) = m_OrderSave;
			__RESETPRIMASK();

			//m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
			//goto ProcessEnd;
 
			return PROCESS_FINISH;   //If adding this character exceeds print line width ? stop printing and return from function
		}
		else
		{
//			if (m_charType == TYPE_CHINESE)
//			{
//				*s_PrintOrderstr.pSpecialposition--;
//				*s_PrintOrderstr.pSpecialposition--;
//				s_PrintOrderstr.m_GetdataPos += 2;
//			}
//			else
			{
				*s_PrintOrderstr.pSpecialposition--;
				s_PrintOrderstr.m_GetdataPos += 1;
			}

			//m_ProcessFlag = PROCESS_FINISH;//��ӡһ������
			//goto ProcessEnd;

			return PROCESS_FINISH;
		}

	}
	g_CalcPrintPos += m_CharWide * m_HoriZoomOut; //Update horizontal cursor so after printing 12 dots x 14 chars = 168 dots used (here [Printer Info] example to be consider)
	//*******�õ���������************************************************
#ifdef DEBUG_CHAR_PRINTING
		// MyPrintf((char *)"*_PrcChar m_charType=%X & m_CharRepertoire=%X\r\n",m_charType,m_CharRepertoire);
#endif
	if (m_charType != TYPE_LITTLECHAR)
	{
		if(m_CharRepertoire == TYPE_ASC9X17)
		{
			ReadIntAndDeg917(m_GetDataAddrss,m_Wide,m_high,DotArry); //ReadIntAndDeg917() ? reads 9x17 font dot array
		}
		else
		{
			ReadInFlashAndDeg(m_GetDataAddrss,m_Wide,m_high,DotArry); //ReadInFlashAndDeg() ? reads 12x24 font dot array
		}
	}
codep30:
	//============�߶�����
	m_Reg_R0 = m_Charhigh;
	if(m_Score & 3) 
	{
	//	m_Reg_R0++; //����л���Ԥ�������ַ��ĸ߶�
		m_Reg_R0 += (m_Score>>4)&3;
	}
	i = m_VertZoomOut * m_Reg_R0;
	//********��������***************************************
	if(g_PrintListOrNorm == 0xAA55)
	{
		i = 12;//������ָ߶�
	}


	if (p_ListPrease->m_PrintLineHigh < i )
	{
		p_ListPrease->m_PrintLineHigh = i;
	}

	//********�γ�����***************************************
	//��������    This is the location where print buffer is built
	*p_IndexListData++ = p_ListDataDot - p_ListPrease->m_ListBuffer; //Each character start offset is recorded
	//This tells the printer about width,height,zoom & spacing
	*p_ListDataDot++ = PRINT_DATA;//��ӡ����ͷ
	*p_ListDataDot++ = (m_CharWide << 4) | m_HoriZoomOut;//�ַ����ȷŴ�
	*p_ListDataDot++ = (m_Reg_R0 << 4) | (m_VertZoomOut);//�߶Ⱥ�����Ŵ���
	if ((g_CalcPrintPos + m_CharSpace) <= m_SaverightPos)
	{
		*p_ListDataDot++ = m_UPDown | m_CharSpace;//���¶�����ַ����
		g_CalcPrintPos += m_CharSpace;
	}
	else
	{
		g_finishFlag = PROCESS_FINISH;
		*p_ListDataDot++ = m_UPDown |(m_SaverightPos - g_CalcPrintPos);//���¶�����ַ����
		g_CalcPrintPos = m_SaverightPos;
	}
	p_S_ListDataDot = p_ListDataDot;   //Save into p_S_ListDataDot
	p_T_ListDataDot = p_ListDataDot;
	//************���ݴ���***********************************
	//while (Getdata_ok == 0);//�ȴ��������ݽ������
	if(m_boldface == VALUE_ENABLE)//ȡ���Ӵ�ģʽ
	{
		if(m_CharSpro != 0x6D)
		{
			for (i=31;i>0;i--)
			{
				DotArry[i] |= DotArry[i-1];
			}
		}
		else
		{
			for (i=31;i>0;i--)
			{
				DotArry[i] |= DotArry[i] << 1;
			}			
		}
	}
#ifdef DEBUG_CHAR_PRINTING
	  // MyPrintf("m_Inverse=%d\r\n",m_Inverse);
#endif
	if (m_Inverse != 0)
	{
		
		for (i=0;i<32;i++)
		{
			DotArry[i] = ~DotArry[i];
#ifdef DEBUG_CHAR_PRINTING
	  // MyPrintf("m_Inverse DotArry[%d]=%X\r\n",i,DotArry[i]);
#endif			
		}
	}

	//************������ת�ͷŴ���������������***********************************
	m_Reg_R0 = (m_high << 8) | m_Wide;
	m_CharDegree &= 3;
	if((m_Score & 1) == 1)
	{
		*p_ListDataDot++ = 0xffff;
		if (m_CharWide > 16)
		{
			*p_ListDataDot++ = 0xffff;
		}
		if((m_Score&0x30) == 0x20)
		{
			*p_ListDataDot++ = 0xffff;
			if (m_CharWide > 16)
			{
				*p_ListDataDot++ = 0xffff;
			}
		}		
		
	}
	//������������
	//This converts the glyph rows into head-ready bit patterns, and appends them into:p_ListPrease->m_ListBuffer[]
	CharProDotPro(m_Wide,m_high,m_CharDegree,DotArry);
	//******************************************************************************
	if((m_Score & 2) == 2)
	{
		*p_ListDataDot++ = 0xffff;
		if (m_CharWide > 16)
		{
			*p_ListDataDot++ = 0xffff;
		}
		if((m_Score&0x30) == 0x20)
		{
			*p_ListDataDot++ = 0xffff;
			if (m_CharWide > 16)
			{
				*p_ListDataDot++ = 0xffff;
			}
		}
	}

	if(g_PrintListOrNorm == 0xAA55)
	{
		if(m_ListScore != 0)
		{
			m_ListScore = 12;
			if (m_charType == TYPE_CHINESE)
			{
				m_ListScore = 24;
			}

			for (i=0;i<m_ListScore;i++)
			{
				*(p_T_ListDataDot + i * 2) |= 0x80;
			}

		}
	}
	if (m_charType == TYPE_CHINESE)
	{
		if(g_PrintListOrNorm == 0xAA55)
		{
			if((g_ListControlFor & 0x0100) == 0x0100)
			{
				p_S_ListDataDot += 24;
				for (i=0;i<12;i++)
				{
					*p_T_ListDataDot++ = *p_S_ListDataDot++; //Save character data into line buffer
					*p_T_ListDataDot++ = *p_S_ListDataDot++;
				}

			}
		}

	}

	return g_finishFlag;
}








/****************************************************************************
* ��������ProcessNVBitMap()
* ��  �ܣ�������flash�е�����ת���ɱ�׼λͼ��ʽ
*
* ˵  ����unsigned int TempBufferNV ����Ԥ����ʼ��ַ
		  unsigned int NVmapStarAddr NVλͼ��׼��ʽ�����ʼ��ַ
		  unsigned int NVmapWide λͼ����NVmapWide * 8
		  unsigned int NVmaphigh λͼ�߶�NVmaphigh * 8


****************************************************************************/
void ProcessNVBitMap(unsigned int TempBufferNV,unsigned int NVmapStarAddr,unsigned int NVmapWide,unsigned int NVmaphigh,unsigned short * Data_Temp_Buffer)
{
	unsigned int Byte_Src;
	unsigned int Byte_Process1;
	unsigned int Byte_Process2;
	unsigned int Byte_Process3;
	unsigned int Byte_Process4;
	unsigned int Byte_Process5;
	unsigned int Byte_Process6;
	unsigned int Byte_Process7;
	unsigned int Byte_Process8;
	unsigned int Byte_Process9;
	unsigned int Byte_Process10;
	unsigned int Byte_Process11;
	unsigned int Byte_Process12;
	unsigned int Byte_Process13;
	unsigned int Byte_Process14;
	unsigned int Byte_Process15;
	unsigned int Byte_Process16;

	unsigned int m_TempNVAddr;

	unsigned int i,m_SAVENVAddr,counter;

	unsigned short m_NVprohig,m_NVhigh,m_NVwide,m_SaveSpaceCount;
	unsigned short m_shortcount,m_NVHLen,m_Space,m_NVcount;
	unsigned short *p_ListNVMap,*p_ListNV_TEMP;//NVMAP����ָ��
	m_NVwide = NVmapWide * 8;//ͼ�ε�ʵ�ʿ��� ���ص�

	m_NVHLen = NVmapWide >> 1;
	m_NVHLen += NVmapWide & 1;

	m_NVprohig = NVmaphigh;//ͼ�εĸ߶�  ���ֽ���

	m_NVhigh = m_NVprohig >> 1;//ͼ�εĸ߶� ������
	m_NVhigh += m_NVprohig & 1;//�õ����ݴ�����䳤��  ����һ���� ����һ������

	m_SAVENVAddr = NVmapStarAddr;

	p_ListNVMap = Data_Temp_Buffer;
	p_ListNV_TEMP = Data_Temp_Buffer;
	m_NVcount = 0;

	*p_ListNVMap++ = NVmapWide;//ͼ�ο��Ȱ��ֽ�
	*p_ListNVMap++ = NVmaphigh;//ͼ�θ߶Ȱ��ֽ�

	PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog ��װ�ؿ��Ź���ʱ��
	m_SaveSpaceCount = 2;
//Table of Contents

	while(m_NVprohig > 0)
	{
		m_TempNVAddr = TempBufferNV + m_NVcount;//�õ����ݵ���ʼ��ַ

		m_NVcount += 2;//ָ���¸��ֵ�ַ

		m_shortcount = 0;
		m_Space = 0;

		Byte_Process1 = 0;
		Byte_Process2 = 0;
		Byte_Process3 = 0;
		Byte_Process4 = 0;
		Byte_Process5 = 0;
		Byte_Process6 = 0;
		Byte_Process7 = 0;
		Byte_Process8 = 0;
		Byte_Process9 = 0;
		Byte_Process10 = 0;
		Byte_Process11 = 0;
		Byte_Process12 = 0;
		Byte_Process13 = 0;
		Byte_Process14 = 0;
		Byte_Process15 = 0;
		Byte_Process16 = 0;

		for(i=0;i<m_NVwide;i++)
		{
			AT91F_DataFlashADDRRead(m_TempNVAddr,1,Buffer_Dataflash);//�õ�����
			Byte_Src = Buffer_Dataflash[0];
//8888888888888888
//		*AT91C_US1_THR = Byte_Src >> 8;
//		AT91F_WDTRestart(pWDTC) ;
//		for(counter=0;counter<0xfff;counter++);
//		*AT91C_US1_THR = Byte_Src;
//		AT91F_WDTRestart(pWDTC) ;
//		for(counter=0;counter<0xfff;counter++);
//8888888888888888

			Byte_Process1  = (Byte_Process1<<1)|((Byte_Src>>15) & 0x1);
			Byte_Process2  = (Byte_Process2<<1)|((Byte_Src>>14) & 0x1);
			Byte_Process3  = (Byte_Process3<<1)|((Byte_Src>>13) & 0x1);
			Byte_Process4  = (Byte_Process4<<1)|((Byte_Src>>12) & 0x1);
			Byte_Process5  = (Byte_Process5<<1)|((Byte_Src>>11) & 0x1);
			Byte_Process6  = (Byte_Process6<<1)|((Byte_Src>>10) & 0x1);
			Byte_Process7  = (Byte_Process7<<1)|((Byte_Src>>9) & 0x1);
			Byte_Process8  = (Byte_Process8<<1)|((Byte_Src>>8) & 0x1);
			if(m_NVprohig > 1)
			{
				Byte_Process9  = (Byte_Process9<<1)|((Byte_Src>>7) & 0x1);
				Byte_Process10 = (Byte_Process10<<1)|((Byte_Src>>6) & 0x1);
				Byte_Process11 = (Byte_Process11<<1)|((Byte_Src>>5) & 0x1);
				Byte_Process12 = (Byte_Process12<<1)|((Byte_Src>>4) & 0x1);
				Byte_Process13 = (Byte_Process13<<1)|((Byte_Src>>3) & 0x1);
				Byte_Process14 = (Byte_Process14<<1)|((Byte_Src>>2) & 0x1);
				Byte_Process15 = (Byte_Process15<<1)|((Byte_Src>>1) & 0x1);
				Byte_Process16 = (Byte_Process16<<1)|((Byte_Src) & 0x1);
			}
			m_shortcount++;
			if(m_shortcount == 32)
			{
				m_shortcount = 0;

				*(p_ListNVMap + m_Space) = Byte_Process1 >> 16;
				*(p_ListNVMap + m_Space+1) = Byte_Process1 ;

				*(p_ListNVMap + m_NVHLen + m_Space) = Byte_Process2 >> 16;
				*(p_ListNVMap + m_NVHLen + m_Space+1) = Byte_Process2;

				*(p_ListNVMap + m_NVHLen*2 + m_Space) = Byte_Process3 >> 16;
				*(p_ListNVMap + m_NVHLen*2 + m_Space+1) = Byte_Process3;

				*(p_ListNVMap + m_NVHLen*3 + m_Space) = Byte_Process4 >> 16;
				*(p_ListNVMap + m_NVHLen*3 + m_Space+1) = Byte_Process4;

				*(p_ListNVMap + m_NVHLen*4 + m_Space) = Byte_Process5 >> 16;
				*(p_ListNVMap + m_NVHLen*4 + m_Space+1) = Byte_Process5;

				*(p_ListNVMap + m_NVHLen*5 + m_Space) = Byte_Process6 >> 16;
				*(p_ListNVMap + m_NVHLen*5 + m_Space+1) = Byte_Process6;

				*(p_ListNVMap + m_NVHLen*6 + m_Space) = Byte_Process7 >> 16;
				*(p_ListNVMap + m_NVHLen*6 + m_Space+1) = Byte_Process7;

				*(p_ListNVMap + m_NVHLen*7 + m_Space) = Byte_Process8 >> 16;
				*(p_ListNVMap + m_NVHLen*7 + m_Space+1) = Byte_Process8;
				if(m_NVprohig > 1)
				{
					*(p_ListNVMap + m_NVHLen*8 + m_Space) = Byte_Process9 >> 16;
					*(p_ListNVMap + m_NVHLen*8 + m_Space+1) = Byte_Process9;

					*(p_ListNVMap + m_NVHLen*9 + m_Space) = Byte_Process10 >> 16;
					*(p_ListNVMap + m_NVHLen*9 + m_Space+1) = Byte_Process10;

					*(p_ListNVMap + m_NVHLen*10 + m_Space) = Byte_Process11 >> 16;
					*(p_ListNVMap + m_NVHLen*10 + m_Space+1) = Byte_Process11;

					*(p_ListNVMap + m_NVHLen*11 + m_Space) = Byte_Process12 >> 16;
					*(p_ListNVMap + m_NVHLen*11 + m_Space+1) = Byte_Process12;

					*(p_ListNVMap + m_NVHLen*12 + m_Space) = Byte_Process13 >> 16;
					*(p_ListNVMap + m_NVHLen*12 + m_Space+1) = Byte_Process13;

					*(p_ListNVMap + m_NVHLen*13 + m_Space) = Byte_Process14 >> 16;
					*(p_ListNVMap + m_NVHLen*13 + m_Space+1) = Byte_Process14;

					*(p_ListNVMap + m_NVHLen*14 + m_Space) = Byte_Process15 >> 16;
					*(p_ListNVMap + m_NVHLen*14 + m_Space+1) = Byte_Process15;

					*(p_ListNVMap + m_NVHLen*15 + m_Space) = Byte_Process16 >> 16;
					*(p_ListNVMap + m_NVHLen*15 + m_Space+1) = Byte_Process16;
				}
				m_Space += 2;

				Byte_Process1 = 0;
				Byte_Process2 = 0;
				Byte_Process3 = 0;
				Byte_Process4 = 0;
				Byte_Process5 = 0;
				Byte_Process6 = 0;
				Byte_Process7 = 0;
				Byte_Process8 = 0;
				Byte_Process9 = 0;
				Byte_Process10 = 0;
				Byte_Process11 = 0;
				Byte_Process12 = 0;
				Byte_Process13 = 0;
				Byte_Process14 = 0;
				Byte_Process15 = 0;
				Byte_Process16 = 0;
			}
			m_TempNVAddr += m_NVhigh * 2;//��ƫ����
		}//for
		if(m_shortcount > 16)
		{
			m_shortcount = 0;

			*(p_ListNVMap + m_Space) = Byte_Process1 >> 8;
			*(p_ListNVMap + m_Space+1) = Byte_Process1 & 0xff ;

			*(p_ListNVMap + m_NVHLen + m_Space) = Byte_Process2 >> 8;
			*(p_ListNVMap + m_NVHLen + m_Space+1) = Byte_Process2 & 0xff ;

			*(p_ListNVMap + m_NVHLen*2 + m_Space) = Byte_Process3 >> 8;
			*(p_ListNVMap + m_NVHLen*2 + m_Space+1) = Byte_Process3 & 0xff ;

			*(p_ListNVMap + m_NVHLen*3 + m_Space) = Byte_Process4 >> 8;
			*(p_ListNVMap + m_NVHLen*3 + m_Space+1) = Byte_Process4 & 0xff ;

			*(p_ListNVMap + m_NVHLen*4 + m_Space) = Byte_Process5 >> 8;
			*(p_ListNVMap + m_NVHLen*4 + m_Space+1) = Byte_Process5 & 0xff ;

			*(p_ListNVMap + m_NVHLen*5 + m_Space) = Byte_Process6 >> 8;
			*(p_ListNVMap + m_NVHLen*5 + m_Space+1) = Byte_Process6 & 0xff ;

			*(p_ListNVMap + m_NVHLen*6 + m_Space) = Byte_Process7 >> 8;
			*(p_ListNVMap + m_NVHLen*6 + m_Space+1) = Byte_Process7 & 0xff ;

			*(p_ListNVMap + m_NVHLen*7 + m_Space) = Byte_Process8 >> 8;
			*(p_ListNVMap + m_NVHLen*7 + m_Space+1) = Byte_Process8 & 0xff ;
			if(m_NVprohig > 1)
			{
				*(p_ListNVMap + m_NVHLen*8 + m_Space) = Byte_Process9 >> 8;
				*(p_ListNVMap + m_NVHLen*8 + m_Space+1) = Byte_Process9 & 0xff ;

				*(p_ListNVMap + m_NVHLen*9 + m_Space) = Byte_Process10 >> 8;
				*(p_ListNVMap + m_NVHLen*9 + m_Space+1) = Byte_Process10 & 0xff ;

				*(p_ListNVMap + m_NVHLen*10 + m_Space) = Byte_Process11 >> 8;
				*(p_ListNVMap + m_NVHLen*10 + m_Space+1) = Byte_Process11 & 0xff ;

				*(p_ListNVMap + m_NVHLen*11 + m_Space) = Byte_Process12 >> 8;
				*(p_ListNVMap + m_NVHLen*11 + m_Space+1) = Byte_Process12 & 0xff ;

				*(p_ListNVMap + m_NVHLen*12 + m_Space) = Byte_Process13 >> 8;
				*(p_ListNVMap + m_NVHLen*12 + m_Space+1) = Byte_Process13 & 0xff ;

				*(p_ListNVMap + m_NVHLen*13 + m_Space) = Byte_Process14 >> 8;
				*(p_ListNVMap + m_NVHLen*13 + m_Space+1) = Byte_Process14 & 0xff ;

				*(p_ListNVMap + m_NVHLen*14 + m_Space) = Byte_Process15 >> 8;
				*(p_ListNVMap + m_NVHLen*14 + m_Space+1) = Byte_Process15 & 0xff ;

				*(p_ListNVMap + m_NVHLen*15 + m_Space) = Byte_Process16 >> 8;
				*(p_ListNVMap + m_NVHLen*15 + m_Space+1) = Byte_Process16 & 0xff ;
			}

		}
		if(m_shortcount > 0)
		{
			m_shortcount = 0;

			*(p_ListNVMap + m_Space) = Byte_Process1;

			*(p_ListNVMap + m_NVHLen + m_Space) = Byte_Process2;

			*(p_ListNVMap + m_NVHLen*2 + m_Space) = Byte_Process3;

			*(p_ListNVMap + m_NVHLen*3 + m_Space) = Byte_Process4;

			*(p_ListNVMap + m_NVHLen*4 + m_Space) = Byte_Process5;

			*(p_ListNVMap + m_NVHLen*5 + m_Space) = Byte_Process6;

			*(p_ListNVMap + m_NVHLen*6 + m_Space) = Byte_Process7;

			*(p_ListNVMap + m_NVHLen*7 + m_Space) = Byte_Process8;

			if(m_NVprohig > 1)
			{
				*(p_ListNVMap + m_NVHLen*8 + m_Space) = Byte_Process9;

				*(p_ListNVMap + m_NVHLen*9 + m_Space) = Byte_Process10;

				*(p_ListNVMap + m_NVHLen*10 + m_Space) = Byte_Process11;

				*(p_ListNVMap + m_NVHLen*11 + m_Space) = Byte_Process12;

				*(p_ListNVMap + m_NVHLen*12 + m_Space) = Byte_Process13;

				*(p_ListNVMap + m_NVHLen*13 + m_Space) = Byte_Process14;

				*(p_ListNVMap + m_NVHLen*14 + m_Space) = Byte_Process15;

				*(p_ListNVMap + m_NVHLen*15 + m_Space) = Byte_Process16;
			}

		}
		//**********************************************************************
		//ȡ��һ���� ���ݴ���flash
		//m_NVHLen һ����ռ�ֽ���  ���� m_NVprohig �жϸ߶�
		if(m_NVprohig > 1)
		{
			counter = m_NVHLen * 16;
		}
		else
		{
			counter = m_NVHLen * 8;
		}
		counter += m_SaveSpaceCount;
		m_SaveSpaceCount = 0;
		p_ListNV_TEMP = Data_Temp_Buffer;
		if(counter > 256)
		{
			p_ListNVMap = Data_Temp_Buffer;
			while(counter > 256)
			{
				PRINTER_PDL.SYS._LED_Stauts_Trig();

				AT91F_DataFlashPageWrite (m_SAVENVAddr,p_ListNVMap);
				//for(i=0;i<0x9E00;i++);//�ڵ���0x9E00��ʱԼ����50ms
				p_ListNVMap += 256;
				counter -= 256;
				m_SAVENVAddr += 512;
			}
			m_SaveSpaceCount = counter;
			while(counter > 0)
			{
				*p_ListNV_TEMP++ = *p_ListNVMap++;
				counter--;
			}
			p_ListNVMap = p_ListNV_TEMP;
		}
		else
		{
			m_SaveSpaceCount = counter;
			p_ListNVMap = Data_Temp_Buffer + counter;
		}

		//--------------------------
		if(m_NVprohig > 1)
		{
			m_NVprohig -= 1;
		}
		m_NVprohig -= 1;
		PRINTER_PDL.SYS._WDG_ReloadCounter();  // reload the watchdog ��װ�ؿ��Ź���ʱ��
	}
	if(m_SaveSpaceCount > 0)
	{

		PRINTER_PDL.SYS._LED_Stauts_Trig();
		p_ListNVMap = Data_Temp_Buffer;
		AT91F_DataFlashPageWrite (m_SAVENVAddr,p_ListNVMap);
		//for(i=0;i<0x9E00;i++);//�ڵ���0x9E00��ʱԼ����50ms
		m_SAVENVAddr += 512;
	}
	g_MAP_ADDR_G = m_SAVENVAddr;
}



















