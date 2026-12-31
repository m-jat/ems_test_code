#include "PDL.h"
#include "LabelPro.h"
#include "flash.h"
#include "ParseESC.h"
#include <stdio.h>
#include <string.h>
#include "LED_Status.h"
#include "macros.h"
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Include the guided test API only when its release guard is active.
 * 2. Keep normal builds free of the guided module dependency.
 * 3. Share one API across startup, tick and parser integration.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
#include "ems_test_code.h"
extern uint8_t EMS_ReadPrintByte(uint8_t *l_byte);
#endif
#include "system.h"


//������ʱ���򣬲��Ǿ�ȷ����ʱ
#define U8	unsigned  char
#define U16	unsigned  short
#define U32	unsigned  int
#define CR_OPTER_Set             ((unsigned int)0x00000020)
#define CR_STRT_Set              ((unsigned int)0x00000040)
#define CR_OPTER_Reset           ((unsigned int)0x00001FDF)
#define CR_OPTPG_Set             ((unsigned int)0x00000010)
#define CR_OPTPG_Reset           ((unsigned int)0x00001FEF)
#define RDP_Key                  ((unsigned short)0x00A5)
#define FLASH_KEY1               ((unsigned int)0x45670123)
#define FLASH_KEY2               ((unsigned int)0xCDEF89AB)

//*****************************************************************************
extern _PDL		PRINTER_PDL;
//extern void  MyPrintf(char *format, ...);
//***************���������**************************************************************

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Exclude production receipt identifiers.
 * 2. Retain compile date and time for configuration.
 * 3. Keep the original serial text in normal firmware.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
const char SelfTestSerial[]={"SN:32F06430081605\r"};
#ifdef PRINTER_PROTOCOL
const char SelfTestD_1[]={"Interface:serial\rProtocol1\r"};
const char SelfTestD_P[]={"Interface:Parallel\rProtocol1\r"};
#endif
#ifndef PRINTER_PROTOCOL
const char SelfTestD_1[]={"Interface:serial333\r"};
const char SelfTestD_P[]={"Interface:Parallel\r"};
#endif


#ifdef PRINTER_MODEL
const char Model_Arry[]={"Model:serial\r"};
#endif


#endif
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Use a stable guided configuration tag so rebuilds retain the image checksum.
 * 2. Keep production and vendor timestamps unchanged.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
const char CompileDate[] = "SR588 EMS";
const char CompileTime[] = " V1.0";
#else
const char CompileDate[] = __DATE__;
const char CompileTime[] = __TIME__;
#endif


/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Exclude diagnostic strings and sample commands.
 * 2. Preserve the shared font tables.
 * 3. Keep all production self-test constants intact.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
const char SelfTestD_150[]={"serial Baud:150"};
const char SelfTestD_300[]={"serial Baud:300"};
const char SelfTestD_600[]={"serial Baud:600"};
const char SelfTestD_1200[]={"serial Baud:1200"};
const char SelfTestD_2400[]={"serial Baud:2400"};
const char SelfTestD_4800[]={"serial Baud:4800"};
const char SelfTestD_9600[]={"serial Baud:9600"};
const char SelfTestD_19200[]={"serial Baud:19200"};
const char SelfTestD_38400[]={"serial Baud:38400"};
const char SelfTestD_57600[]={"serial Baud:57600"};
const char SelfTestD_115200[]={"serial Baud:115200"};
const char SelfTestD_230400[]={"serial Baud:230400"};
const char Setenergy[]={"energy consumption:"};
const char Setresort[]={"Restore default Settings\r"};

//8 ��У��
const char SelfTestD_8N1[]={",N,8,1\r"};
//8 ��У��
const char SelfTestD_8O1[]={",O,8,1\r"};
//8 żУ��
const char SelfTestD_8E1[]={",E,8,1\r"};
//7 żУ��
const char SelfTestD_7E1[]={",E,7,1\r"};

const char Self_Reverse[]={"Reverse printing\r"};
const char Self_Forward[]={"Forward printing\r"};

const char SelfTestD_Ctrl[]={"flow ctrl:hardware\r"};
const char SelfTestD_XFCtrl[]={"flow ctrl:Xon-Xoff\r"};

const char SelfTestD_2[]={"Installed Fonts:\r\
0:ANK 6X8\r\
1:SYSTEM 9X17\r\
2:SYSTEM 12X24\r\
"};
const char SelfTestD_2_1[]={"Installed Fonts:\r\
0:ANK 6X8\r\
1:SYSTEM 8X16\r\
"};



const char GB2312_24x24[]={"GB2312_24x24"};
const char GB18030_24x24[]={"GB18030_24x24"};
const char GB2312_16x16[]={"GB2312_16x16"};

#ifdef VALIDATION_TEST_CODE_CR1 //Release 1 (V1.33) to Verification & Validation (21 Jan 2026)
const U8 QRTest_S[]={
	0x1D,0x57,0x04,0x1B,0x61,0x01,
	0x1D,0x6B,0x20,0x06,0x01,'h','t','t','p','s',':','/','/','w','w','w','.','p','o','s','i','f','l','o','w','.','i','n',0x00,0xFF,
};
#else
const U8 QRTest_S[]={
	0x1D,0x57,0x04,0x1B,0x61,0x01,
	0x1D,0x6B,0x20,0x06,0x01,'h','t','t','p','s',':','w','w','w','.','s','h','r','e','y','a','n','s','p','o','s','.','i','n',0x00,0xFF,
};
#endif

const unsigned char  Barcodetest_S[]={0x1D,0x6B,0x49,14,0x7B,0x41,'4','0','0','0','-','8','5','0','-','8','8','0',0x0D,0x0};
	
	
	
#ifdef VALIDATION_TEST_CODE_CR1	   //Release 1 (V1.33) to Verification & Validation (21 Jan 2026)
	const U8 SelfTest_COM[]={"\
	\r\
	\r\
	Posiflow Selftest Finished!\r\r"};
#else	
	const U8 SelfTest_COM[]={"\
	\r\
	\r\
	\r\
	Selftest Finished!\r\r\r"};
#endif





#endif
const U32 CHAR_6X8_1[]={
		0x00000000,0x00000000,0x0000FA00,0x00000000,0x00E000E0,0x00000000,0x28FE28FE,0x28000000,0x2454FE54,0x48000000,0xC4C81026,0x46000000,0x6C926A04,0x0A000000,0x0020C080,0x00000000,
		0x38448200,0x00000000,0x00008244,0x38000000,0x4428FE28,0x44000000,0x1010FE10,0x10000000,0x00020C08,0x00000000,0x10101010,0x10000000,0x00000606,0x00000000,0x04081020,0x40000000,
		0x7C828282,0x7C000000,0x0042FE02,0x00000000,0x468A9292,0x62000000,0x848292B2,0xCC000000,0x182848FE,0x08000000,0xE4A2A2A2,0x9C000000,0x3C529292,0x8C000000,0x808E90A0,0xC0000000,
		0x6C929292,0x6C000000,0x62929294,0x78000000,0x00006C6C,0x00000000,0x00026C6C,0x00000000,0x10284482,0x00000000,0x28282828,0x28000000,0x00824428,0x10000000,0x40809AA0,0x40000000,
		0x7C82BAAA,0x7A000000,0x3E488848,0x3E000000,0xFE929292,0x6C000000,0x7C828282,0x44000000,0xFE828282,0x7C000000,0xFE929292,0x82000000,0xFE909090,0x80000000,0x7C828A8A,0x4E000000,
		0xFE101010,0xFE000000,0x0082FE82,0x00000000,0x040282FC,0x80000000,0xFE102844,0x82000000,0xFE020202,0x02000000,0xFE403040,0xFE000000,0xFE201008,0xFE000000,0x7C828282,0x7C000000,
		0xFE909090,0x60000000,0x7C828A84,0x7A000000,0xFE909894,0x62000000,0x64929292,0x4C000000,0x8080FE80,0x80000000,0xFC020202,0xFC000000,0xF8040204,0xF8000000,0xFE041804,0xFE000000,
		0xC6281028,0xC6000000,0xC0201E20,0xC0000000,0x868A92A2,0xC2000000,0xFEFE8282,0x00000000,0x40201008,0x04000000,0x008282FE,0xFE000000,0x2040FE40,0x20000000,0x10385410,0x10000000,
		0x00804020,0x00000000,0x242A2A1C,0x02000000,0xFE142222,0x1C000000,0x1C222222,0x10000000,0x1C222214,0xFE000000,0x1C2A2A2A,0x10000000,0x107E9090,0x40000000,0x19252525,0x1E000000,
		0xFE102020,0x1E000000,0x00009E00,0x00000000,0x01119E00,0x00000000,0xFE081422,0x02000000,0x0082FE02,0x00000000,0x1E201E20,0x1E000000,0x201E2020,0x1E000000,0x1C222222,0x1C000000,
		0x3F242424,0x18000000,0x18242424,0x3F000000,0x201E2020,0x10000000,0x122A2A2A,0x24000000,0x20FC2222,0x04000000,0x3C02023C,0x02000000,0x38040204,0x38000000,0x3C023C02,0x3C000000,
		0x22140814,0x22000000,0x39050509,0x3E000000,0x22262A32,0x22000000,0x106C8200,0x00000000,0x0000EE00,0x00000000,0x0000826C,0x10000000,0x10201008,0x10000000,0xAA54AA54,0xAA000000,
		0x7C828282,0x7C000000,0x10101010,0x10000000,0x04444444,0x04000000,0x82929292,0x82000000,0xFEFA82FA,0xFE000000,0xA2FEA2BE,0x82000000,0x222CE02C,0x22000000,0x20FE2222,0x24000000,
		0x02FC00FC,0x02000000,0x22FC203E,0x02000000,0x2020FE20,0x20000000,0x22BCA0BE,0x22000000,0x245CD47E,0x54000000,0x02FCA8AA,0xFE000000,0x007C5454,0x7C000000,0x94543E54,0x94000000,
		0x167E9292,0x44000000,0x0059A59A,0x00000000,0x0804FE04,0x08000000,0x10105438,0x10000000,0x20408040,0x20000000,0x2222FA22,0x22000000,0x10105410,0x10000000,0x30483048,0x30000000,
		0x24442414,0x24000000,0x08000800,0x08000000,0x0E11110E,0x00000000,0x70888870,0x00000000,0x004898A8,0x48000000,0x009088A8,0xD0000000,0x00091315,0x09000000,0x00121115,0x1A000000,
		0x0C120A04,0x3A000000,0x1F245252,0x2C000000,0x3040201E,0x60000000,0x4CB29292,0x4C000000,0x2C525242,0x24000000,0x008472CA,0x84000000,0x403C4040,0x3F000000,0x7C929292,0x7C000000,
		0x427C403C,0x02000000,0x7E100870,0x08000000,0x403E0408,0x70000000,0x3A464046,0x3A000000,0xA9555545,0x42000000,0x427C407C,0x82000000,0x023C4848,0x30000000,0x1C222222,0x5C000000,
		0x10203C22,0x24000000,0x30493E48,0x30000000,0x30087F08,0x30000000,0x3C421C42,0x3C000000,0xFE808080,0xC0000000,0x040C1424,0x7C000000,0x80FE80FE,0x80000000,0xC6AA9282,0xC6000000,
		0xF00AFE0A,0xF0000000,0x7A8E808E,0x7A000000,0xC6BA92BA,0xC6000000,0x7CBA92BA,0x7C000000,0x3E408040,0x3E000000,0x3844FE44,0x38000000,0x40827E82,0x40000000,0x040C1424,0x44000000,
		0xFF818181,0x81810000,0x81818181,0x81810000,0xFF818181,0x81FF0000,0x81818181,0x81FF0000,0x80808080,0x80800000,0x01010101,0x01010000,0xFF000000,0x00000000,0x00000000,0x00FF0000,
		0x01060810,0x60800000,0x80601008,0x06010000,0xFF808080,0x80800000,0xFF010101,0x01010000,0x01010101,0x01FF0000,0x80808080,0x80FF0000,0x81661818,0x66810000,0xC3E77E7E,0xE7C30000,
		0xFFFFC3C3,0xC3C30000,0xC3C3C3C3,0xC3C30000,0xFFFFC3C3,0xFFFF0000,0xC3C3C3C3,0xFFFF0000,0xC0C0C0C0,0xC0C00000,0x03030303,0x03030000,0xFFFF0000,0x00000000,0x00000000,0xFFFF0000,
		0x03071E78,0xE0C00000,0xC0E0781E,0x07030000,0xFFFFC0C0,0xC0C00000,0xFFFF0303,0x03030000,0x03030303,0xFFFF0000,0xC0C0C0C0,0xFFFF0000,0x18181818,0x18180000,0x0000FFFF,0x00000000,
		0x1818F8F8,0x00000000,0x18181F1F,0x00000000,0x00001F1F,0x18180000,0x0000F8F8,0x18180000,0x1818F8F8,0x18180000,0x18181F1F,0x18180000,0x0000FFFF,0x18180000,0x1818FFFF,0x00000000,
		0x1F1F1818,0xF8F80000,0xF8F81818,0x1F1F0000,0x18181C0E,0x07030000,0x03070E1C,0x18180000,0x18183870,0xE0C00000,0xC0E07038,0x18180000,0x18183C7E,0xE7C30000,0xC3E77E3C,0x18180000,
		0xF0F0F000,0x00000000,0x0F0F0F00,0x00000000,0x0000000F,0x0F0F0000,0x000000F0,0xF0F00000,0xF0F0F0F0,0xF0F00000,0x0F0F0F0F,0x0F0F0000,0xFFFFFF00,0x00000000,0x000000FF,0xFFFF0000,
		0x0F0F0FF0,0xF0F00000,0xF0F0F00F,0x0F0F0000,0xFFFFFFF0,0xF0F00000,0xFFFFFF0F,0x0F0F0000,0x0F0F0FFF,0xFFFF0000,0xF0F0F0FF,0xFFFF0000,0xFFFFFFFF,0xFFFF0000,0x1818FFFF,0x18180000,
		};
const U32 CHAR_6X8_2[]={
		0xBEAAEAAA,0xBE000000,0x50507E90,0x10000000,0x82FCA0A2,0xBE000000,0x82FE82FE,0x82000000,0xE0BC4242,0x24000000,0xE0A07E50,0x50000000,0x202000F8,0x00000000,0x3050F810,0x00000000,
		0x060A121F,0x02000000,0xE8103256,0x8A000000,0xE810226A,0xBE000000,0xE81C347E,0x84000000,0x80E08000,0x00000000,0x44281028,0x44000000,0x04080402,0xFC000000,0x0202FE02,0x02000000,
		0x0638C638,0xC0000000,0x00FE00FE,0x00000000,0xFC020202,0xFC000000,0x7E808080,0x7E000000,0x7C92FE92,0x7C000000,0x38444444,0x44000000,0x44444444,0x38000000,0x38549292,0x00000000,
		0x3854FE54,0x00000000,0xE0382438,0xE0000000,0x30282428,0x30000000,0x58545454,0x38000000,0x00027C80,0x00000000,0x003A6CB8,0x00000000,0x24247E24,0x18000000,0xC0000C00,0xC0000000,
		0x0C00C000,0x0C000000,0x54545454,0x54000000,0xD4345494,0xD4000000,0x30501014,0x18000000,0x282C3868,0x28000000,0x18241824,0x24000000,0x08142A44,0x82000000,0x82442A14,0x08000000,
		0x1028FE44,0x00000000,0x0044FE28,0x10000000,0x2046FA46,0x20000000,0x08C8BEC8,0x08000000,0x4444FE44,0x44000000,0x4040FE40,0x40000000,0xC2CC3646,0x86000000,0xC6000000,0xC6000000,
		0x54285428,0x54000000,0xB4484848,0xB4000000,0x7C820000,0x00000000,0x00000082,0x7C000000,0x102854AA,0x44000000,0x44AA5428,0x10000000,0xFE82BEA0,0xE0000000,0x0E0AFA82,0xFE000000,
		0xFE82BAC6,0x00000000,0x00C6BA82,0xFE000000,0x80402040,0x80000000,0x00400040,0x00000000,0x38448244,0x38000000,0x387C1E7C,0x38000000,0x387CFE7C,0x38000000,0x3852FE52,0x38000000,
		0x387AE67A,0x38000000,0x8082BC90,0xE0000000,0x08103E40,0x80000000,0x7040C244,0x78000000,0x42427C42,0x42000000,0x444850FE,0x40000000,0x42FC4042,0x7C000000,0x50F05854,0x52000000,
		0x30C0427C,0x00000000,0x30C0427C,0x40000000,0x42424242,0x7E000000,0x40F244F8,0x40000000,0xA2520408,0x10000000,0x42444854,0x62000000,0x40FC4252,0x62000000,0x60120204,0x78000000,
		0x10E2524C,0x78000000,0x50527C90,0x10000000,0x70007204,0x78000000,0x20A2BCA0,0x20000000,0x00FE1008,0x00000000,0x4244F840,0x40000000,0x02424242,0x02000000,0x42544854,0x60000000,
		0x4448DE68,0x44000000,0x00020CF0,0x00000000,0x0438007C,0x02000000,0x04FC1262,0x0E000000,0x40424244,0x78000000,0x20402010,0x08000000,0x4C40FE40,0x4C000000,0x4048444A,0x70000000,
		0xA8542A00,0x00000000,0x1C244404,0x0E000000,0x02140814,0x60000000,0x507C5252,0x52000000,0x20FE2028,0x30000000,0x0242427E,0x02000000,0x52525252,0x7E000000,0x20A0A2A4,0x38000000,
		0x00F00204,0xF8000000,0x3E007E02,0x1C000000,0x7E020408,0x10000000,0x7E424242,0x7E000000,0x70404244,0x78000000,0x087848FE,0x48000000,0x02425E52,0x62000000,0xA2A2A4A8,0xF0000000,
		0x42220408,0x10000000,0x20222C28,0x30000000,0x18103212,0x1C000000,0x12121E12,0x12000000,0x1214183E,0x10000000,0x103E1014,0x18000000,0x0212121E,0x02000000,0x2A2A2A3E,0x00000000,
		0x18021204,0x18000000,0x40209040,0x20000000,0x40A0A040,0x00000000,0xFE92928C,0xC0000000,0x8EF48484,0xFE000000,0x7ED252D2,0x44000000,0xC638FE38,0xC6000000,0xCC829292,0x6C000000,
		0x7E041820,0x7E000000,0x3E844890,0x3E000000,0x82FC80FE,0x82000000,0x84FC04FC,0x86000000,0xF0080810,0xFE000000,0xFC04FC04,0xFC000000,0xFC04FC04,0xFE000000,0x80FE1212,0x0C000000,
		0xFE12120C,0xFE000000,0xC48292D6,0x7C000000,0xFE107C82,0x7C000000,0x62949890,0xFE000000,0x3C525252,0x8C000000,0x50AAAAAA,0x14000000,0x1CAA6A2A,0x18000000,0x38467CC4,0x38000000,
		0x18263C64,0x18000000,0x708A8A8C,0x50000000,0xBC0202BC,0x02000000,0x1C2A6AAA,0x10000000,0x44AAAA9C,0x42000000,0x04AA2A9C,0x02000000,0x04AA6A1C,0x02000000,0x042AAA1C,0x02000000,
		0x304A4A4C,0x20000000,0x5CAAAAAA,0x58000000,0x1CAA2AAA,0x18000000,0x1C2AAA2A,0x18000000,0xA23E8200,0x00000000,0x40929E82,0x40000000,0x925E0200,0x00000000,0x0E942494,0x0E000000,
		0x0E54A454,0x0E000000,0x3E2A6AAA,0x22000000,0x2C2A3C2A,0x1A000000,0x3E50FE92,0x92000000,0x4C92924C,0x00000000,0x9C22229C,0x00000000,0x1CA2621C,0x00000000,0x5C82825C,0x02000000,
		0x3C82423C,0x02000000,0x20920C90,0x20000000,0x1CA222A2,0x1C000000,0x3C820282,0x3C000000,0x18247E24,0x24000000,0xFEA0E81E,0x0A000000,0x127E9080,0x40000000,0x042A6A9C,0x02000000,
		0x00125E82,0x00000000,0x1C22629C,0x00000000,0x3C42823C,0x02000000,0x409E905E,0x80000000,0x5E888442,0x9E000000,0x12AAAA72,0x0A000000,0x728A8A72,0x00000000,0x0C12A202,0x04000000,
		0x3A4A8C88,0x50000000,0x0C32820C,0xB2000000,0x0C1A6AAA,0x14000000,0x044AAAAC,0x52000000,0x040AAA2C,0x92000000,0x040AAA6C,0x12000000,0x040A2A2C,0x92000000,0x1A2A4C48,0x20000000,
		0x0C5AAAAA,0x50000000,0x0C1AAA2A,0x90000000,0x0C1AAA6A,0x10000000,0x0222AE32,0x80000000,0x02569A80,0x40000000,0x02965A00,0x00000000,0x06089828,0x9E000000,0x060858A8,0x5E000000,
		0x061A2A6A,0xA0000000,0x042A3E2A,0x10000000,0x0E305EF2,0x82000000,0x044A9294,0x48000000,0x0C12A224,0x98000000,0x0C12A264,0x18000000,0x0C52828E,0x52000000,0x0C32824E,0x32000000,
		0x328C0810,0xA0000000,0x0C12A224,0x98000000,0x0C32820C,0xB0000000,0x0C162C74,0x20000000,0x1E68AEBA,0xE8000000,0x121E7090,0xC0000000,0x042A6AAE,0x1A000000,0x02165A80,0x00000000,
		0x0C122264,0x98000000,0x0C32024E,0xB2000000,0x528C9052,0x8C000000,0x46988846,0x9C000000,0x122AAABA,0x6A000000,0x324A8A92,0x62000000,0x0C122282,0x04000000,0x1C202020,0x1C000000,
		};



const unsigned char chInvTable16[] = { 0x00, 0x08, 0x04, 0x0C,
    0x02, 0x0A, 0x06, 0x0E,
    0x01, 0x09, 0x05, 0x0D,
    0x03, 0x0B, 0x07, 0x0F };
const U32 DiV_config[9]={0,65536,32768,21846,16384,13108,10923,9363,8192};
const U32 Config_zoom[128]={
							0x00000000,0x00000001,0x00000002,0x00000003,0x00000004,0x00000005,0x00000006,0x00000007,0x00000008,0x00000009,0x0000000A,0x0000000B,0x0000000C,0x0000000D,0x0000000E,0x0000000F,
							0x00000000,0x00000003,0x0000000C,0x0000000F,0x00000030,0x00000033,0x0000003C,0x0000003F,0x000000C0,0x000000C3,0x000000CC,0x000000CF,0x000000F0,0x000000F3,0x000000FC,0x000000FF,
							0x00000000,0x00000007,0x00000038,0x0000003F,0x000001C0,0x000001C7,0x000001F8,0x000001FF,0x00000E00,0x00000E07,0x00000E38,0x00000E3F,0x00000FC0,0x00000FC7,0x00000FF8,0x00000FFF,
							0x00000000,0x0000000F,0x000000F0,0x000000FF,0x00000F00,0x00000F0F,0x00000FF0,0x00000FFF,0x0000F000,0x0000F00F,0x0000F0F0,0x0000F0FF,0x0000FF00,0x0000FF0F,0x0000FFF0,0x0000FFFF,
							0x00000000,0x0000001F,0x000003E0,0x000003FF,0x00007C00,0x00007C1F,0x00007FE0,0x00007FFF,0x000F8000,0x000F801F,0x000F83E0,0x000F83FF,0x000FFC00,0x000FFC1F,0x000FFFE0,0x000FFFFF,
							0x00000000,0x0000003F,0x00000FC0,0x00000FFF,0x0003F000,0x0003F03F,0x0003FFC0,0x0003FFFF,0x00FC0000,0x00FC003F,0x00FC0FC0,0x00FC0FFF,0x00FFF000,0x00FFF03F,0x00FFFFC0,0x00FFFFFF,
							0x00000000,0x0000007F,0x00003F80,0x00003FFF,0x001FC000,0x001FC07F,0x001FFF80,0x001FFFFF,0x0FE00000,0x0FE0007F,0x0FE03F80,0x0FE03FFF,0x0FFFC000,0x0FFFC07F,0x0FFFFF80,0x0FFFFFFF,
							0x00000000,0x000000FF,0x0000FF00,0x0000FFFF,0x00FF0000,0x00FF00FF,0x00FFFF00,0x00FFFFFF,0xFF000000,0xFF0000FF,0xFF00FF00,0xFF00FFFF,0xFFFF0000,0xFFFF00FF,0xFFFFFF00,0xFFFFFFFF,
							};

//***************����������Ȳ���**************************************************************

extern const U32 PrintMotoHalfStep[8];

const unsigned short VolRUNTime[]=  {4500,4000,3500,3000,2500,2000,1500,1431,1362,1293,1224,1155,1086,917,848,779,710,641,572,572,572,572};

#ifdef NEW_JX
const unsigned short VolTHSTB[]=    {4500,4000,3500,3000,2500,2000,1400,1300,1200,1150,1090,1000, 832, 834,746,650,570,530,512,512,512,512};
#endif

#ifndef NEW_JX
const unsigned short VolTHSTB[]=    {4500,4000,3500,3000,2300,1900,1800,1700,1600,1450,1290,1000, 900, 834, 646, 550, 500, 430, 400, 400,400,400};
#endif
//     unsigned short VolDetStand[]= {3500,3750,4000,4250,4500,4750,5000,5250,5500,5750,6000,6250,6500,6750,7000,7250,7500,7750,8000,8250};



const unsigned short VolRUNPWM[]=   { 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304,304,304,304,304,304,304,304,304};
const unsigned short VolFreeTime[]= {1000,1000,1000,1000,1000,1000,1000, 950, 900, 850, 800, 750, 700, 650,600,550,500,450,400,400,400,400};

const unsigned short VolTemAdd[]= 	{ 300, 300, 300, 300, 300, 250, 200, 192, 184, 176, 166, 158, 150, 142,134,126,118,108,100,100,100,100};
const unsigned short VolTemSubb[]= 	{ 200, 200, 200, 200, 200, 150, 100,  96,  92,  88,  84,  80,  76,  72, 68, 64, 60, 56, 50, 50, 50, 50};

	
	
	//const unsigned short VolTHSTB_2[]=    {4500,4000,3500,3000,2500,2000,1500,1400,1300,1250,1190,1100, 932, 932,846, 800,750,700,650,650,650,650};

const unsigned short VolTHSTB_2[]=    {4500,4000,3500,3000,2500,2000,1500,1400,1300,1250,1190,1100, 550, 550,550, 550,550,550,550,550,550,550,550,550,550,400};

#ifdef VALIDATION_TEST_CODE_CR1
extern uint32_t g_Flash_Calculated_Checksum;	
uint32_t g_Stored_Flash_Checksum;	
extern uint32_t g_Boot_Flash_Checksum;		
//uint8_t checksumPage[1] = {0xFF}; 
#endif		
	
//************ȫ�ֱ���*****************************************************************
extern unsigned int   Getdata_ok;//�ж�ISP�����Ƿ�������

extern	unsigned short g_printChar;

//------------���ݻ�����------------------------------------------------------------------------
unsigned char  receive_bufer[BUFFERSIZE]={0};

extern unsigned int Receive_count;
extern unsigned int	g_Receive_count;//���ݽ���
extern unsigned int	g_Order_count;//ȡ���������
unsigned short g_ProFlagVelue;
extern unsigned int *p_OcAndGDAdr;//�õ����ݵ�ָ��

extern  unsigned int *p_REAndSAcount;//�������ݵ�ָ�� Pointer to the data to be saved
extern unsigned int *p_SaveDrREcount;//�洢���ݵ���������ƫ���� Amount of data moved to the buffer
//------------------------------------------------------------------------------------
unsigned short	g_CalcPrintPos;//��ӡ���ݵ�ǰ��λ��
unsigned short	g_PrintLineCount;//��ӡ����������
unsigned short	g_MotoAll;//����߲�����
//unsigned short	g_BufferLength;//�������ݳ���
//unsigned short	g_MotoSTBStatus;//����ʹ�ܱ�־
unsigned short	g_BufferSwitch;//�����������л���־

#define DATA_IN_SEND				0x5A67
#define DATA_SEND_OK				0x57A9
unsigned short	g_SendFlag;//�����������л���־

unsigned short	g_mapCount;//ͼ�����ݼ�����
unsigned char 	CodeBarStr[40];
unsigned char	HTValue[20];//����ˮƽ���ֵ
unsigned char	HTCount;//ˮƽ���������
unsigned short	g_0D0AFlag;//0D0A��ӡ��־
extern unsigned char	g_0D0AHigh;//�س���ֽ�߶�
//-----------------------------------------------------------------------------
unsigned short	g_PrintStatusReg;//���������������״̬
//****************************************************************************
GetOrderPoint	s_PrintOrderstr;//ȡ����ṹ
PrinterStruct	s_PrintParameters;//��ӡ������
PrintControl	s_PrinterMOTOPar;//��ӡ�������������
CodeBarCon		s_CodeBarCon;//������Ʋ���

PrintrConfig	s_PrintrConfig;//��ӡ�����ò���

unsigned short g_DetPaperGapSpace;
unsigned short g_DetPaperNoprint;

unsigned short g_NotStbFlag;

extern unsigned short g_PaperType;

unsigned int	m_OrderSave;//����ȡ��ָ��

//	unsigned short	m_flag;//
extern unsigned int   Getdata_ok;//�ж�ISP�����Ƿ�������

PrintListPar		s_ListParmeter_A;//������A
PrintListPar		s_ListParmeter_B;//������B

unsigned short	Buffer_Dataflash[36];
unsigned short	Buffer_CodeBar[BUFFER_SHORT_LENGTH];//���뻺����

unsigned short	g_alignType;//������ ���뷽ʽ
extern unsigned short g_ReturnEp;
unsigned short	g_SpeedChoice;//���ô�ӡ�������ٶ�
unsigned short	g_DriverAFlag;//������ӡ��־
//	unsigned short	g_CutterErr;//
//	unsigned int	g_BUSYFlag;//Busy ��־
extern unsigned short*	Buffer_writer_I;//[10];//���뻺���� ���Թ���
p_PrintListPar			p_ListParmeters	;//�����ṹָ��
//int dd;
unsigned short*	p_ListDataDot;//�������ַ�ͼ�εĴ��λ��
unsigned int FlowFlag;//������

unsigned short	g_dotSwitch;//Ԥ�������л�
unsigned int 	print_head_length;//			384

unsigned short g_StandbyPar;

unsigned short g_CutterErr;

unsigned short g_Char24_17;
unsigned short	m_charType;//�ַ�����
unsigned short*	p_MapCurListDataDot;//ͼ������ָ��λ��
extern unsigned short g_CurveCountFlag;

extern	unsigned short g_pinrtStb;
unsigned short	m_high;//�ַ���
unsigned short	m_Wide;//�ַ���

unsigned short	m_CharWide;//�ַ���
unsigned short	m_SaverightPos;//�ҿ���
unsigned short	m_UPDown;//���¶���

unsigned short	m_len;//�������ݳ���
unsigned short	g_SavePrintPos;//��������
unsigned short*	p_ListSave;//��������ָ��
unsigned short	m_GetData;
p_PrintListPar	p_ListPrease;//�����ṹָ��
unsigned short*	p_IndexListData;//������Ԫ������ַ
unsigned short	m_ProcessFlag;//�������־
unsigned int	m_ProcessStatus;

unsigned int	g_THDeep;//���Ӽ���ֵ

unsigned short	g_PaperEnd;//ȱֽ
unsigned short g_PaperOutAD,g_PaperGapAD;


//****************************************************************************
extern unsigned short AD_Value[3];
/****************************************************************************/
unsigned short g_TimeOutFlag;
unsigned int			g_lineBitCount,g_S_lineBitCount;//��������м��ȵ���
unsigned short			g_RunFlag;//�������б�־
unsigned short			SendBufferToSPI[BUFFER_SHORT_LENGTH];
unsigned short			SaveToBuffer[BUFFER_SHORT_LENGTH];
unsigned int			SendBuffer_counter;
unsigned int			SendToSPI_counter;
unsigned short			g_LPSStatus,g_PE_Standard;//ȱֽ�����״̬

unsigned short			g_RunLTime;

extern  unsigned short g_CodePage;//�����ַ�����ҳ
extern unsigned short g_InternationChar;//�����ַ���

 //****************************************************************************
unsigned short g_ConfigRCC;
extern unsigned short	g_unicodeType;//unicode������
extern  unsigned int	Erase_Sector;
extern  unsigned int	Order_Erase_Sector;

unsigned short g_BarCharHigh;
extern unsigned int		g_SaveDataToFlashAddr;//�洢���ݵĵ�ǰ��ַ
extern unsigned int		g_GetDataFromFlashAddr;//��flash��ȡ���ݵĵ�ַ

extern unsigned int		g_SaveDataOffset;//�洢���ݵĵ�ǰƫ����
extern unsigned int		g_GetDataOffset;//�õ������ݵĵ�ǰƫ����

extern unsigned short	g_InterFaceBufferCount;//�˿ڽ������ݻ��������յ������ݸ���
extern unsigned short	g_ThType;//��������
extern unsigned short	g_cruve_arry[20];
extern unsigned short	g_cruvefalg;
extern unsigned short	g_PrinterDip;//��ӡDIP
extern unsigned char	g_HTCharSpace;//ˮƽ�������ֵ

unsigned short			g_ParTypeValue;//��������ֵ
unsigned short* p_PrCon;//��ӡ������ָ��

extern unsigned short g_ListControlFor;//�ַ������ָ�ʽ
extern unsigned short 	g_ReturnStatusFlag;
extern unsigned short g_ListPrintFinish;//�Ƿ��ӡ���
extern unsigned short g_PaperRunToOut;//��ֽ����
extern unsigned char g_ListSaveToFlashCount;//���ݴ洢��FLashλ��ƫ��������
extern unsigned short	g_PrintListOrNorm;//�Ƿ��Ǵ�ӡ���������������
void SendParData(unsigned short u16_anddata);
void SendDICLK(unsigned short u16_data);
void  PrinterParameterInt(void);
void SetSelftestData(void);
void PrinterConfigInt(void);
void SavePrinterConfig(void);
void ConfigToPrinter(void);//
void SetPrtintDataBaud(unsigned char baudvalue);
void SetPrtintDataParity(unsigned char baudvalue);
void SetPrtintDir(unsigned char baudvalue);
void ProKeySetModel(void);
void SetDataBaud(unsigned char baudvalue);
void SetSerialContrl(unsigned char baudvalue);
void DefaultSet(void);
void ProcessStbSingle(void);
void SetSoftwarePart(unsigned char baudvalue);
void SetPrintFont(unsigned char baudvalue);
void RunFeedLabPaper(void);
 void PrinterLPS(void);
extern void NpReturnStatus(unsigned char mdatOr);
#ifdef PRINTER_AND_USB
extern void returnstatus(unsigned char flag);
#endif
extern unsigned short g_ListTable[BUFFER_SHORT_LENGTH];//
extern unsigned char(*PrinterCore)(void);//�ⲿ����ĺ���ָ��
extern unsigned short	g_receiveFlage;
unsigned short	g_DumpReceiveFlage;
unsigned short g_ProFuncValue;

unsigned short g_PowerVol;
void  Delay1ms(unsigned short mdelay);



unsigned char g_SelfRunFlag;//�Լ����б�־
//unsigned char Trg,Cont;

unsigned short GetPaper(void);
unsigned short GetDETPaper(void);


unsigned short g_DetPaperValueFlag;

unsigned short g_DetPV_Count;

unsigned short  g_RunToGapFlag;

unsigned short g_CurrentVol,g_TMIndex;
extern unsigned short g_LabPrintEndF;

void RunFeedLabPaperLPS(void);

unsigned int g_BeepFlag ;

extern void  MyPrintf(char *format, ...);


void PrintLineTest(void)
{
		unsigned char m_bufer[48];
		memset(m_bufer,0x33,48);
	
		PRINTER_PDL.SDTH._DMA_SendToHead_u8(m_bufer,48);
		PRINTER_PDL.SYS._LAT_H();
		//*********************************************
		PRINTER_PDL.SYS._LAT_L();
		PRINTER_PDL.SYS._LAT_H();				
		PRINTER_PDL.SYS._STB_A_EN();
		PRINTER_PDL.SYS._STB_B_EN();	
}






unsigned short g_ChineseEnco = 0;

/****************************************************************************
* ��������ProcessCode128()
* ��  �ܣ�������
*
* ˵  ����

****************************************************************************/
#define BARBUF_MARK			0x7F//��ʾ���岻����48 ����������Ƭ������
unsigned short g_DotProlen,g_DotBuf,g_Dotcount;
unsigned short g_QRCodeBuffer[128];

unsigned short g_QR_enable;
unsigned short g_QR_x,g_QR_y;
unsigned short g_QR_SpaceCount;




void QRCodeZoom(unsigned short m_InData,unsigned short m_len)
{
	unsigned short m_TemData;
	if((g_DotProlen + m_len) < 16)
	{
		g_DotBuf = g_DotBuf << m_len;
		g_DotBuf |= m_InData;
		g_DotProlen += m_len;
	}
	else
	{
		g_DotBuf = g_DotBuf << (16 - g_DotProlen);
		g_DotProlen = m_len + g_DotProlen - 16;
		m_TemData = m_InData >> g_DotProlen;
		g_DotBuf |= m_TemData;
		g_Dotcount &= BARBUF_MARK;
		g_QRCodeBuffer[g_Dotcount++]= g_DotBuf;
		g_DotBuf = m_InData;
	}
}

extern QRcode *qrcode;
void SetQRCodeBuffLine(unsigned short mLine)
{
	unsigned short k;
	unsigned short mDat;//,m_line;
	
	mDat = 0xFFFF;
	mDat = mDat>>(16 - s_PrintParameters.m_QRZoom);
	


	if(s_PrintParameters.m_PrintDir == PRINT_DIRECT_NOR)
	{
		//̨��
		
		g_Dotcount = g_QR_x/16;
		g_DotProlen =  g_QR_x%16;
		
		g_DotBuf = 0;		
		
		for (k = 0; k < qrcode->width; ++k)
		{

			if(qrcode->data[mLine*qrcode->width+k]&0x01)
			{
				QRCodeZoom(mDat,s_PrintParameters.m_QRZoom);
			}
			else
			{
				QRCodeZoom(0,s_PrintParameters.m_QRZoom);
			}
		}

		g_DotBuf = g_DotBuf << (16 - g_DotProlen);
		g_Dotcount &= BARBUF_MARK;
		g_QRCodeBuffer[g_Dotcount++]= g_DotBuf;	
	}
	else
	{
		g_Dotcount = (383 - g_QR_x - qrcode->width*s_PrintParameters.m_QRZoom)/16;
		g_DotProlen = (383 - g_QR_x - qrcode->width*s_PrintParameters.m_QRZoom)%16;
		
		g_DotBuf = 0;			
		
		//m_line = qrcode->width - 1 - mLine;
		for (k = qrcode->width; k > 0; k--)
		{
			
			if(qrcode->data[mLine*qrcode->width+(k-1)]&0x01)
			{
				QRCodeZoom(mDat,s_PrintParameters.m_QRZoom);
			}
			else
			{
				QRCodeZoom(0,s_PrintParameters.m_QRZoom);
			}
		}

		g_DotBuf = g_DotBuf << (16 - g_DotProlen);
		g_Dotcount &= BARBUF_MARK;
		g_QRCodeBuffer[g_Dotcount++]= g_DotBuf;			
		
		
		
	}
}


unsigned short g_BarProlen,g_BarBuf,g_Barcount;
unsigned short g_BarCodeBuffer[128];
unsigned short g_BarCode_enable;
unsigned short g_BarCode_x,g_BarCode_y;
unsigned short g_BarCode_SpaceCount;

unsigned short g_BarCodeDegree = 0;

void BarCodeZoom(unsigned short m_InData,unsigned short m_len)
{
	unsigned short m_TemData;
	if((g_BarProlen + m_len) < 16)
	{
		g_BarBuf = g_BarBuf << m_len;
		g_BarBuf |= m_InData;
		g_BarProlen += m_len;
	}
	else
	{
		g_BarBuf = g_BarBuf << (16 - g_BarProlen);
		g_BarProlen = m_len + g_BarProlen - 16;
		m_TemData = m_InData >> g_BarProlen;
		g_BarBuf |= m_TemData;
		g_Barcount &= BARBUF_MARK;
		g_BarCodeBuffer[g_Barcount++]= g_BarBuf;
		g_BarBuf = m_InData;
	}
}


extern unsigned short g_BarLen;
unsigned short g_BarCodeLen,g_BarCodeHigh,g_BarCodeHigh_Pro;
//һά����������

/*
Function name: void SetBarCodeBuffLine(unsigned short mLine)
Input parameter: unsigned short mLine
Output parameter: void
Description:
Generate ONE horizontal print row of a barcode and place it into
g_BarCodeBuffer[ ] (48 � 16 = 384 dots)
This function is called once per paper row while barcode printing is active.

(This function converts barcode geometry into one 384-dot print row by sampling barcode pixels, 
 packing them into 16-bit words, applying rotation/mirroring, and storing the result for the strobe engine)

*/
void SetBarCodeBuffLine(unsigned short mLine)
{
	unsigned short i;  //Loop index (Barcode pixel or height)
	unsigned short mDat,mlen; //Temporary 16-bit bit-packing register, Number of valid bits currently in mDat
	unsigned short m_barx;    //Mirrored X start position (used in reverse print direction)

	if(s_PrintParameters.m_PrintDir == PRINT_DIRECT_NOR) //Normal direction (left ? right)
	{
		//̨��
		if(g_BarCodeDegree == 0)  //(0� rotation) Barcode rotation handling for normal direction 
		{	
			g_Barcount = g_BarCode_x/16;   // Convert pixel X position ? 16-bit word index  
			g_BarProlen =  g_BarCode_x%16;	//Example: 	g_BarCode_x = 48 then, g_Barcount = 3, g_BarProlen = 0
			//Resets registers
			g_BarBuf = 0;  
			mDat = 0;
			mlen = 0;
			for(i=0;i<g_BarCodeLen;i++) //Main barcode bit generation loop
			{
				mDat = mDat <<1; //Shift left ---> prepare next bit
				mlen++;          //Track how many bits collected
				if(GetBarcodedot(i,mLine,s_CodeBarCon.m_BarHigh,g_BarCodeLen)) //This decides black or white dot:
				{  //1 ---> Heat this dot (black bar)     0 ----> No heat (white space)
					mDat |= 1;
				}
				if(mlen > 15) //pack bits into 16 bit words
				{ //Once 16 dots are collected then Send them to BarCodeZoom() 
					BarCodeZoom(mDat,16);
					mDat = 0;
					mlen = 0;
				}
			}
			if(mlen) //Handle leftover bits (<16)
			{
				BarCodeZoom(mDat,mlen);  //Flush remaining bits
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);  //Align bits to word boundary (Shifts barcode to exact X offset.)
			g_Barcount &= BARBUF_MARK;  //Mask index to avoid overflow
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;	 //Write 16-bit word into buffer
		}
		else if(g_BarCodeDegree == 1)	 //Other rotations same packing logics as above
		{//90
			
			g_Barcount = g_BarCode_x/16;
			g_BarProlen =  g_BarCode_x%16;		
			g_BarBuf = 0;
			mDat = 0;
			mlen = 0;			
			for(i=0;i<g_BarCodeHigh;i++)
			{
					mDat = mDat <<1;
					mlen++;
					if(GetBarcodedot(mLine,g_BarCodeHigh - i - 1,s_CodeBarCon.m_BarHigh,g_BarCodeLen))
					{
						mDat |= 1;
					}
					if(mlen > 15)
					{
						BarCodeZoom(mDat,16);
						mDat = 0;
						mlen = 0;
					}
			}
			if(mlen)
			{
				BarCodeZoom(mDat,mlen);
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);
			g_Barcount &= BARBUF_MARK;
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;					
		}
		else if(g_BarCodeDegree == 2)	
		{//180
			g_Barcount = g_BarCode_x/16;
			g_BarProlen =  g_BarCode_x%16;		
			g_BarBuf = 0;
			mDat = 0;
			mlen = 0;
			for(i=0;i<g_BarCodeLen;i++)
			{
				mDat = mDat <<1;
				mlen++;
				if(GetBarcodedot(g_BarCodeLen - i - 1,g_BarCodeHigh - mLine - 1,s_CodeBarCon.m_BarHigh,g_BarCodeLen))
				{
					mDat |= 1;
				}
				if(mlen > 15)
				{
					BarCodeZoom(mDat,16);
					mDat = 0;
					mlen = 0;
				}
			}
			if(mlen)
			{
				BarCodeZoom(mDat,mlen);
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);
			g_Barcount &= BARBUF_MARK;
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;					
		}			
		else if(g_BarCodeDegree == 3)	
		{//270
			
			g_Barcount = g_BarCode_x/16;
			g_BarProlen =  g_BarCode_x%16;		
			g_BarBuf = 0;
			mDat = 0;
			mlen = 0;			
			for(i=0;i<g_BarCodeHigh;i++)
			{
					mDat = mDat <<1;
					mlen++;
					if(GetBarcodedot(g_BarCodeLen - mLine - 1, i,s_CodeBarCon.m_BarHigh,g_BarCodeLen))
					{
						mDat |= 1;
					}
					if(mlen > 15)
					{
						BarCodeZoom(mDat,16);
						mDat = 0;
						mlen = 0;
					}
			}
			if(mlen)
			{
				BarCodeZoom(mDat,mlen);
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);
			g_Barcount &= BARBUF_MARK;
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;					
		}			
						
			
			
	}
	else //Else branch handles mirrored printing (right ---> left)
	{   
		//���   Calculate mirrored X position from right edge (384 dots) & prevent overflow beyond printable width
		if((g_BarCode_x + g_BarCodeLen) > 382) 
		{
			m_barx = 0;
		}
		else
		{
				m_barx = 383 - (g_BarCode_x + g_BarCodeLen);
		}
		if(g_BarCodeDegree == 2)  //Same barcode logic and same rotations
		{	
			g_Barcount = m_barx/16;
			g_BarProlen =  m_barx%16;		
			g_BarBuf = 0;
			mDat = 0;
			mlen = 0;
			for(i=0;i<g_BarCodeLen;i++)
			{
				mDat = mDat <<1;
				mlen++;
				if(GetBarcodedot(i,mLine,s_CodeBarCon.m_BarHigh,g_BarCodeLen))
				{
					mDat |= 1;
				}
				if(mlen > 15)
				{
					BarCodeZoom(mDat,16);
					mDat = 0;
					mlen = 0;
				}
			}
			if(mlen)
			{
				BarCodeZoom(mDat,mlen);
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);
			g_Barcount &= BARBUF_MARK;
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;	
		}
		else if(g_BarCodeDegree == 3)	
		{//90
			
			g_Barcount = m_barx/16;
			g_BarProlen =  m_barx%16;		
			g_BarBuf = 0;
			mDat = 0;
			mlen = 0;			
			for(i=0;i<g_BarCodeHigh;i++)
			{
					mDat = mDat <<1;
					mlen++;
					if(GetBarcodedot(mLine,g_BarCodeHigh - i - 1,s_CodeBarCon.m_BarHigh,g_BarCodeLen))
					{
						mDat |= 1;
					}
					if(mlen > 15)
					{
						BarCodeZoom(mDat,16);
						mDat = 0;
						mlen = 0;
					}
			}
			if(mlen)
			{
				BarCodeZoom(mDat,mlen);
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);
			g_Barcount &= BARBUF_MARK;
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;					
		}
		else if(g_BarCodeDegree == 0)	
		{//180
			g_Barcount = m_barx/16;
			g_BarProlen =  m_barx%16;		
			g_BarBuf = 0;
			mDat = 0;
			mlen = 0;
			for(i=0;i<g_BarCodeLen;i++)
			{
				mDat = mDat <<1;
				mlen++;
				if(GetBarcodedot(g_BarCodeLen - i - 1,g_BarCodeHigh - mLine - 1,s_CodeBarCon.m_BarHigh,g_BarCodeLen))
				{
					mDat |= 1;
				}
				if(mlen > 15)
				{
					BarCodeZoom(mDat,16);
					mDat = 0;
					mlen = 0;
				}
			}
			if(mlen)
			{
				BarCodeZoom(mDat,mlen);
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);
			g_Barcount &= BARBUF_MARK;
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;					
		}			
		else if(g_BarCodeDegree == 1)	
		{//270
			
			g_Barcount = m_barx/16;
			g_BarProlen =  m_barx%16;		
			g_BarBuf = 0;
			mDat = 0;
			mlen = 0;			
			for(i=0;i<g_BarCodeHigh;i++)
			{
					mDat = mDat <<1;
					mlen++;
					if(GetBarcodedot(g_BarCodeLen - mLine - 1, i,s_CodeBarCon.m_BarHigh,g_BarCodeLen))
					{
						mDat |= 1;
					}
					if(mlen > 15)
					{
						BarCodeZoom(mDat,16);
						mDat = 0;
						mlen = 0;
					}
			}
			if(mlen)
			{
				BarCodeZoom(mDat,mlen);
			}	
			g_BarBuf = g_BarBuf << (16 - g_BarProlen);
			g_Barcount &= BARBUF_MARK;
			g_BarCodeBuffer[g_Barcount++]= g_BarBuf;					
		}			
						
			
			
	}
}

















/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Remove the configuration dispatch table.
 * 2. Avoid retaining serial configuration handlers.
 * 3. Preserve original setup outside guided builds.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
void (*StandardSetPro[]) (unsigned char dat) =
{
    SetPrtintDataBaud,
    SetPrtintDataBaud,
    SetPrtintDataParity,
    SetSerialContrl,
    SetPrtintDir,
    SetSoftwarePart,
    SetPrintFont,
};

#endif
void ProTraehdat(unsigned short rule)
{
#ifdef DEBUG_BT_MESSAGE_ENABLE	
	MyPrintf("----------ProTraehdat----------\r\n");
#endif	
	if(rule == 0)
	{
		//�������ݵ�����
		//���ò�����
		g_cruve_arry[1] = s_PrintrConfig.m_BaudRate &  0x0F;

		if((s_PrintrConfig.m_BaudRate&0x30) == 0x00)
		{
			//��У��
			g_cruve_arry[2] = 0;
		}
		if((s_PrintrConfig.m_BaudRate&0x30) == 0x20)
		{	//Odd ��Ч��
			g_cruve_arry[2] = 1;
		}
		if((s_PrintrConfig.m_BaudRate&0x30) == 0x10)
		{	//Even żЧ��
			g_cruve_arry[2] = 2;
		}
		if((s_PrintrConfig.m_BaudRate&0x30) == 0x30)
		{//7λżЧ��
			g_cruve_arry[2] = 3;
		}
		if((s_PrintrConfig.m_BaudRate & 0x40) == 0)
		{
			g_cruve_arry[3] = 0;//Ӳ������
		}
		else
		{
			g_cruve_arry[3] = 1;//��������
		}
		if(s_PrintrConfig.m_PrintDir == PRINT_DIRECT_NOR)
		{
			g_cruve_arry[4] = 0;//����Ϊ0

		}
		else
		{
			g_cruve_arry[4] = 1;//����Ϊ1
		}
		if(s_PrintrConfig.m_SoftwarePart < 13)
		{
			s_PrintrConfig.m_SoftwarePart &= 0xFE;
			g_cruve_arry[5] = (s_PrintrConfig.m_SoftwarePart/2)-1;
		}
		else
		{
			g_cruve_arry[5] = 6;

		}
/*
GB2312_24x24 -- 0
GB18030_24x24 --1
GB2312_16x16 -- 2
GB18030_16x16 --3


*/
		if(s_PrintrConfig.m_ChineseFont == PRINTTYPE_24)
		{

			if(s_PrintrConfig.m_ChineseLib == TYPE_GBK)
			{
				//
				g_cruve_arry[6] = 1;
			}
			else
			{
				g_cruve_arry[6] = 0;
			}
		}
		else
		{
			g_cruve_arry[6] = 2;
		}



	}
	else
	{
		//���鵽��������
		s_PrintrConfig.m_BaudRate = g_cruve_arry[1];

		if(g_cruve_arry[2] == 0x00)
		{
			//��У��
			s_PrintrConfig.m_BaudRate &= 0xCF;
		}
		if(g_cruve_arry[2] == 0x01)
		{	//Odd ��Ч��
			s_PrintrConfig.m_BaudRate &= 0xCF;
			s_PrintrConfig.m_BaudRate |= 0x20;
		}
		if(g_cruve_arry[2] == 0x2)
		{	//Even żЧ��
			s_PrintrConfig.m_BaudRate &= 0xCF;
			s_PrintrConfig.m_BaudRate |= 0x10;
		}
		if(g_cruve_arry[2] == 3)
		{//7λżЧ��
			s_PrintrConfig.m_BaudRate |= 0x30;
		}
		if(g_cruve_arry[3] == 0)
		{
			//Ӳ������
			s_PrintrConfig.m_BaudRate &= 0x3F;
		}
		else
		{
			s_PrintrConfig.m_BaudRate |= 0x40;//��������
		}
		if(g_cruve_arry[4] == 0)
		{
			//����Ϊ0
			s_PrintrConfig.m_PrintDir = PRINT_DIRECT_NOR;

		}
		else
		{
			//����Ϊ1
			s_PrintrConfig.m_PrintDir = PRINT_DIRECT_FX;
		}
		if(g_cruve_arry[5] < 6)
		{
			s_PrintrConfig.m_SoftwarePart = (g_cruve_arry[5]+ 1)*2;
		}
		else
		{
			s_PrintrConfig.m_SoftwarePart = 16;
		}
		if(g_cruve_arry[6] < 2)
		{
			if(g_cruve_arry[6] == 0)
			{
				s_PrintrConfig.m_ChineseLib = TYPE_GB2312;//Ĭ�Ϲ���һ����
			}
			else
			{
				s_PrintrConfig.m_ChineseLib = TYPE_GBK;//Ĭ�Ϲ���һ����
			}
			s_PrintrConfig.m_ChineseFont = PRINTTYPE_24;//Ĭ��24�������
			s_PrintrConfig.m_DefaultChar = TYPE_ASC12X24;//Ĭ�ϴ�ӡ�ַ�
			s_PrintrConfig.m_DefaultChinese = TYPE_CHIN24X24;//Ĭ�ϴ�ӡ����
			s_PrintrConfig.m_HoriZoomOut = 1;//Ĭ�Ϻ���Ŵ���
			s_PrintrConfig.m_VertZoomOut = 1;//Ĭ������Ŵ���
		}
		if(g_cruve_arry[6] == 2)
		{
			s_PrintrConfig.m_ChineseLib = TYPE_GB2312;//Ĭ�Ϲ���һ����
			s_PrintrConfig.m_ChineseFont = PRINTTYPE_16;//Ĭ��24�������
			s_PrintrConfig.m_DefaultChar = TYPE_ASC8X16;//Ĭ�ϴ�ӡ�ַ�
			s_PrintrConfig.m_DefaultChinese = TYPE_CHIN16X16;//Ĭ�ϴ�ӡ����
			s_PrintrConfig.m_HoriZoomOut = 2;//Ĭ�Ϻ���Ŵ���
			s_PrintrConfig.m_VertZoomOut = 2;//Ĭ������Ŵ���
		}

	}

}
unsigned int g_sysTime;
unsigned short gTimer_1ms,SysTickFlag,gTimer_cutter1ms;
unsigned short g_PowerFlag;
unsigned short gDelay1ms;
unsigned short g_PowerTimerCount;


unsigned short g_Tim3ProFlag;

void ServiceIRQ_A_Handler(void)
{
	g_Tim3ProFlag = 0xAA55;
	ProcessStbSingle();
}


 unsigned short  g_KeyTimeOutFlag;
extern unsigned int gTimer_Print;

unsigned short g_LedPFlag = 0;
unsigned short g_LedCount;
unsigned short g_PowerOnFlag;
unsigned short g_SetModelFlag;
unsigned int g_SetModel1ms;
unsigned short g_battL,g_CharCount;
unsigned int gPowerOFFCount;
unsigned int g_BeepCount;
unsigned int g_BatteryCount;



#define			MAX_OFF_TIME		600*1000	

unsigned int g_BatDisCount;



void SysTickProFun(void)
{
	/*
	 * Change Annotation
	 * Author       : Mukesh Jat
	 * Change Type  : Addition
	 * Date         : 30-12-2026
	 *
	 * Logic Explanation:
	 * 1. Run EMS key and sound timing once per shared 1 ms tick.
	 * 2. Keep the ISR work inside the guarded module interface.
	 * 3. Leave the normal tick path unchanged when guided mode is disabled.
	 */
	#ifdef PSF20_EMS_TEST_CODE_V1_0
	EMS_Tick1ms();
	#endif
	gDelay1ms++;
	g_sysTime++;
	g_KeyTimeOutFlag++;
	g_PowerTimerCount++;
	g_LedCount++;
	g_SetModel1ms++;
	gTimer_Print++;
	gPowerOFFCount++;
	g_CharCount++;
	g_BeepCount++;
	g_BatDisCount++;
		//ʮ���ӹػ�

//	if(gPowerOFFCount > MAX_OFF_TIME)
//	{
//		if(gPowerOFFCount < (MAX_OFF_TIME + 1000))
//		{
//				PRINTER_PDL.SYS._BEEP_EN();
//				return;
//		}
//		else
//		{
//			PRINTER_PDL.SYS._BEEP_DIS();	
//			
//			
//			PRINTER_PDL.SYS._LED_Stauts_OFF();
//			PRINTER_PDL.SYS._LED_Power_OFF();				
//			PRINTER_PDL.SYS._Charge_LED1_OFF();
//			PRINTER_PDL.SYS._Charge_LED2_OFF();
//			PRINTER_PDL.SYS._Charge_LED3_OFF();
//			PRINTER_PDL.SYS._LED_BT_Link_OFF();

//			Power_off(); 
//			soft_reset();
//		}
//		return;
//	}	
	
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Keep the charging input and shared battery protection.
 * 2. Skip production LED animations while EMS owns the indicators.
 * 3. Retain the original charge path in other builds.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	if (PRINTER_PDL.USB._GetUSBDet())
	{
		gPowerOFFCount = 0U;
		if (PRINTER_PDL.SYS._GetChargeNCHRG())
		{
			g_BatDisCount = 0U;
		}
	}
	else
	{
#else
	if(g_LedPFlag == 0xA100)
	{
		if(g_LedCount > 500)
		{
			g_LedCount = 0;
			PRINTER_PDL.SYS._LED_Stauts_Trig();
			
		}
	}
		//����״̬��ʹ�ܵ���ָʾ
		//SetChargeLedStatus(g_PowerVol);
		if(PRINTER_PDL.USB._GetUSBDet())
		{
			gPowerOFFCount = 0;
			//if((PRINTER_PDL.SYS._GetChargeNCHRG()) || (PRINTER_PDL.SYS._GetChargeNSTDBY() == 0))
			if(PRINTER_PDL.SYS._GetChargeNCHRG())
			{//����
				//PRINTER_PDL.SYS._GetChargeNCHRG() ���ڸ߲���� 
				//PRINTER_PDL.SYS._GetChargeNSTDBY() = 0 ����
				g_BatDisCount = 0;
				SetChargeLedStatus(g_PowerVol);//���õ���ָʾ
				g_battL = 0x8;
			}
			else
			{//��ʾ���ͼ��
				if(g_CharCount > 500)
				{
					g_CharCount = 0;
					LED_SetChargeStatus(g_battL);
					g_battL = g_battL >> 1;
					if(g_battL == 0)
					{
						g_battL = 0x8;
					}
				}			
			}
		}	
		else		
		{
			//δ��usb
			g_battL = 0x8;
			#ifndef EMS_VENDOR_TEST_CODE ////Modification for EMS vendor Test Code (Kajal: 08/12/2025)
				SetChargeLedStatus(g_PowerVol);//���õ���ָʾ
			#endif
			
#endif
			if(g_PowerVol <= BATTERY_POWER_00)
			{
				//�������Զ��ػ�
				g_BatteryCount++;
				if(g_BatteryCount > 10000)
				{
					if(g_BatteryCount < 11000)
					{
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Keep the low battery shutdown deadline.
 * 2. Do not sound the production warning during EMS.
 * 3. Leave shutdown and power protection intact.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
						PRINTER_PDL.SYS._BEEP_EN();
#endif
						return;
					}
					else
					{		
						PRINTER_PDL.SYS._BEEP_DIS();						
						PRINTER_PDL.SYS._LED_Stauts_OFF();
						PRINTER_PDL.SYS._LED_Power_OFF();				
						PRINTER_PDL.SYS._Charge_LED1_OFF();
						PRINTER_PDL.SYS._Charge_LED2_OFF();
						PRINTER_PDL.SYS._Charge_LED3_OFF();
						PRINTER_PDL.SYS._LED_BT_Link_OFF();
						Power_off(); 
						soft_reset();
					}
					return;
				}
			}
			else
			{
				g_BatteryCount = 0;
			}			
		}	
	
	/*
	 * Change Annotation
	 * Author       : Mukesh Jat
	 * Change Type  : Modification
	 * Date         : 30-12-2026
	 *
	 * Logic Explanation:
	 * 1. Keep battery and thermal protection above this branch active.
	 * 2. Suppress normal LEDs, key shutdown and alarm writes during guided tests.
	 * 3. Preserve the complete ordinary post-boot tick path for other builds.
	 */
	#ifndef PSF20_EMS_TEST_CODE_V1_0
	if(g_PowerFlag == 0xA5E3 )  //this flag set in Handler_main()
	{
		if(PRINTER_PDL.BT._GetConnect() == 0xA1) //check for BT connectivity
		{
			PRINTER_PDL.SYS._LED_BT_Link_ON();  //BT led turns ON
		}
		else
		{
			PRINTER_PDL.SYS._LED_BT_Link_OFF(); //BT led turns OFF
		}
		
		if(PRINTER_PDL.SYS._GetKey_POW())
		{
			if(g_PowerTimerCount > 400)
			{
				PRINTER_PDL.SYS._BEEP_DIS();
			}
			g_PowerTimerCount = 0;
			
		}
		else
		{
			PRINTER_PDL.SYS._LED_Stauts_OFF();
			g_BatDisCount= 0;
			
			if(g_PowerTimerCount > 400)
			{
				if(g_BeepCount < 1000)
				{
					PRINTER_PDL.SYS._BEEP_EN();
					return;
				}
	
				PRINTER_PDL.SYS._BEEP_DIS();	
				
				
				PRINTER_PDL.SYS._LED_Stauts_OFF();
				PRINTER_PDL.SYS._LED_Power_OFF();				
				PRINTER_PDL.SYS._Charge_LED1_OFF();
				PRINTER_PDL.SYS._Charge_LED2_OFF();
				PRINTER_PDL.SYS._Charge_LED3_OFF();
				PRINTER_PDL.SYS._LED_BT_Link_OFF();
				
				while( PRINTER_PDL.SYS._GetKey_POW() == 0)
				{
					PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
				}
				Power_off(); 
				soft_reset();
			}
			else
			{
				PRINTER_PDL.SYS._BEEP_DIS();	
				g_BeepCount = 0;
			}
			
			return;
		}
	}

	#endif


	if(SysTickFlag == 0xAAAA)
	{
    	gTimer_1ms++;

    	if(gTimer_1ms > 600)
    	{
    		g_TimeOutFlag = 0xaa;
    	}
    }
		gTimer_cutter1ms++;
		
} // end SysTick_Handler
//��һ���ʾ�ܹ�����Ŀ��
//const unsigned char ParSetlist[]={2,4,6,8,10,12,16};
const unsigned char ItemIndexCount[]={6,11,4,2,2,7,3};
unsigned short m_ProKeyValue;
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Do not enter the production key menu.
 * 2. Keep the shared delay implementation.
 * 3. Retain the original menu in other builds.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
void ProKeySetModel(void)
{
	unsigned short m_itemMax,i,j;

	
	if(PRINTER_PDL.SYS._Get_Plus_LF())
	{
		m_ProKeyValue++;
		__SETPRIMASK();
		SysTickFlag = 0xAAAA;
		gTimer_1ms = 0;
		g_TimeOutFlag = 0;
		__RESETPRIMASK();
	//	TIM_DISABLE(TIM6);
	//	TIM_ENABLE(TIM6,6000);//��ʾ400ms
	}
	if(g_TimeOutFlag != 0)
	{
		//SendChar(m_ProKeyValue);
		g_TimeOutFlag = 0;//�嶨ʱ��־
		SysTickFlag = 0;
		if(g_ProFuncValue == 0)
		{
			s_PrintParameters.m_HoriZoomOut = 2;//����Ŵ���Ϊ1
			s_PrintParameters.m_VertZoomOut = 2;//�����ӡ�Ŵ�Ϊ1
			s_PrintParameters.m_CharType = TYPE_LITTLECHAR;//Ĭ��Ϊ0��ʾ��ӡ���Ǻ���,С��80�ı�ʾ��ӡ�����ַ�
			s_PrintParameters.m_Charlist = 1;//Ĭ�ϴ�ӡ�ַ���1

			ProTraehdat(0);
		//��һ�ν����жϰ���ֵ�Ƿ���ڵ���9,�Ǳ�ʾ��������״̬
			if(m_ProKeyValue > 9)
			{
				g_ProFuncValue = 0x0100 ;//��һ��Ĭ���ǲ�����
				#ifdef RD_TYPE_PARALLEL
				g_ProFuncValue = 0x0400 ;//��һ��Ĭ���ǲ�����
				#endif

				i = (g_ProFuncValue >> 8) & 0xFF;//�õ���Ŀֵ

				g_ProFuncValue |= g_cruve_arry[i];

				m_ProKeyValue = 0;
			}
			else
			{
				m_ProKeyValue = 0;
				return ;
			}

		}
		if(m_ProKeyValue == 1)
		{
			g_ProFuncValue++;

			i = (g_ProFuncValue >> 8) & 0xFF;//�õ���Ŀֵ
			m_itemMax = ItemIndexCount[i];
			j =  g_ProFuncValue & 0xFF;
			if(j >= m_itemMax)
			{
				g_ProFuncValue &= 0xFF00;
			}
			g_cruve_arry[i] = g_ProFuncValue & 0xFF;
		}
		if(m_ProKeyValue == 2)
		{
			g_ProFuncValue += 0x0100;//��Ŀ�ۼ�
			i = (g_ProFuncValue >> 8) & 0xFF;//�õ���Ŀֵ
			if(i> ItemIndexCount[0])
			{
				g_ProFuncValue = 0x0100;//���������ᵽ��һ��
				#ifdef RD_TYPE_PARALLEL
				g_ProFuncValue = 0x0400 ;//��һ��Ĭ���ǲ�����
				#endif
			}
			g_ProFuncValue &= 0xFF00;
			i = (g_ProFuncValue >> 8) & 0xFF;//�õ���Ŀֵ
			g_ProFuncValue |= g_cruve_arry[i];

		}
		if(m_ProKeyValue > 5)
		{
			//�ظ�Ĭ��ֵ
			PrinterConfigInt();
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE		//SavePrinterConfig() is commented out, as saving printer configuration to flash is not required and the paper feed issue is resolved.								
			//	SavePrinterConfig();      //(Modify: 28 Mar 2026)
#endif
			DefaultSet();
			g_ProFuncValue = 0;
		}
		if(m_ProKeyValue < 3)
		{
			i = (g_ProFuncValue >> 8) & 0xFF;//�õ���Ŀֵ
			j = g_ProFuncValue & 0xFF;
			ProTraehdat(1);
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE		//SavePrinterConfig() is commented out, as saving printer configuration to flash is not required and the paper feed issue is resolved.								
			//	SavePrinterConfig();        //(Modify: Kajal 28 Mar 2026)
#endif			
			(*StandardSetPro[i])(j);


		}
		m_ProKeyValue = 0;
	}



}


#endif
void  Delay1ms(unsigned short mdelay)
{
	__SETPRIMASK();
	gDelay1ms = 0;
	__RESETPRIMASK();
	while(gDelay1ms <mdelay )
	{
		PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��

	}


}




/****************************************************************************
* ��������PrinterConfigInt()
* ��  �ܣ���ӡ��������ʼ��
*
* ˵  ����
****************************************************************************/
void PrinterConfigInt(void)
{
#ifdef DEBUG_BT_MESSAGE_ENABLE	
	MyPrintf("-----------PrinterConfigInt--------------\r\n");
#endif	
		s_PrintrConfig.m_InterFace = 1;//����ֽ
		#ifndef PRINTER_LABEL
		 s_PrintrConfig.m_InterFace = 1;//�����̶��ӿڷ�ʽ; 
		#endif
		#ifdef PRINTER_LABEL
			s_PrintrConfig.m_InterFace = 0;//�����̶��ӿڷ�ʽ;
			#ifdef PAPER_LABEL
			 s_PrintrConfig.m_InterFace = 0;//�����̶��ӿڷ�ʽ; 
			#endif
			#ifdef PAPER_CONTINUE
			 s_PrintrConfig.m_InterFace = 1;//�����̶��ӿڷ�ʽ; 
			#endif	
		#endif	
	
//	s_PrintrConfig.m_InterFace = 0;//�����̶��ӿڷ�ʽ
	s_PrintrConfig.m_CharSpace = 0;//�ּ��Ĭ��Ϊ0

	s_PrintrConfig.m_LineSpace = 6;//Ĭ���м��0

#ifdef PRINTER_GB2312
	s_PrintrConfig.m_ChineseLib = TYPE_GB2312;//Ĭ�Ϲ���һ����
#endif
#ifdef PRINTER_GBK
	s_PrintrConfig.m_ChineseLib = TYPE_GBK;//Ĭ��GBK
#endif

#ifdef PRINTER_CHINESE_24
	s_PrintrConfig.m_ChineseFont = PRINTTYPE_24;//Ĭ��24�������
	s_PrintrConfig.m_DefaultChar = TYPE_ASC12X24;//Ĭ�ϴ�ӡ�ַ�
	s_PrintrConfig.m_DefaultChinese = TYPE_CHIN24X24;//Ĭ�ϴ�ӡ����
#endif
#ifdef PRINTER_CHINESE_16
	s_PrintrConfig.m_ChineseFont = PRINTTYPE_16;//Ĭ��24�������
	s_PrintrConfig.m_DefaultChar = TYPE_ASC8X16;//Ĭ�ϴ�ӡ�ַ�
	s_PrintrConfig.m_DefaultChinese = TYPE_CHIN16X16;//Ĭ�ϴ�ӡ����
#endif

#ifdef SOLUTION_REVERSE_PRINT
   s_PrintrConfig.m_PrintDir = PRINT_DIRECT_NOR;
#else
	s_PrintrConfig.m_PrintDir = PRINT_DIRECT_FX;//��ӡ����ӡ���� ̨ʽ ���

#ifdef PRINTER_DIRECT_NOR

	s_PrintrConfig.m_PrintDir = PRINT_DIRECT_NOR;//��ӡ����ӡ���� ̨ʽ ���

#endif
#endif

	s_PrintrConfig.m_HoriZoomOut = 1;//Ĭ�Ϻ���Ŵ���
	s_PrintrConfig.m_VertZoomOut = 1;//Ĭ������Ŵ���

	g_0D0AHigh = 24;//
	g_HTCharSpace = 12;//���ݴ�ӡ���ַ�ȷ���ո����

	if(s_PrintrConfig.m_ChineseFont == PRINTTYPE_16)
	{
		s_PrintrConfig.m_HoriZoomOut = 2;//Ĭ�Ϻ���Ŵ���
		s_PrintrConfig.m_VertZoomOut = 2;//Ĭ������Ŵ���
		g_0D0AHigh = 16;//
 	}



	#ifdef	PRINT_TYPE_48
		s_PrintrConfig.m_HoriZoomOut = 1;//Ĭ�Ϻ���Ŵ���
		s_PrintrConfig.m_VertZoomOut = 2;//Ĭ������Ŵ���

	#endif


	s_PrintrConfig.m_Liftpos = 0;//Ĭ�ϴ�ӡ������
	s_PrintrConfig.m_Righttpos = PRINT_HEAD_LENGTH;//Ĭ�ϴ�ӡ������
	s_PrintrConfig.m_BaudRate = 0;//���ڻ��Ͳ�����

	s_PrintrConfig.m_BaudRate = 6;//���ڻ��Ͳ�����
	#ifdef IF_TYPE_BL
	s_PrintrConfig.m_BaudRate = 10;//���ڻ��Ͳ�����115200
	#endif
		#ifdef PRINT_BPS_150
		s_PrintrConfig.m_BaudRate = 0x0;
		#endif
		#ifdef PRINT_BPS_300
		s_PrintrConfig.m_BaudRate = 0x1;
		#endif
		#ifdef PRINT_BPS_600
		s_PrintrConfig.m_BaudRate = 0x2;
		#endif
		#ifdef PRINT_BPS_1200
		s_PrintrConfig.m_BaudRate = 0x3;
		#endif
		#ifdef PRINT_BPS_2400
		s_PrintrConfig.m_BaudRate = 0x4;
		#endif
		#ifdef PRINT_BPS_4800
		s_PrintrConfig.m_BaudRate = 0x5;
		#endif
		#ifdef PRINT_BPS_9600
		s_PrintrConfig.m_BaudRate = 0x6;
		#endif
		#ifdef PRINT_BPS_19200
		s_PrintrConfig.m_BaudRate = 0x7;
		#endif
		#ifdef PRINT_BPS_38400
		s_PrintrConfig.m_BaudRate = 0x8;
		#endif
		#ifdef PRINT_BPS_57600
		s_PrintrConfig.m_BaudRate = 0x9;
		#endif
		#ifdef PRINT_BPS_115200
			s_PrintrConfig.m_BaudRate = 0x0A;
		#endif
		#ifdef PRINT_BPS_230400
			s_PrintrConfig.m_BaudRate = 0x0B;
		#endif
		
	
	#ifdef PRINT_BPS_XONXOFF
		s_PrintrConfig.m_BaudRate |= 0x40;
	#endif



	//Odd ��Ч��
	#ifdef PRINT_SERIAL_ODD
		s_PrintrConfig.m_BaudRate |= 0x20;
	#endif
	//Even żЧ��
	#ifdef PRINT_SERIAL_EVEN
		s_PrintrConfig.m_BaudRate |= 0x10;
	#endif
//7λżЧ��
	#ifdef PRINT_SERIAL_7_EVEN
		s_PrintrConfig.m_BaudRate |= 0x30;
	#endif




	s_PrintrConfig.m_SoftwarePart = 2;//����������
	#ifdef PRINTER_LOW_16
	s_PrintrConfig.m_SoftwarePart = 16;//����������
	#endif
	#ifdef PRINTER_LOW_12
	s_PrintrConfig.m_SoftwarePart = 12;//����������
	#endif
	#ifdef PRINTER_LOW_10
	s_PrintrConfig.m_SoftwarePart = 10;//����������
	#endif
	#ifdef PRINTER_LOW_8
	s_PrintrConfig.m_SoftwarePart = 8;//����������
	#endif
	#ifdef PRINTER_LOW_6
	s_PrintrConfig.m_SoftwarePart = 6;//����������
	#endif
	#ifdef PRINTER_LOW_4
	s_PrintrConfig.m_SoftwarePart = 4;//����������
	#endif
	#ifdef PRINTER_LOW_2
	s_PrintrConfig.m_SoftwarePart = 2;//����������
	#endif



	s_PrintrConfig.m_HotDeep = 0;//���⸽�Ӽ������
	s_PrintrConfig.m_PrintSub = 3;//3;//��ӡ��ϸ�ֶ�
#ifdef DEBUG   //4th Log
	s_PrintrConfig.m_PrintLabFlage = LABEL_PR_DIS;//����Ϊ0��ʾ�ޱ�ǩ��ӡ
#else
	s_PrintrConfig.m_PrintLabFlage = LABEL_PR_DIS;//����Ϊ0��ʾ�ޱ�ǩ��ӡ
#endif

	s_PrintrConfig.m_LabelWide = 50;//��ʾ��ӡ��ֽ��,Ҫ������ֽͨ58mmֽ����ӡ����48mm 58-50 = 8mm * 8 ��64��

	s_PrintrConfig.m_LabelLength = 200;//30mm * 32 1mm=32��
	s_PrintrConfig.m_BarPaGap = 2;////3mm * 32 1mm=32��
	//s_PrintrConfig.m_PE_LabValue_L ֽ���ж�ֵ �����Լ�����Զ�����
	//s_PrintrConfig.m_PE_LabValue_H
	#ifdef PRINTER_LABEL
	s_PrintrConfig.m_PrintLabFlage = LABEL_PR_EN;//����Ϊ��ǩ��ӡ
	#endif

	s_PrintrConfig.m_HotLineTOPD = 6 ; //�����ߵ���������λ��
	s_PrintrConfig.m_HotLineTOOUT = 9;//6;//7 ;//�����ߵ���ֽ�ڵ�λ��	
	
	#ifdef RD_TH
	s_PrintrConfig.m_HotLineTOOUT = 20;//�����ߵ���ֽ�ڵ�λ��
	#endif


	#ifdef RD_D20
	s_PrintrConfig.m_HotLineTOPD = 13 ; //�����ߵ���������λ��
	s_PrintrConfig.m_HotLineTOOUT = 9;//6;//7 ;//�����ߵ���ֽ�ڵ�λ��	
	#endif


	#ifdef RD_TYPE_D30
	s_PrintrConfig.m_HotLineTOPD = 8 ; //�����ߵ���������λ��
	s_PrintrConfig.m_HotLineTOOUT = 7;//6;//7 ;//�����ߵ���ֽ�ڵ�λ��	
	#endif

	#ifdef PRINTER_BUFF_RAM
#ifdef DEBUG    //4th Log
	s_PrintrConfig.m_ReceiveBuffrWor = RECEIVE_RAM;
#else
	s_PrintrConfig.m_ReceiveBuffrWor = RECEIVE_RAM;//RECEIVE_FLASH;
#endif	
	#endif

	#ifdef PRINTER_BUFF_FLASH
	s_PrintrConfig.m_ReceiveBuffrWor = RECEIVE_FLASH;//RECEIVE_FLASH;
	#endif
	s_PrintrConfig.m_CharType = TYPE_CHINESE;//Ĭ�����Ļ���
	#ifdef PRINTER_ENGLISH
	s_PrintrConfig.m_CharType = TYPE_ENGLISH;//Ĭ��Ӣ�Ļ���
	#endif
	s_PrintrConfig.m_PrintEndFeed = 0;//Ĭ�ϲ���ֽ
	s_PrintrConfig.m_PrintEnCode = 0;//Ĭ�ϲ�����
	
	
	 s_PrintrConfig.m_PE_LabValue_H = 20;
	
	s_PrintrConfig.m_Delayms_End = 2;
	s_PrintrConfig.m_Delayms_Head = 10;	

#ifdef DEBUG	//5th log
	MyPrintf("In_PrinterConfig \r\n");
	Before_PrinterCOnfig();
#endif
	
}
/****************************************************************************
* ��������SavePrinterConfig()
* ��  �ܣ���ӡ��������ʼ��
*
* ˵  ����
****************************************************************************/
#if 0
void SavePrinterConfig(void)
{
	short i;
	Buffer_writer_I = &(s_ListParmeter_B.m_ListBuffer[700]);//����ָ��λ��
	p_PrCon = &s_PrintrConfig.m_InterFace;

	for(i=0;i<128;i++)
	{
		Buffer_writer_I[i] = 0;
	}
	Buffer_writer_I[0] = CompileTime[0] << 8;
	Buffer_writer_I[0] |= CompileTime[1];
	Buffer_writer_I[1] = CompileTime[3] << 8;
	Buffer_writer_I[1] |= CompileTime[4];


	for(i=0;i< CONFIG_PAR_LENGTH;i++)
	{
		Buffer_writer_I[i+2] = p_PrCon[i];
	}
	ERASE_4K(DL_PRINTER_PAR_ADDR);
	AT91F_DataFlashPageWrite_NE(DL_PRINTER_PAR_ADDR,Buffer_writer_I);//д������


}
#endif
void SavePrinterConfig(void)
{
	char mbuf[64];
#ifdef 	DEBUG 	
			MyPrintf("mbuf_Values_In_SaveConfig\r\n");
			for(int k=0; k<64; k++)
			{
				 MyPrintf("%X ",mbuf[k]);
			}
			MyPrintf("\n");
#endif		
	memset(mbuf,0,64);
	strcpy(mbuf,(char*)CompileDate);
	strcat(mbuf,(char*)CompileTime);
#ifdef 	DEBUG 	
			MyPrintf("mbuf_Values_In_SaveConfigAfterD&T\r\n");
			for(int k=0; k<64; k++)
			{
				 MyPrintf("%X ",mbuf[k]);
			}
			MyPrintf("\n");
#endif			
	s_PrintrConfig.m_CRC = Cal_CRC16((unsigned char*)mbuf,strlen(mbuf));
	PRINTER_PDL.SYS._SavePrinterConfig((unsigned char*)&s_PrintrConfig,sizeof(PrintrConfig));
#ifdef DEBUG	//5th log
	MyPrintf("In_SAVEConfig \r\n");
	Before_PrinterCOnfig();
#endif	
}

void ReadPrinterConfig(void)
{
	short i;//,j;
	unsigned char *p_con;
	PRINTER_PDL.SYS._ReadPrinterConfig((unsigned char*)&s_PrintrConfig,sizeof(PrintrConfig));
	p_con = (unsigned char*)&s_PrintrConfig;
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)
	for(i=0;i<sizeof(PrintrConfig);i++)
	{	
		printf("%02x ",p_con[i]);
	}
	printf("\r\n");	
#endif	
}

#ifndef DEBUG  // //Paper feed issue finding (Kajal:13 mar 2026 14:55)
void Before_PrinterCOnfig(void)
{
	MyPrintf("m_CRC=%X\r\n",s_PrintrConfig.m_CRC);
	
	MyPrintf("m_InterFace=%X\r\n",s_PrintrConfig.m_InterFace);//��ӡ�������ӡ��ڱ�־0

	MyPrintf("m_CharSpace=%X\r\n",s_PrintrConfig.m_CharSpace);//�ּ��1
	MyPrintf("m_ChineseLib=%X\r\n",s_PrintrConfig.m_ChineseLib);//�����ֿ����� GBK GB2312  2
	MyPrintf("m_ChineseFont=%X\r\n",s_PrintrConfig.m_ChineseFont);//������������3
	MyPrintf("m_DefaultChar=%X\r\n",s_PrintrConfig.m_DefaultChar);;//Ĭ�ϴ�ӡ�ַ�4
	MyPrintf("m_DefaultChinese=%X\r\n",s_PrintrConfig.m_DefaultChinese);//Ĭ�Ϻ���5
	MyPrintf("m_PrintDir=%X\r\n",s_PrintrConfig.m_PrintDir);//��ӡ����6
	MyPrintf("m_HoriZoomOut=%X\r\n",s_PrintrConfig.m_HoriZoomOut);//����Ŵ���7
	MyPrintf("m_VertZoomOut=%X\r\n",s_PrintrConfig.m_VertZoomOut);//����Ŵ���8
	MyPrintf("m_Liftpos=%X\r\n",s_PrintrConfig.m_Liftpos);//��ӡ������9
	MyPrintf("m_Righttpos=%X\r\n",s_PrintrConfig.m_Righttpos);//��ӡ������10 A
	MyPrintf("m_BaudRate=%X\r\n",s_PrintrConfig.m_BaudRate);//��ӡ�����ڻ���Ĭ�ϲ�����11 B
	MyPrintf("m_SoftwarePart=%X\r\n",s_PrintrConfig.m_SoftwarePart);//��������12 C
	MyPrintf("m_HotDeep=%X\r\n",s_PrintrConfig.m_HotDeep);//�������13 D
	MyPrintf("m_PrintSub=%X\r\n",s_PrintrConfig.m_PrintSub);//��ӡϸ�ֶ�14 E

	MyPrintf("m_HotLineTOPD=%X\r\n",s_PrintrConfig.m_HotLineTOPD);//15 F �����ߵ�ȱֽ���ľ��� ��mmΪ��λ 8mm
	MyPrintf("m_HotLineTOOUT=%X\r\n",s_PrintrConfig.m_HotLineTOOUT);//16 10 �����ߵ���ֽ�ڵľ��� ��mmΪ��λ 5mm
	MyPrintf("m_PrintLabFlage=%X\r\n",s_PrintrConfig.m_PrintLabFlage);//17 11 ��ǩ��ӡ��־
	MyPrintf("m_LabelWide=%X\r\n",s_PrintrConfig.m_LabelWide);//18 12��ǩֽ���� ��mmΪ��λ 56mm
	MyPrintf("m_LabelLength=%X\r\n",s_PrintrConfig.m_LabelLength);//19 13��ǩֽ���� ��mmΪ��λ 30mm
	MyPrintf("m_BarPaGap=%X\r\n",s_PrintrConfig.m_BarPaGap);//20 14 ��ǩֽ��
	MyPrintf("m_PE_LabValue_L=%X\r\n",s_PrintrConfig.m_PE_LabValue_L);//21 15�����������Ʒ�ֵ
	MyPrintf("m_PE_LabValue_H=%X\r\n",s_PrintrConfig.m_PE_LabValue_H);//22 16�����½����Ʒ�ֵ
	MyPrintf("m_ReceiveBuffrWor=%X\r\n",s_PrintrConfig.m_ReceiveBuffrWor);//23 17���ô�ӡ����������־
	MyPrintf("m_LineSpace=%X\r\n",s_PrintrConfig.m_LineSpace);//24 18���ô�ӡĬ���м��
	MyPrintf("m_CharType=%X\r\n",s_PrintrConfig.m_CharType);//25 19 ������ӡ����,���ֻ��ͻ� Ӣ�Ļ���
	MyPrintf("m_PrintEndFeed=%X\r\n",s_PrintrConfig.m_PrintEndFeed);//26 1A ��ӡ��ɺ���ǰ��ֽ
	MyPrintf("m_PrintEnCode=%X\r\n",s_PrintrConfig.m_PrintEnCode);//27 ����
	MyPrintf("m_Delayms_Head=%X\r\n",s_PrintrConfig.m_Delayms_Head);//28 1C��ʱ�ȴ�
	MyPrintf("m_Delayms_End=%X\r\n",s_PrintrConfig.m_Delayms_End);

}
#endif

#ifdef DEBUG_BT_MESSAGE_ENABLE

void BT_CONFIGURATION_DATA(void)
{
//	s_PrintParameters.m_PrintDir = PRINT_DIRECT_FX;   //----> This cause print reverse
	MyPrintf("m_ReceiveBuffrWor=%X\r\n",s_PrintParameters.m_ReceiveBuffrWor);//��������buffer �жϱ�־
	MyPrintf("m_InterFace=%X\r\n",s_PrintParameters.m_InterFace);//��ӡ�������ӡ��ڱ�־0
	MyPrintf("m_positions=%X\r\n",s_PrintParameters.m_positions);//��ӡͷ����
	MyPrintf("m_Score_NOR=%X\r\n",s_PrintParameters.m_Score_NOR);//���²໮��
	MyPrintf("m_ChiRepertoire=%X\r\n",s_PrintParameters.m_ChiRepertoire);//ѡ��16x16����12x12���ּ�
	MyPrintf("m_PrHeadHottime=%X\r\n",s_PrintParameters.m_PrHeadHottime);//��ӡͷ����ʱ��
	MyPrintf("m_CurMotoRunTime=%X\r\n",s_PrintParameters.m_CurMotoRunTime);//���ݵ�ѹ�õ���ǰ�������ʱ��
	MyPrintf("m_CurMotoPWM=%X\r\n",s_PrintParameters.m_CurMotoPWM);//�õ���ǰ��ѹ���PWMֵ
	MyPrintf("m_CurFreeTime=%X\r\n",s_PrintParameters.m_CurFreeTime);//�õ���ǰ��ѹ����ֽ����ʱ��
	MyPrintf("m_VolTemAdd=%X\r\n",s_PrintParameters.m_VolTemAdd);
	MyPrintf("m_VolTemSubb=%X\r\n",s_PrintParameters.m_VolTemSubb);

	MyPrintf("m_Prstate=%X\r\n",s_PrintParameters.m_Prstate);//��ӡ��״̬ �ڴ�ӡ��/��ӡ���/��ӡ��ȱֽ/��ӡ���쳣
	MyPrintf("m_PageLength=%X\r\n",s_PrintParameters.m_PageLength);//��ӡҳ��
	MyPrintf("m_Pagecount=%X\r\n",s_PrintParameters.m_Pagecount);//��ӡҳ��������
	MyPrintf("m_PrintDir=%X\r\n",s_PrintParameters.m_PrintDir);//��ӡ����,�����ӡ�����ӡ  *****
	MyPrintf("m_Liftpos=%X\r\n",s_PrintParameters.m_Liftpos);//��ӡ������   *****
	MyPrintf("m_Righttpos=%X\r\n",s_PrintParameters.m_Righttpos);//��ӡ������
	MyPrintf("m_LineSpace=%X\r\n",s_PrintParameters.m_LineSpace);//��ӡ���м��
	MyPrintf("m_CharSpace=%X\r\n",s_PrintParameters.m_CharSpace);//��ӡ���ּ��
	MyPrintf("m_HoriZoomOut=%X\r\n",s_PrintParameters.m_HoriZoomOut);//����Ŵ���
	MyPrintf("m_VertZoomOut=%X\r\n",s_PrintParameters.m_VertZoomOut);//����Ŵ���
	MyPrintf("m_RotDegree=%X\r\n",s_PrintParameters.m_RotDegree);//�ַ���ת�Ƕ�       ***
	MyPrintf("m_CharRepertoire=%X\r\n",s_PrintParameters.m_CharRepertoire);//�ַ���ѡ�� 0 - 15 �ַ���ѡ��
	MyPrintf("m_CharType=%X\r\n",s_PrintParameters.m_CharType);//�ַ����ͺ��� �ַ�ѡ��
	MyPrintf("m_ChineseCharType=%X\r\n",s_PrintParameters.m_ChineseCharType);//�ַ����ͺ��� �ַ�ѡ��
	MyPrintf("m_boldface=%X\r\n",s_PrintParameters.m_boldface);//�Ӵ�

	MyPrintf("m_Charlist=%X\r\n",s_PrintParameters.m_Charlist);//С�ַ�����
	MyPrintf("m_AlignUPDown=%X\r\n",s_PrintParameters.m_AlignUPDown);//���¶��� ���λ��ʾ���¶���.1�¶��� 0�϶���   ***
	MyPrintf("m_alignType=%X\r\n",s_PrintParameters.m_alignType);//������ ���뷽ʽ
	MyPrintf("m_Inverse=%X\r\n",s_PrintParameters.m_Inverse);//����    ****
	MyPrintf("m_TabCount=%X\r\n",s_PrintParameters.m_TabCount);//ˮƽ���������
//	MyPrintf("m_ReceiveBuffrWor=%X\r\n",m_TabPos[20]);//ˮƽ���ֵ��
	MyPrintf("m_QRZoom=%X\r\n",s_PrintParameters.m_QRZoom);
}

#endif



/****************************************************************************
* ��������ConfigToPrinter()
* ��  �ܣ����ô�ӡ��
*
* ˵  ����
****************************************************************************/
void ConfigToPrinter(void)
{

	//s_PrintrConfig.m_InterFace = 0;//�����̶��ӿڷ�ʽ

	s_PrintParameters.m_CharSpace =	s_PrintrConfig.m_CharSpace;//�ּ��Ĭ��Ϊ0
	//s_PrintrConfig.m_ChineseLib = TYPE_GB2312;//Ĭ�Ϲ���һ����

	//s_PrintrConfig.m_ChineseFont = PRINTTYPE_24;//Ĭ��24�������

	s_PrintParameters.m_CharRepertoire = s_PrintrConfig.m_DefaultChar;// = TYPE_ASC12X24;//Ĭ�ϴ�ӡ�ַ�
	s_PrintParameters.m_ChineseCharType = s_PrintrConfig.m_DefaultChinese;// = TYPE_CHIN24X24;//Ĭ�ϴ�ӡ����


	s_PrintParameters.m_PrintDir = s_PrintrConfig.m_PrintDir;// = PRINT_DIRECT_NOR;//��ӡ����ӡ���� ̨ʽ ���

	s_PrintParameters.m_HoriZoomOut = s_PrintrConfig.m_HoriZoomOut;// = 1;//Ĭ�Ϻ���Ŵ���
	s_PrintParameters.m_VertZoomOut = s_PrintrConfig.m_VertZoomOut;// = 1;//Ĭ������Ŵ���


	s_PrintParameters.m_Liftpos = s_PrintrConfig.m_Liftpos;//  = 0;//Ĭ�ϴ�ӡ������
	s_PrintParameters.m_Righttpos = s_PrintrConfig.m_Righttpos;// = 384;//Ĭ�ϴ�ӡ������

	//s_PrintrConfig.m_BaudRate = 0;//���ڻ��Ͳ�����



	g_ParTypeValue = PRINT_HEAD_LENGTH/s_PrintrConfig.m_SoftwarePart;//s_PrintrConfig.m_SoftwarePart = 4;//����������


	g_THDeep = s_PrintrConfig.m_HotDeep;// = 0;//���⸽�Ӽ������

	g_PrinterDip = s_PrintrConfig.m_PrintSub;// = 3;//��ӡ��ϸ�ֶ�



	s_PrintParameters.m_LineSpace = s_PrintrConfig.m_LineSpace;

	s_PrintParameters.m_CharType = s_PrintrConfig.m_CharType;

}

/****************************************************************************
* ��������PrinterParameterInt()
* ��  �ܣ���ӡ��������ʼ��
*
* ˵  ����
****************************************************************************/
 void  PrinterParameterInt(void)
 {
	int i;
	s_PrintParameters.m_AlignUPDown = 0x8000;//=1��ʾ�¶��� =1 means align down
	g_Char24_17 = 0;
	print_head_length = PRINT_HEAD_LENGTH;  //384
	s_PrintParameters.m_CharSpace = 0;//�ּ��Ĭ��Ϊ0  ?0 Default character spacing is 0

	s_PrintParameters.m_CharType = TYPE_CHINESE;//0x5A55///Ĭ��Ϊ0��ʾ��ӡ���Ǻ���,С��80�ı�ʾ��ӡ�����ַ� (The default is 0, indicating that the printed content is Chinese characters, and less than 80 indicates that the printed content is characters)
	s_PrintParameters.m_ChineseCharType = TYPE_CHIN24X24;//0x5009
	s_PrintParameters.m_CharRepertoire = TYPE_ASC12X24; //0x5F3A
	s_PrintParameters.m_Charlist = 1;//�����ӡANK�ַ�,Ĭ�ϴ�ӡ�ַ���1

	s_PrintParameters.m_HoriZoomOut = 1;//����Ŵ���Ϊ1
	s_PrintParameters.m_VertZoomOut = 1;//�����ӡ�Ŵ�Ϊ1

	s_PrintParameters.m_boldface = VALUE_DISABLE;//ȡ���Ӵ�ģʽ

	s_PrintParameters.m_Inverse = 0;//����Ϊ0������
 
	s_PrintParameters.m_Liftpos = 0;//���޵�λ��Ĭ��Ϊ��ʼλ��0
	s_PrintParameters.m_Righttpos = print_head_length;//��ӡ������

	s_PrintParameters.m_LineSpace = 6;//�м��Ĭ��Ϊ3

	s_PrintParameters.m_PageLength = 255;//Ĭ��Ϊ255  modification in page length as per issue of misalignment in printing data
	s_PrintParameters.m_Pagecount = 0;//��ӡҳ��������Ϊ0

	s_PrintParameters.m_positions = print_head_length;//��ӡ���ܴ�ӡ��λ��Ϊ��ӡͷ�ܹ���ӡ�ĵ���


	s_PrintParameters.m_PrintDir = PRINT_DIRECT_NOR;//����̨ʽ��ӡ����ӡ����

	s_PrintParameters.m_Prstate = 0;//��ӡ����ǰ״̬

	s_PrintParameters.m_RotDegree = 0;//��ת�Ƕ�Ĭ��Ϊ0��
	s_PrintParameters.m_alignType = 0;//�����
	for (i=0;i<20;i++)
	{
		s_PrintParameters.m_TabPos[i] = 0;//���ˮƽ���λ����СֵΪ1
	}
	s_PrintParameters.m_TabCount = 0;//ˮƽ���������Ϊ0

	s_CodeBarCon.m_BarHigh = 50;//����߶�Ĭ��50
	s_CodeBarCon.m_Barwide = 2;//����Ĭ��2
	s_CodeBarCon.m_CharSpace = 2;//�����ַ�������
	s_CodeBarCon.m_BarSpace = 0;
	g_DriverAFlag = 0;

	

	
	
	
	g_THDeep = 0;//Ĭ�����Ӽ������0
	g_ThType = 0;//��������
	g_SpeedChoice = 0;//ȡ���趨�ٶ�

	g_CodePage = 255;//0;
	g_InternationChar = 0;

	s_PrintParameters.m_QRZoom = 0x04;

	//�õ����ñ�
	ConfigToPrinter();
	g_0D0AHigh = 24;//
	g_HTCharSpace = 12;//���ݴ�ӡ���ַ�ȷ���ո����

	if(s_PrintrConfig.m_ChineseFont == PRINTTYPE_16)
	{
		g_0D0AHigh = 16;//
	}

	g_unicodeType = 0;//asc����
 }
extern unsigned short g_PowerVol;
/****************************************************************************
* ��������main()
* ��  �ܣ�������
*
* ˵  ����
RD_USART1_EN
****************************************************************************/
void LedRun(void);
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Stop timer driven printing with interrupts masked and pending IRQs cleared.
 * 2. De-energize the strobe and motor drive before resetting parser state.
 * 3. Discard the interrupted RAM job so it cannot resume after recovery.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
/*
 * Function name    : EMS_StopPrinter
 * Return Value     : None
 * Input Parameters : None
 * Local Variables  : l_primask
 * Global Variables : Receive_count, g_Receive_count, g_Order_count, parser and motor state
 * Description      : Stops active printing and discards the interrupted RAM job.
 *                    Timer interrupts must not own a line while parser state is reset.
 */
void EMS_StopPrinter(void)
{
    uint32_t l_primask = get_primask();
    __SETPRIMASK();
    PRINTER_PDL.SYS._SystemPrintIRQ_DIS();
    PRINTER_PDL.SYS._SystemPrintLineDat_DIS();
    DisableTimer(TIM3);
    NVIC_ICPR = (1U << TIM1_IRQn) | (1U << TIM2_IRQn) | (1U << TIM3_IRQn);
    PRINTER_PDL.SYS._STB_ALL_CLEAR();
    PRINTER_PDL.MOTO._MotoDisable();
    PRINTER_PDL.SYS._Drive_Power_DIS();
    s_PrinterMOTOPar.m_InFirstPrint = DISABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;
    s_PrinterMOTOPar.m_MutualFlag = DISABLE_VAR;
    s_PrinterMOTOPar.m_PrintLSbit = DISABLE_VAR;
    s_PrinterMOTOPar.m_PrintLSbit_f = DISABLE_VAR;
    s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrinterMOTOPar.m_MotoRun = DISABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;
    s_PrinterMOTOPar.m_MotoStep = 0U;
    Receive_count = 0U;
    g_Receive_count = 0U;
    g_Order_count = 0U;
    s_PrintOrderstr.m_DataFlag = 0U;
    s_PrintOrderstr.m_GetdataPos = 0U;
    g_BufferSwitch = 0U;
    g_PrintStatusReg = 0U;
    if (!l_primask)
    {
        __RESETPRIMASK();
    }
}
#endif

int Handler_main()
{
	unsigned char mbuf[64];
#ifdef PSF20_EMS_TEST_CODE_V1_0
	uint8_t l_printByte;
#endif
	unsigned int i;
	unsigned int POWER_ON_Counter;
	 
	//This logic is used to press and hold power key for certain interval of time and then turn ON the printer(Tested: Kajal -->27 JAN 2026)
	if(PRINTER_PDL.SYS._GetKey_POW())
	{
		Power_off(); 
	}
	
	g_BatDisCount= 0;
	g_BatDisCount= 0;
	g_PowerFlag = 0;

		g_PowerVol = PRINTER_PDL.ADC._GetDriveVoltage();
	#ifdef EMS_VENDOR_TEST_CODE   //Modification for EMS vendor Test Code (Kajal: 08/12/2025)
		LED_PowerON_Status();   
		Delay1ms(50);
	#endif

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Guided startup leaves the buzzer silent for EMS_Init.
 * 2. Retain the original startup tone for every other build.
 * 3. Avoid delaying guided startup with a legacy sound pattern.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
		PRINTER_PDL.SYS._BEEP_DIS();
#else
		PRINTER_PDL.SYS._BEEP_EN();
		Delay1ms(100);			
		PRINTER_PDL.SYS._BEEP_DIS();
		Delay1ms(100);			
		PRINTER_PDL.SYS._BEEP_EN();
		Delay1ms(100);			
		PRINTER_PDL.SYS._BEEP_DIS();
		Delay1ms(100);	

	PRINTER_PDL.SYS._LED_Stauts_OFF();
	
	PRINTER_PDL.SYS._LED_Power_ON();
#endif

	while( PRINTER_PDL.SYS._GetKey_POW() == 0) //Scope of code optimization
	{			
			g_PowerVol = PRINTER_PDL.ADC._GetDriveVoltage();	
			PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��		
	}
	
	g_BatDisCount= 0;
	g_BatDisCount= 0;
	
		PRINTER_PDL.SYS._WDG_ReloadCounter();
	
	g_PowerFlag = 0xA5E3;
			
	
//***********ϵͳ��ʼ��**********************
	g_ConfigRCC = 8;
	g_CutterErr = 0;
g_LabPrintEndF = 0;
	g_BarCodeDegree = 0;
	g_BarCharHigh = 24;

#ifdef DEBUG	
	Before_PrinterCOnfig();
#endif	
	
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE	 //ReadPrinterConfig() is commented out, as saving printer configuration to flash is not required so Read configuration not required and the paper feed issue is resolved. 
	//ReadPrinterConfig();
#endif

#ifdef DEBUG		
	Before_PrinterCOnfig();
#endif

#ifdef 	DEBUG 	
MyPrintf("\r\nBefore Memset_mBufValues:\r\n");
			for(int k=0; k<64; k++)
			{
				 MyPrintf("%X ",mbuf[k]);
			}
			MyPrintf("\n");
#endif

	memset(mbuf,0,64);
	
#ifdef 	DEBUG 	
			MyPrintf("\r\nPowerON_mbuf_Values\r\n");
			for(int k=0; k<64; k++)
			{
				 MyPrintf("%X ",mbuf[k]);
			}
			MyPrintf("\n");
#endif	
	
	strcpy(mbuf,(char*)CompileDate);
	strcat(mbuf,(char*)CompileTime);

#ifdef 	DEBUG
			MyPrintf("\r\nCompileDate:%s & -->%X \r\n",CompileDate,CompileDate);
			MyPrintf("\r\nCompileTime:%s & -->%X \r\n",CompileTime,CompileTime);
			MyPrintf("\r\nmbuf_Values_After Date & Time function\r\n");
			
			for(int k=0; k<64; k++)
			{
				 MyPrintf("%X ",mbuf[k]);
			}
			MyPrintf("\n");
#endif
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE      //SavePrinterConfig() is commented out, as saving printer configuration to flash is not required and the paper feed issue is resolved. 
#ifdef DEBUG	
		MyPrintf("-------------Before Configuration:--------------\r\n");
		Before_PrinterCOnfig();
#endif
  s_PrintrConfig.m_CRC = Cal_CRC16((unsigned char*)mbuf,strlen(mbuf));
	PrinterConfigInt();
#ifdef DEBUG	
		MyPrintf("-------------After Configuration:--------------\r\n");
		Before_PrinterCOnfig();
#endif	

#endif
	i = Cal_CRC16((unsigned char*)mbuf,strlen(mbuf));  //This calculate CRC of mbuf which store the date and time here
#ifdef 	DEBUG  //7th log  (Kajal: 14 mar 2026 11:27)
		 MyPrintf("\r\nCal_CRC=%X & m_CRC=%X\r\n",i,s_PrintrConfig.m_CRC);  
		//8th Log (Paper Feed solution) 
		 
#endif
#ifdef PF_ISSUE_SOLUTION_CR2_RELEASE   //C2_Release:SOlution of paper Feed Issue (14 mar 2026 --> 17:43)
		 PRINTER_PDL.SYS._WDG_ReloadCounter();
		 
		 PrinterConfigInt();
		 PRINTER_PDL.SYS._WDG_ReloadCounter();
		 SavePrinterConfig();
#else
/*	if(i != s_PrintrConfig.m_CRC)
	{
		PRINTER_PDL.SYS._WDG_ReloadCounter();
		//�޲���������Ҫ��ʼ������
		//printf("init\r\n");
		PrinterConfigInt();
		PRINTER_PDL.SYS._WDG_ReloadCounter();
		SavePrinterConfig();
	}
	*/
#endif	
	
		PRINTER_PDL.SYS._WDG_ReloadCounter();
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE      //ReadPrinterConfig() is commented out, as saving printer configuration to flash is not required so Read configuration not required and the paper feed issue is resolved. 
	//ReadPrinterConfig();
#endif	
	//Manually Generate Paper Feed Issue
#ifdef DEBUG_ProcessMotoLineData
	MyPrintf("Manual_PF_Issue_Generated\r\n");
//	s_PrintrConfig.m_HotLineTOPD = 0xFFFF ; //�����ߵ���������λ��
//	s_PrintrConfig.m_HotLineTOOUT = 0xFFFF;//6;//7 ;//�����ߵ���ֽ�ڵ�λ��	
//	s_PrintrConfig.m_PrintLabFlage = 0xFFFF;
//	s_PrintrConfig.m_LabelWide = 0xFFFF;
//	s_PrintrConfig.m_LabelLength=0xFFFF;
//	s_PrintrConfig.m_BarPaGap=0xFFFF;
//	s_PrintrConfig.m_PE_LabValue_L=0xFFFF;
//	s_PrintrConfig.m_PE_LabValue_H=0xFFFF;
//	s_PrintrConfig.m_ReceiveBuffrWor=0xFFFF;
//	s_PrintrConfig.m_LineSpace=0xFFFF;
//	s_PrintrConfig.m_CharType=0xFFFF;
//	s_PrintrConfig.m_PrintEndFeed=0xFFFF;
//	s_PrintrConfig.m_PrintEnCode=0xFFFF;
//	s_PrintrConfig.m_Delayms_Head=0xFFFF;
//	s_PrintrConfig.m_Delayms_End= 0xFFFF;
	
	Before_PrinterCOnfig();
#endif

	//*****************ϵͳ����*******************************
	g_Receive_count = 0;//����ջ��������
	Receive_count = 0;//����ռ�����
	g_Order_count = 0;//���ȡ���Ĵ���

	PrinterCore = PrinterCore_RAM;
#ifdef 	DEBUG_CODE_L1
		 MyPrintf("PrntrCore=%x\r\n",PrinterCore);     
#endif	
	p_OcAndGDAdr = &g_Order_count ;//���ݻ�����buffer λ��ƫ���� g_GetDataFromFlashAddr
	p_REAndSAcount = &Receive_count; //�������ݼĴ���g_InterFaceBufferCount
	p_SaveDrREcount = &g_Receive_count;//�������ݵ�ƫ���� g_SaveDataOffset

	g_PaperType = s_PrintrConfig.m_InterFace;
	g_ProFuncValue = 0;
	g_CurveCountFlag = 0;

	g_DetPaperNoprint = 0;
	g_NotStbFlag = 0;
	g_DetPaperGapSpace = 0;

	g_ProFuncValue = 0;
	g_CurveCountFlag = 0;
	g_ProFlagVelue = 0xaa00;



	g_receiveFlage = 0;
	#ifdef PRINTER_AND_USB
	//USB ����ģ��
//	PRINTER_PDL.USB._Init_Fun();	
	//Delay1ms(100);
	#endif
	
	#ifdef RD_TYPE_SERIAL

	FlowFlag = s_PrintrConfig.m_BaudRate;

	#ifdef  SWITCH_BAUD
		ReadSwStatus();
	#endif
	FlowFlag = 0x0A;
	//��ʼ������
	#ifdef RD_USART1_EN
	PRINTER_PDL.RS232._Init_Fun(FlowFlag);
	#endif
	#ifdef RD_USART0_EN
	PRINTER_PDL.TTL._Init_Fun(FlowFlag);
	#endif
	#ifdef RD_USART3_EN
	PRINTER_PDL.TTL._Init_Fun(FlowFlag);
	#endif



	#endif



	PRINTER_PDL.ADC._GPIO_Init_Fun(4);
//***************************************

 g_printChar = 0;

//***************************************


gTimer_Print = 60000;

	PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��



//	WRDI();

 	g_PrinterDip = 3;//Ĭ��4��һ����
 //	g_PrinterDip = 1;//Ĭ��2��һ����


 	g_cruvefalg = 0xAAAA;
 	for(i=0;i<20;i++)
 	{
 		g_cruve_arry[i] = 0;
	}

	Erase_Sector = 0x300000; // ����ͼ�����������ȶԳ�ʼֵ

	g_DetPaperValueFlag = 0xA5EF;
	g_DetPV_Count = 0;


//******************************************
	g_Receive_count = 0;//����ջ��������
	Receive_count = 0;//����ռ�����
	g_Order_count = 0;//���ȡ���Ĵ���

	g_SaveDataToFlashAddr = ADDRPRO_OR;
	g_GetDataFromFlashAddr = ADDRPRO_OR;
	g_SaveDataOffset = 0;
	g_GetDataOffset = 0;
	g_InterFaceBufferCount = 0;
	Order_Erase_Sector = 0x300000;// ���ô�ӡ����洢�����ȶԳ�ʼֵ

	g_DumpReceiveFlage = 0;

//	g_DumpReceiveFlage = 0xAAAA;

	g_BufferSwitch = 0;//��ʼ����ӡ�������л���־
	g_0D0AFlag =0;//��0d 0a��־
	g_dotSwitch = 0;//Ԥ����
	s_PrintOrderstr.m_DataFlag = 0;//����ֶ���ӡ��־
	s_PrintOrderstr.m_GetdataPos = 0;//����ֶ���ӡ������
	//=====��ӡ������ʼ��
		g_TMIndex = PRINTER_PDL.SYS._GetCurTemperatureLevel();		

		g_CurrentVol = PRINTER_PDL.SYS._GetCurVoltageLevel();	
	PrinterParameterInt();
	//������������ֻ���ϵ�����һ��
	s_PrintParameters.m_ReceiveBuffrWor =  s_PrintrConfig.m_ReceiveBuffrWor;//���ô�ӡ��������־

	s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;//��ӡ��ͣ��
	s_PrinterMOTOPar.m_MutualFlag = DISABLE_VAR;//ȡ���л���־
	s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;//ֹͣ��ӡ��ֹ
#ifdef DEBUG  //2nd Log
     MyPrintf("1_m_MutualFlag=%X\r\n",s_PrinterMOTOPar.m_MutualFlag);
		 MyPrintf("Stop_PrintEN=%X\r\n",s_PrinterMOTOPar.m_StopPrint);  
#endif
	g_PaperRunToOut = 8000;

	g_PE_Standard = 300;//������ֽʱAD�������ֵ

	
	//���ô�ӡ������
	PRINTER_PDL.SYS._PeripheralVcc_EN();
	PRINTER_PDL.SERVICE._PrinterIdle();

	PRINTER_PDL.SYS._LED_Stauts_OFF();


	PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
	//======���ô�ӡ��������=================================
//	s_PrintParameters.m_ReceiveBuffrWor = RECEIVE_RAM;//RECEIVE_FLASH;

//	if(s_PrintParameters.m_ReceiveBuffrWor == RECEIVE_FLASH)
//	{
//		PrinterCore = PrinterCore_Flash;//�õ�ȡ�����ָ��
//		p_OcAndGDAdr = &g_GetDataFromFlashAddr ;//g_Order_count
//		p_REAndSAcount = &g_InterFaceBufferCount; //Receive_count
//		p_SaveDrREcount = &g_SaveDataOffset;//�������ݵ�ƫ���� g_Receive_count
//	}
//	else
	{
		PrinterCore = PrinterCore_RAM;
		p_OcAndGDAdr = &g_Order_count ;//���ݻ�����buffer λ��ƫ���� g_GetDataFromFlashAddr
		p_REAndSAcount = &Receive_count; //�������ݼĴ���g_InterFaceBufferCount
		p_SaveDrREcount = &g_Receive_count;//�������ݵ�ƫ���� g_SaveDataOffset
	}

		g_PowerVol = PRINTER_PDL.ADC._GetDriveVoltage();	
	
		g_TMIndex = PRINTER_PDL.SYS._GetCurTemperatureLevel();		

		g_CurrentVol = PRINTER_PDL.SYS._GetCurVoltageLevel();


		s_PrintParameters.m_CurMotoRunTime = VolRUNTime[g_CurrentVol] - 100;//�õ���ǰ��ѹ�������ʱ��
		s_PrintParameters.m_PrHeadHottime = VolTHSTB[g_CurrentVol] - 100;//�õ�����ֵ
		if(s_PrintrConfig.m_SoftwarePart == 2)
		{
			s_PrintParameters.m_PrHeadHottime = VolTHSTB_2[g_CurrentVol];//�õ�����ֵ
		}				
		s_PrintParameters.m_CurMotoPWM = VolRUNPWM[g_CurrentVol] - 100;//�õ���ǰ��ѹ���PWMֵ
		s_PrintParameters.m_CurFreeTime = VolFreeTime[g_CurrentVol];//�õ���ǰ��ѹ����ֽ����ʱ��	
		
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
			printf("Vol:%d\r\n",g_PowerVol);	
#endif		
//// MyPrintf("ss---%d\r\n",g_TMIndex);

	//======�����ӡԤ����=================================
	for(i=0;i<BUFFER_SHORT_LENGTH;i++)
	{
		g_ListTable[i] = 0;
	}
	for(i=0;i<1000;i++);
	g_ListSaveToFlashCount = 0;
	g_ListPrintFinish = 0;
	g_ListControlFor = 0;
	g_PrintListOrNorm = 0;//����ӡ����
	//=======================================
	g_SelfRunFlag = 0;//�Լ����б�־����


	//g_PaperOutAD = PRINTER_PDL.ADC._GetRefPhotoelectric();
	
	g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
	g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();
	



	
	#ifdef RD_TYPE_PARALLEL
	//��ʼ������
	//�ø�æ�ź�,�Է��ⲿ�ӿ����ӵ��ͻ��豸��,�ⲿ�豸���������󴥷�IRQ�ź�
	PRINTER_PDL.PARALLEL._SetBusy();
	PRINTER_PDL.PARALLEL._ClearOE();
	PRINTER_PDL.PARALLEL._ClearACK();
	PRINTER_PDL.PARALLEL._ClearOE();
	PRINTER_PDL.PARALLEL._ClearACK();
	PRINTER_PDL.PARALLEL._ClearOE();
	PRINTER_PDL.PARALLEL._ClearACK();
	PRINTER_PDL.PARALLEL._ClearOE();
	PRINTER_PDL.PARALLEL._ClearACK();
	
	
	PRINTER_PDL.PARALLEL._SetOE();
	PRINTER_PDL.PARALLEL._SetACK();
	PRINTER_PDL.PARALLEL._Init_Fun();
	PRINTER_PDL.PARALLEL._ClearPE();//���õ�ǰ��ӡ����ֽ
	PRINTER_PDL.PARALLEL._ClearBusy();
	#endif	
	
	


#ifdef	WIN10_DRIVE
	g_DriverAFlag = 0xaaaa; 

#endif

    g_PaperRunToOut = 8000;//s_PrintrConfig.m_LabelLength + (s_PrintrConfig.m_BarPaGap /2 );
	//=======================================

	
//	while(1)
//	{
//		PRINTER_PDL.SYS._WDG_ReloadCounter();
		
//		while(PRINTER_PDL.SYS._GetKey_LF() == 0)
//		{
//			PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
//		

//			{//��ͨ��ӡ��ֽģʽ
//					PRINTER_PDL.SYS._Drive_Power_EN();
//					PRINTER_PDL.MOTO._MotoRun_RW(&g_MotoAll,500);
//					PRINTER_PDL.SYS._Drive_Power_DIS();
//			}
//				
//			
//		}GetDETPaper
//	g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
//	g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();		
//		Delay1ms(1000);			
//		// MyPrintf("GetPaper:%d\r\n",GetPaper());
//		// MyPrintf("GetDETPaper:%d\r\n",GetDETPaper());
//		
//	}	
	for(i=0;i<32;i++)
	{
		Delay1ms(2);
		SetFreValue(PRINTER_PDL.SYS._PaperGapDet());
	}
		g_pinrtStb =	CalStbTime();		
#ifdef DEBUG_CODE_L1
    MyPrintf("g_pinrtStb=%X\r\n",g_pinrtStb);
#endif	
	/*
	 * Change Annotation
	 * Author       : Mukesh Jat
	 * Change Type  : Modification
	 * Date         : 30-12-2026
	 *
	 * Logic Explanation:
	 * 1. Disable LF-triggered dump and production self-test in guided mode.
	 * 2. Preserve the complete shortcut for non-guided builds.
	 * 3. Keep guided input inside the EMS sequence.
	 */
	#ifndef PSF20_EMS_TEST_CODE_V1_0
	if(PRINTER_PDL.SYS._GetKey_LF() == 0)
	{
		Delay1ms(100);
		if(PRINTER_PDL.SYS._GetKey_LF() == 0)
		{
			
			
			#ifdef PRINTER_AND_USB
			PRINTER_PDL.USB._ReceiveNBytes = PUSB_Dump_ReceiveNBytes;
			#endif
			
			#ifdef RD_TYPE_PARALLEL
			PRINTER_PDL.PARALLEL._EXTInterruptIRQHandler = PARALLEL_DUMP_ReceiveNBytes;
			#endif			
			
			//��ӡ�Լ�ʹ��FLASH�洢,dunmpģʽ�洢�������Ƚϴ�
//				// MyPrintf("Star.....Selftest.....\r\n");
			//g_PaperType = 1;//�Լ촦��Ϊ����ֽ
		//	SysTick_Init();
			//g_PaperType = 1;//�Լ촦��Ϊ����ֽ
		//PRINTER_PDL.BT._ReceiveNBytes = BT_ReceiveDumpNBytes;
			SetSelftestData();	 	

		}
	}
	#endif

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)
	printf("Star.....3..\r\n");
#endif	
	//=======================================

	/*
	 * Change Annotation
	 * Author       : Mukesh Jat
	 * Change Type  : Addition
	 * Date         : 30-12-2026
	 *
	 * Logic Explanation:
	 * 1. Initialize EMS after shared printer and sensor setup is complete.
	 * 2. Enter the foreground state machine before parser work begins.
	 * 3. Keep default and legacy startup ordering unchanged.
	 */
	#ifdef PSF20_EMS_TEST_CODE_V1_0
	EMS_Init();
	#endif

	while (1)
	{		

ProcessStart:
		/*
		 * Change Annotation
		 * Author       : Mukesh Jat
		 * Change Type  : Addition
		 * Date         : 30-12-2026
		 *
		 * Logic Explanation:
		 * 1. Refresh paper sensing before servicing an EMS prompt or verdict.
		 * 2. Call the state machine only at a fresh parser line boundary.
		 * 3. Preserve parser scheduling when guided mode is disabled.
		 */
		#ifdef PSF20_EMS_TEST_CODE_V1_0
		if (Receive_count != 0U)
		{
			g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
			g_LPSStatus = GetPaper();
			g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();
			PRINTER_PDL.SYS._WDG_ReloadCounter();
			if (EMS_RunTestSequence() != 0U)
			{
				continue;
			}
		}
		#endif
		__SETPRIMASK();
		g_PrintStatusReg = PRASE_PROCESS;  //Set status as Prase_Process with interrupt masked
		__RESETPRIMASK();
#ifdef DEBUG_CODE_L1
    MyPrintf("g_BufferSwitch=%X\r\n",g_BufferSwitch);
#endif		
		if(g_BufferSwitch != 0) //Selection of output buffer to use (one buffer for prints & other for parses next line)
			p_ListPrease = &s_ListParmeter_B;
		else
			p_ListPrease = &s_ListParmeter_A;
		HTCount = 0;
		//Initialize p_ListPrease field from s_PrintParameters
		p_ListPrease->m_PrintLineSpace = s_PrintParameters.m_LineSpace;
#ifdef DEBUG_ProcessMotoLineData 
		
#endif		
		p_ListPrease->m_HotTime = s_PrintParameters.m_PrHeadHottime;//�õ���ӡͷ�ļ���ʱ��
		p_ListPrease->m_PrintDir = s_PrintParameters.m_PrintDir;//�õ���ӡ�ķ���
		p_ListPrease->m_PrintLineHigh = 8;//Ĭ��һ�еĸ߶�Ϊ8; //Font height = 8 dots (Each printed character = 8 vertical rows)
		
			p_ListPrease->m_MapFlag = 0;
		p_ListPrease->m_PrinterDip	= g_PrinterDip;
		p_ListPrease->m_LableStopFlag = 0;
			p_ListPrease->m_ThType = 0;
		if(s_PrintParameters.m_boldface == VALUE_ENABLE)
		{
				p_ListPrease->m_ThType = 1;
		}
	
		p_ListPrease->m_MotoRunTime = g_SpeedChoice;//���ô�ӡ�������ٶ�
		p_ListDataDot = &(p_ListPrease->m_ListBuffer[0]);//�õ������������׵�ַ This array holds Raw dot data
		p_IndexListData = &(p_ListPrease->m_ListIndex[0]);//�õ������������׵�ַ This array hold each char starts
		if (p_ListPrease->m_PrintDir != PRINT_DIRECT_NOR)  //If printing direction not normal, mark an initial LIST_END in the index buffer
		{
			*p_IndexListData++= LIST_END;//���Ϊ��巽��������ʼλΪ����������ĩβ
		}
		//Initialize motor direction, feed flags, left/right positions using s_PrintParameters values
		p_ListPrease->m_MotoRunDir = MOTO_CLOCKWISE;//���ô�ӡ����ת Initialize motor direction
		p_ListPrease->m_LableFeedFlag = 0;   //Initialize feed flags
		p_ListPrease->m_LeftFreeDot = s_PrintParameters.m_Liftpos;
		g_CalcPrintPos = s_PrintParameters.m_Liftpos;//��ӡ���ݵ���ʼλ�� //initialize left/right position
		g_SavePrintPos = g_CalcPrintPos;
		m_SaverightPos = s_PrintParameters.m_Righttpos;//�õ�����
		g_alignType = s_PrintParameters.m_alignType;//�õ����뷽ʽ
		for(i=0;i<BUFFER_SHORT_LENGTH;i++) //Copy g_ListTable[] into p_ListPrease->m_LineProArry[]
		{
#ifdef DEBUG_CODE_L1
    MyPrintf("g_ListTable[%d]=%X\t",i,g_ListTable[i]);
#endif			
			p_ListPrease->m_LineProArry[i] = g_ListTable[i];
		}
		__SETPRIMASK();
		g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet(); //Update g_PaperOutAD (inside INT mask)
		__RESETPRIMASK();			
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Prevent ordinary output from overwriting guided EMS state.
 * 2. Keep voltage, charging and protection calculations active.
 * 3. Preserve this output in non-guided builds.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
		PrinterLPS();		//Called function (Low-prioritysensor handling function)
#endif

ProcessLoop:
		if (p_ListPrease->m_PrintDir != PRINT_DIRECT_NOR) //Compute m_UPDown based on print direction and alignment
		{
			if (s_PrintParameters.m_AlignUPDown == 0)
			{
				m_UPDown = 0x8000;
			}
			else
			{
				m_UPDown = 0;
			}
		}
		else
		{
			m_UPDown = s_PrintParameters.m_AlignUPDown;
		}
#ifdef DEBUG_CODE_L1
    MyPrintf("\r\nm_UPDown=%X\r\n",m_UPDown);
#endif			
		//m_OrderSave = g_Order_count;
		m_OrderSave = (*p_OcAndGDAdr);  //Order count
	//���� unicode��Ĵ���
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Internal jobs contain ASCII and line endings.
 * 2. Skip the production Unicode preprocessor.
 * 3. Read the next byte directly from RAM.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
	ProUnicodeChar();   //Pre-process unicode sequence 
#endif
		#ifdef PSF20_EMS_TEST_CODE_V1_0
		if (EMS_ReadPrintByte(&l_printByte) == 0U)
		{
			goto ProcessStart;
		}
		m_GetData = l_printByte;
		#else
		m_GetData = PrinterCore();//�õ���ӡ����   //IMP: fetch the next input byte from the active input source (RAM buffer / flash / USB / dump buffer).
		/*
		 * Change Annotation
		 * Author       : Mukesh Jat
		 * Change Type  : Modification
		 * Date         : 30-12-2026
		 *
		 * Logic Explanation:
		 * 1. Read guided bytes through the EMS-owned RAM accessor.
		 * 2. Restart the parser on an incomplete or cancelled read.
		 * 3. Preserve the original printer source in legacy builds.
		 */
		#endif // legacy flow
            //PrinterCore() returns one byte at a time
#ifdef DEBUG_CHAR_PRINTING
   // MyPrintf("\r\nm_GetData=%X\t\t From PrintCore\r\n",m_GetData);
#endif		
#ifdef DEBUG_CODE_L1
    MyPrintf("\r\nm_GetData=%X\t\t From PrintCore\r\n",m_GetData); 
#endif		
#ifdef PRINTER_PROTOCOL_9A9A
		if((m_GetData == 0x9A)||(m_GetData == 0x9D))
		{
			m_GetData = 0;
		}
#endif
#ifdef DEBUG_CODE_L1
    MyPrintf("g_DumpReceiveFlage=%X\r\n",g_DumpReceiveFlage);
#endif		
		
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Keep spaces in internal receipts.
 * 2. Exclude dump-mode byte processing.
 * 3. Retain the original dump behavior in other modes.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
		if(g_DumpReceiveFlage == 0xAAAA) //Dump receive flag suppression of spaces
		{
			if(m_GetData == 0x20)
			{
				if(g_SavePrintPos == g_CalcPrintPos)
				{
					m_GetData = 0;
				}
			}
		}
#endif
Process_In_Loop:
#ifdef DEBUG_CODE_L1
    MyPrintf("PILm_GetData=%X\r\n",m_GetData);
#endif		
		m_ProcessFlag = PROCESS_CONTINUE;//Ĭ��Ϊ����ȡ����
		/*
		 * Change Annotation
		 * Author       : Mukesh Jat
		 * Change Type  : Modification
		 * Date         : 30-12-2026
		 *
		 * Logic Explanation:
		 * 1. Accept printable 7-bit ASCII and CR/LF in guided mode.
		 * 2. Discard external command and special-data dispatch bytes.
		 * 3. Preserve the original parser completely for non-guided builds.
		 */
		#ifdef PSF20_EMS_TEST_CODE_V1_0
		if ((m_GetData >= 0x20) && (m_GetData <= 0x7E))
		{
			m_ProcessStatus = __PrcessCharCh();
		}
		else if ((m_GetData == 0x0A) || (m_GetData == 0x0D))
		{
			m_ProcessStatus = __OAOD_Order();
		}
		else
		{
			m_ProcessStatus = PROCESS_CONTINUE;
		}
		#else /* legacy flow */
		if(m_GetData > 0x1F) //If this true then its a printable character (check in ASCII table for 1F above this printed character)
		{ 
			m_ProcessStatus = __PrcessCharCh();  //Turns char into dot-maps and appends to buffer
#ifdef DEBUG_CHAR_PRINTING
   // MyPrintf("m_ProcessStatus=%X\r\n",m_ProcessStatus);
#endif				
		} //Process Finish ----> printing starts
		else //else it control byte and switch-case dispatches to handles for HT,LF/CR,Control codes, ESC/FS?GS?US commands etc
		{
			
			switch(m_GetData)
			{
				//case 0x03:{ m_ProcessStatus = __03_Order(); }break; //Э��
				case 0x09:{ m_ProcessStatus = __HT_Order(); }break; //ˮƽ��� 
				    //Horizontal Tab (Character '\t') ---->Move print position to next tab stop (e.g "ABC\tDEF") 
				case 0x0A:{ m_ProcessStatus = __OAOD_Order(); }break; //�س����� 
				    //Line Feed (character '\n') ---> Finish current raster line (e.g "[Printer Info]\n")
				case 0x0D:{ m_ProcessStatus = __OAOD_Order(); }break; //�س�����
			      //Carriage return (Character '\r') ---> Treated identically to LF in your firmware (e.g. "[Printer Info]\r\n")
				//	case 0x0E:{ m_ProcessStatus = __SO_Order(); }break; //˫����
				//case 0x0C:{ m_ProcessStatus = __FF_Order(); }break; //�ڱ�
				case 0x10:{ m_ProcessStatus = __DC0_Order(); }break; //
				    // Device control 0 ----> Cancel double width,Exit special print mode 
				case 0x12:{ m_ProcessStatus = __DC2_Order(); }break; //
				    //Device control 2 ---> Enable double width, Switch print mode
				//case 0x14:{ m_ProcessStatus = __DC4_Order(); }break; //�ָ�����
				//case 0x18:{ m_ProcessStatus = __18_Order(); }break; //ɾ��һ��
				case 0x1B:{ m_ProcessStatus = __ESC_Order(); }break; //����ESCָ��
				    //Escape ----> Start of ESC/POS-style command.Next bytes are parsed inside __ESC_Order()  
				case 0x1C:{ m_ProcessStatus = __FS_Order(); }break; //����FSָ��
				    //File Separator ---> Extended commands often used for Kanji mode,QR code data, Bitmap graphics
				case 0x1D:{ m_ProcessStatus = __GS_Order(); }break; //����GSָ��
				    //Group Separator ---> Barcode, QR code, Image printing, Advanced printer functions
				case 0x1F:{ m_ProcessStatus = __US_Order(); }break; //����USָ��
				    //Unit Separator ---> Rarely used, Vendor specific extensions
				default:
				m_ProcessStatus = __OrderReceive();
#ifdef DEBUG_CODE_L1
   // MyPrintf("Em_ProcessStatus=%X\r\n",m_ProcessStatus);
#endif				
			}
		}
		#endif

		if(m_ProcessStatus == PROCESS_START)
		{
#ifdef DEBUG_CHAR_PRINTING
		// MyPrintf((char *)"*12-PS\r\n");
#endif			
			goto ProcessStart; //Restart line init
		}
		else if(m_ProcessStatus == PROCESS_IN_LOOP)
		{
#ifdef DEBUG_CHAR_PRINTING
		// MyPrintf((char *)"*12-PIL\r\n");
#endif			
			goto Process_In_Loop; //stay parsing loop
		}
		else if(m_ProcessStatus == PROCESS_LOOP)
		{
#ifdef DEBUG_CHAR_PRINTING
		// MyPrintf((char *)"*12-PL\r\n");
#endif			
			goto ProcessLoop; //return to process loop (get another byte)
		}
		else if (m_ProcessStatus == PROCESS_CONTINUE)
		{
#ifdef DEBUG_CHAR_PRINTING
		// MyPrintf((char *)"*12-PC\r\n");
#endif			
			goto ProcessLoop; //return to process loop (get another byte)
		}
		else if (m_ProcessStatus == PROCESS_FINISH) //line finished; go to print execution block
		{  //Actual print execution
			//=========������Ҫ�ճ��Ŀյ�=================================
#ifdef DEBUG_CHAR_PRINTING
		// MyPrintf((char *)"*12-PF\r\n");
#endif
		g_BeepFlag = 0;//��ӡ��ʱ���÷�������  stop the beep

			if((g_THDeep & 0x8000) == 0)  //Compute m_HotTime adjusted by g_THDeep (a delta that can be +ve/-ve)
			{//Heating time calculation. This controls DOT darkness
				p_ListPrease->m_HotTime = s_PrintParameters.m_PrHeadHottime + g_THDeep;//�õ���ӡͷ�ļ���ʱ��
			}
			else
			{
				p_ListPrease->m_HotTime = s_PrintParameters.m_PrHeadHottime - (g_THDeep & 0x7FFF);//�õ���ӡͷ�ļ���ʱ��
			}

		if(g_PaperType == 0) //If g_PaperType == 0 (some mode), double the hot time
		{
			
			p_ListPrease->m_HotTime = p_ListPrease->m_HotTime * 2;
			
		}			
		//	Compute right/left free dots and apply alignment logic (center, right align) � these set where the raster print will start.
			
			p_ListPrease->m_RightFreeDot = print_head_length - g_CalcPrintPos;

		//Alignment applied (Centers or left-aligns the 168 fots inside 384 (168 dots is for "[Printer Info]" example)
#ifdef DEBUG_CODE_L1
    MyPrintf("g_alignType=%X\r\n",g_alignType);
#endif			
		 if (g_alignType  == 1)//����
			{ 
				i = p_ListPrease->m_RightFreeDot + p_ListPrease->m_LeftFreeDot;
				p_ListPrease->m_RightFreeDot = i >> 1;
				p_ListPrease->m_LeftFreeDot = i - p_ListPrease->m_RightFreeDot;
			}
			if (g_alignType  == 2)//����
			{
				p_ListPrease->m_LeftFreeDot = p_ListPrease->m_RightFreeDot + p_ListPrease->m_LeftFreeDot;
				p_ListPrease->m_RightFreeDot = 0;
			}
		//If normal direction, set m_PrintStartPos = 0 and append LIST_END to index table; else compute start position based on index pointer.
#ifdef DEBUG_CODE_L1
    MyPrintf("m_PrintDir=%X\r\n",p_ListPrease->m_PrintDir);
#endif			
			if (p_ListPrease->m_PrintDir == PRINT_DIRECT_NOR)
			{
				p_ListPrease->m_PrintStartPos = 0;//����̨�����0��ʼ
				*p_IndexListData++= LIST_END;//����β��־
			}
			else
			{
				p_ListPrease->m_PrintStartPos = p_IndexListData - p_ListPrease->m_ListIndex - 1;//�õ���ʼλ��,Ϊp_IndexListData++ ����Ҫ��һ
			}
			p_ListPrease->m_FeedTime = 0;
			#ifdef TM_ENABLE
			//If TM_ENABLE present, read g_TMIndex (temperature level) and compute minor temperature compensation values.
			__SETPRIMASK();
			g_TMIndex = PRINTER_PDL.SYS._GetCurTemperatureLevel();	
			__RESETPRIMASK();		
			
			
			
			s_PrintParameters.m_VolTemAdd = 130;//ռ9%
			s_PrintParameters.m_VolTemSubb = 90;//ռ6%
			
			
			s_PrintParameters.m_VolTemAdd = (s_PrintParameters.m_PrHeadHottime * 9)/100;
			s_PrintParameters.m_VolTemSubb = (s_PrintParameters.m_PrHeadHottime * 6)/100;
			
			
			
			p_ListPrease->m_TMIndex = g_TMIndex ;//PRINTER_PDL.SYS._GetCurTemperatureLevel();//�õ���ǰ���¶�

			
			
		
//			
//			if(p_ListPrease->m_TMIndex > 9)
//			{
//				p_ListPrease->m_HotTime += ( p_ListPrease->m_TMIndex - 9) * s_PrintParameters.m_VolTemAdd*2;//����ʱ��
//			}
//			else
//			{
//				p_ListPrease->m_FeedTime = (9 - (p_ListPrease->m_TMIndex)  ) * s_PrintParameters.m_VolTemSubb;//����ʱ��
//				p_ListPrease->m_HotTime -= p_ListPrease->m_FeedTime;
//			}
			
			#endif
			//If g_PrintListOrNorm == 0xAA55 set m_PrintLineSpace = 0 (special list printing mode)
#ifdef DEBUG_CODE_L1
    MyPrintf("g_PrintListOrNorm=%X\r\n",g_PrintListOrNorm);
#endif			
			if(g_PrintListOrNorm == 0xAA55)
			{
				p_ListPrease->m_PrintLineSpace = 0;
			}
			

			//=============================================================
			//---������ӡ������
			//���ַ����ʱ������ڴ˴��������־�����׳���
			//����Ԥ�ȴ��������У������ӡ����ַ���
			//���Ǳ�־���ڣ��ٴ�ӡ����ʱ����ִ���
			g_CurveCountFlag = 0;//�����ߴ�ӡ��־�� //Clear curve flag
			#ifdef PRINTER_AND_USB
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Prevent ordinary output from overwriting guided EMS state.
 * 2. Keep voltage, charging and protection calculations active.
 * 3. Preserve this output in non-guided builds.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
			returnstatus(0); //For USB build to send status to host
#endif
			
			#endif
			__SETPRIMASK();
			g_PrintStatusReg = FINISH_PROCESS;
			__RESETPRIMASK();
			#ifdef RD_OEMPRINTER
				SET_H_POWER;//��������Դ
			#endif
			
				#ifdef RD_INDEP_CONTROL

					SET_H_POWER;//��������Դ

				#endif	
#ifdef DEBUG  //2nd Log
     MyPrintf("2_m_MutualFlag=%X\r\n",s_PrinterMOTOPar.m_MutualFlag);
#endif				
			if (s_PrinterMOTOPar.m_PrintEnd == DISABLE_VAR)//��ʾ��ӡ�����ڹ���
			{ //If motor stopped?
				//�ȴ���ǰ�д�ӡ��ɺ���Լ�����ӡ
				while(s_PrinterMOTOPar.m_MutualFlag != ENABLE_VAR)//�ж��Ƿ��л�����
				{ //then wait until m_MutualFlag == ENABLE_VAR by repeatedly calling
				/*
				 * Change Annotation
				 * Author       : Mukesh Jat
				 * Change Type  : Addition
				 * Date         : 30-12-2026
				 *
				 * Logic Explanation:
				 * 1. Check for EMS cancellation during the printer handshake.
				 * 2. Abandon the pending parser line at the existing line boundary.
				 * 3. Leave non-guided wait behavior unchanged.
				 */
				#ifdef PSF20_EMS_TEST_CODE_V1_0
				PRINTER_PDL.SYS._WDG_ReloadCounter();
				g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
				g_LPSStatus = GetPaper();
				g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();
				if (EMS_RunTestSequence() != 0U)
				{
					goto ProcessStart;
				}
				#else
					SaveDataToFlash(); //This appears to synchronize before allowing print to proceed
				#endif
				}
				s_PrinterMOTOPar.m_MutualFlag = DISABLE_VAR;//ȡ���л���־
#ifdef DEBUG  //2nd Log
     MyPrintf("3_m_MutualFlag=%X\r\n",s_PrinterMOTOPar.m_MutualFlag);
#endif				
			}
			else
			{ //else (printing enabled)
				//��ӡ��ͣ��
				//��Ҫ���¿�ʼ��ӡ
#ifdef DEBUG   //2nd Log
    MyPrintf("m_StopPrintDIS_chk=%X\r\n",s_PrinterMOTOPar.m_StopPrint);
#endif				
				while(s_PrinterMOTOPar.m_StopPrint == DISABLE_VAR)//
				{ //wait while m_stopPrint == DISABLE_VAR
				/*
				 * Change Annotation
				 * Author       : Mukesh Jat
				 * Change Type  : Addition
				 * Date         : 30-12-2026
				 *
				 * Logic Explanation:
				 * 1. Check for EMS cancellation during the printer handshake.
				 * 2. Abandon the pending parser line at the existing line boundary.
				 * 3. Leave non-guided wait behavior unchanged.
				 */
				#ifdef PSF20_EMS_TEST_CODE_V1_0
				PRINTER_PDL.SYS._WDG_ReloadCounter();
				g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
				g_LPSStatus = GetPaper();
				g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();
				if (EMS_RunTestSequence() != 0U)
				{
					goto ProcessStart;
				}
				#else
					SaveDataToFlash();  //Again calling this function while waiting
				#endif
				}
#ifdef DEBUG_CODE_L1
    MyPrintf("FP_g_PrintStatusReg=%X\r\n",g_PrintStatusReg);
#endif				
				if(g_PrintStatusReg == FINISH_PROCESS ) //then setup printing flags and enable the parametrs 
				{	
#ifdef DEBUG   //2nd Log
		MyPrintf("g_PrintStatusReg=FINISH_PROCESS\r\n");
#endif					
					s_PrinterMOTOPar.m_In_printing = ENABLE_VAR;
					s_PrinterMOTOPar.m_InFirstPrint = ENABLE_VAR;

					g_RunFlag = 0;
					//--------------�򿪲�������ж�
					//TIM_ENABLE(TIM_Run,10);//��ʼ��һ�ε�ARR//���¿�����ʱ��1

					PRINTER_PDL.SYS._SystemPrintIRQ_EN(10);  //starts the periodic interrupt that drives the motor/head timing and actual dot strobing
#ifdef DEBUG  //2nd Log
     MyPrintf("4_m_MutualFlag=%X\r\n",s_PrinterMOTOPar.m_MutualFlag);
#endif					
					s_PrinterMOTOPar.m_MutualFlag = DISABLE_VAR;//ȡ���л���־
#ifdef DEBUG  //2nd Log
     MyPrintf("5_m_MutualFlag=%X\r\n",s_PrinterMOTOPar.m_MutualFlag);
#endif					
					while(s_PrinterMOTOPar.m_MutualFlag != ENABLE_VAR)//�ж��Ƿ��л�����
					{//wait again for m_MutualFlag handshaking to finish
				/*
				 * Change Annotation
				 * Author       : Mukesh Jat
				 * Change Type  : Addition
				 * Date         : 30-12-2026
				 *
				 * Logic Explanation:
				 * 1. Check for EMS cancellation during the printer handshake.
				 * 2. Abandon the pending parser line at the existing line boundary.
				 * 3. Leave non-guided wait behavior unchanged.
				 */
				#ifdef PSF20_EMS_TEST_CODE_V1_0
				PRINTER_PDL.SYS._WDG_ReloadCounter();
				g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
				g_LPSStatus = GetPaper();
				g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();
				if (EMS_RunTestSequence() != 0U)
				{
					goto ProcessStart;
				}
				#else
						SaveDataToFlash();
				#endif
					}
					s_PrinterMOTOPar.m_MutualFlag = DISABLE_VAR;//ȡ���л���־

				}
				
			}		
			goto	ProcessStart; //Finally goto start to build next line
		}
		else
		{
#ifdef DEBUG_CODE_L1
			 MyPrintf((char *)"*12-Else:PL\r\n");
#endif			
			goto ProcessLoop;
		}			
	}//* End
 	
}

//2����
const unsigned short Par_STB_1[]={0xFFFF};
const unsigned short Par_STB_2[]={0xAAAA,0x5555};
const unsigned short Par_STB_4[]={0x1111,0x2222,0x4444,0x8888};
const unsigned short Par_STB_6[]={0x1041,0x2082,0x4104,0x8208,0x0410,0x0820};
const unsigned short Par_STB_8[]={0x0101,0x0202,0x0404,0x0808,0x1010,0x2020,0x4040,0x8080};
const unsigned short Par_STB_10[]={0x0401,0x0802,0x1004,0x2008,0x4010,0x8020,0x0040,0x0080,0x0100,0x0200}  ;
const unsigned short Par_STB_12[]={0x1001,0x2002,0x4004,0x8008,0x0010,0x0020,0x0040,0x0080,0x0100,0x0200,0x0400,0x0800};
const unsigned short Par_STB_16[]={0x0001,0x0002,0x0004,0x0008,0x0010,0x0020,0x0040,0x0080,0x0100,0x0200,0x0400,0x0800,0x1000,0x2000,0x4000,0x8000};


/*
unsigned short VolDetStand[]= {112,120,128,136,145,150,159,167,175,182,190,197,205,212,220,228,235,243,250,300};
*/



const unsigned short g_RunFlagArry[]={
0,
0xAA00,
0xAA00,
0,
0xAA01,//4
0,
0xAA02,//6
0,
0xAA03,//8
0,
0xAA04,//10
0,
0xAA05,//12
0,
0,
0,
0xAA07,//16
};
const unsigned short g_ForArry[]={
1,
1,
1,
1,
2,//4
0,
3,//6
0,
4,//8
0,
5,//10
0,
6,
0,
0,
0,
8,
};
const unsigned short *  bySTBExp[] = {
0,
Par_STB_1,
Par_STB_2,
0,
Par_STB_4,//4
0,
Par_STB_6,//6
0,
Par_STB_8,//8
0,
Par_STB_10,//10
0,
Par_STB_12,//12
0,
0,
0,
Par_STB_16,//16

};


/*
С��90 2����
����90 С�� 180 4����
���� 180 С�� 270  6����
����270 8����

384/2 = 192 C0
384/4 = 192 60
384/6 = 192 40
384/8 = 192 30
384/10 = 192 27
384/12 = 192 20
384/16 = 192 18



*/






unsigned char GetPaerStb(unsigned short BitCount)
{
#ifdef DEBUG_CODE_L1
     MyPrintf("BitCount=%X\r\n",BitCount);
#endif	
	if(BitCount == 0)
	{
		return 0;
	}
	else if(BitCount < (g_ParTypeValue*2 + 1))
	{
		return 2;//2����
	}
	else if(BitCount < (g_ParTypeValue*4 + 1))
	{
		return 4;//
	}
	else if(BitCount < (g_ParTypeValue*6 + 1))
	{
		return 6;
	}
	else if(BitCount < (g_ParTypeValue*8 + 1))
	{
		return 8;
	}
	else if(BitCount < (g_ParTypeValue*10 + 1))
	{
		return 10;
	}
	else if(BitCount < (g_ParTypeValue*12 + 1))
	{
		return 12;
	}
	else
	{
		return 16;
	}

}













unsigned short g_RunCuStep,g_runLstep;//��ǰ���еĲ���
const unsigned short * p_GetParSTB;//
/****************************************************************************
* ��������Timer0ControlMoto
* ��  �ܣ����Ƶ���߲������ƴ�ӡ����
*
* ˵  �����л���ӡ��������������ӡ����ͷ�����Ʋ�������߲�
*			Moto_Step ����߲�������������߸�ֵ


void KeyRead( void )
{
    unsigned char ReadData = PINB^0xff;// 1
    Trg = ReadData & (ReadData ^ Cont);// 2
    Cont = ReadData;// 3


****************************************************************************/
unsigned short g_SpeedEnstu;
unsigned short g_lindotnu = 0;
unsigned short g_SpaceStatus;
unsigned short g_falg;
unsigned short g_CJCalfalg=0;
unsigned short g_FeedStepCount = 0;

extern unsigned short	g_Lab_head_Feed;
unsigned short g_GapProEn=0;
StbProDataCon gStbProDataCon;

unsigned short g_EnstbFlag = 0;
void ProcessMotoLineData(void)
{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A1\r\n");
#endif	
	unsigned short temp;

	double a;
	
	PRINTER_PDL.SYS._WDG_ReloadCounter();  //Reset watchdog --> prevents MCU reset
	PRINTER_PDL.SYS._Drive_Power_Trig(); //PC12  //Triggers drive power ---> keeps motor/print head powered
	if(g_EnstbFlag == 0xA123)   //if strobe already enabled --->exit early?
	{ //means current print strobe cycle still running 
		//Re-enable Timer1 after 40us/ms
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A2\r\n");
#endif		
			PRINTER_PDL.SYS._SystemPrintIRQ_EN(40); ////TIM1 Enable function 
			return;		 //exit ISR
	}	
	if(g_lindotnu)  //g_lindotnu --->Line Dot Num ---> Number of dots in current line (Enable strobe pins if dots exist)
	{  //No dots ----> No heating 
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A3\r\n");
#endif		
		PRINTER_PDL.SYS._STB_A_EN(); //Enable PB13----> strobe A active HIGH
		PRINTER_PDL.SYS._STB_B_EN();//Enable PB14-----> strobe B active HIGH		
	}	
	
	if ((s_PrinterMOTOPar.m_MotoStep & p_ListParmeters->m_PrinterDip) == 0)
	{   //Controls print timing vs motor stepping (m_PrinterDip defines how many motor steps per print line )
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A4\r\n");
#endif		
		if(g_SendFlag == DATA_IN_SEND)  //If data still sending --->wait
		{  //Prevents printing while SPI/DMA still sending data
			//�ȴ�һ�����ݴ������
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A5\r\n");
#endif			
			PRINTER_PDL.SYS._SystemPrintIRQ_EN(40);  //Enable Timer1
			return;
		}
	}
// =============================================================================
	#ifdef PRINTER_LABEL		
	if(g_DetPaperValueFlag == 0xA5EF)
		{
			if(g_DetPV_Count < 2)
			{
				g_DetPV_Count++;
			}
		}	
// =============================================================================
		if(g_CJCalfalg == 0xA565)
		{
			linearRegression_0_30();
			g_CJCalfalg = 0;
		}
		if((s_PrinterMOTOPar.m_MotoStep & 1) == 0)
		{
			SetFreValue(GetDETPaper());//���ò������ֵ
			if(g_DetPV_Count > 1 )
			{
				g_CJCalfalg = 0xA565;
				linearRegression_32(&a);
//				if(g_GapProEn == 0xA537)
//				{
//					a = 0;
//				}
				if(a > s_PrintrConfig.m_PE_LabValue_H)
				{
					g_SpaceStatus |= 1;
					g_GapProEn = 0xA537;//��ʾ��⵽ֽ��
				}
				else
				{
					g_SpaceStatus = 0xA500;
					
				}
			//	printf("%2.3f ",a);
			}				
		}		

		if((s_PrinterMOTOPar.m_MotoStep & p_ListParmeters->m_PrinterDip) == 0)
		{


			//��ǩ��ӡ
			//��ÿһ���Ŀ�ͷ����
			if(g_PaperRunToOut)
			{
				g_PaperRunToOut--;
			}

			if(g_SpaceStatus == 0xA501)
			{
				//��⵽��ǩ����ʼ��ӡλ��

				g_falg = 0x0303;

				g_SpaceStatus = 0;//��ռ��״̬
				g_DetPaperGapSpace = 0xaaa;//��⵽��ǩͷ
				//��⵽ֽ�����ǰ���ߵĲ���
				//ֻ�ߵ������ߴ�����ֽ�����ɳ�ʱ����

				//g_PaperRunToOut = s_PrintrConfig.m_HotLineTOPD * 8;//  - 8- 4;//��⵽ֽ�����������ߵ������ߵĲ�����
				g_PaperRunToOut = g_HotLineTOPD * 8;//  - 8- 4;//��⵽ֽ�����������ߵ������ߵĲ�����
				if(p_ListParmeters->m_LableStopFlag == 0xA5A1)
				{
					if((*p_REAndSAcount) < 5)
					{
						//g_PaperRunToOut +=  s_PrintrConfig.m_HotLineTOOUT * 8;						
						g_PaperRunToOut +=  g_HotLineTOOUT * 8;						
					}
					
				}
				//if(g_Lab_head_Feed == 0x5523)
//				{
//					if((*p_REAndSAcount) < 5)
//					{
//						//û�н��յ�����
//						g_PaperRunToOut +=  s_PrintrConfig.m_HotLineTOOUT * 8;
//						g_Lab_head_Feed = 0xA537;
//					}
//				}
			}


			if(g_PaperRunToOut == 0)
			{
				if(g_GapProEn == 0xA537)
				{
					g_GapProEn = 0;//��⵽ֽ�������е�0�����ֽ����
				}
				//��⵽ֽ�첢���ߵ���ֽλ��
				if(g_DetPaperGapSpace == 0xAAA)
				{
					if(p_ListParmeters->m_LableStopFlag == 0xA5A1)
					{
						//�ߵ�0�㣬���ó���Ϊֵ�ĳ���+ֽ��ĳ���
						g_PaperRunToOut = 8000;//8000�� 1000mm ����Ĭ����1�׳���

						if(g_PrintStatusReg == FINISH_PROCESS)
						{
							goto first_Pro_printDataList;
						}
						else
						{
							s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;//��ӡ��ͣ��;
							p_ListParmeters->m_LableStopFlag = 0;
						}
					}
					else
					{
//						if(g_SelfRunFlag != 0xAA)
//						{
//							g_RunToGapFlag = 0xA55A;
//							s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;//��ӡ��ͣ��;
//							p_ListParmeters->m_LableStopFlag = 0;
//						}
					}
					
					
					
					//���´�һ��������ʼ��ӡ����
					g_DetPaperGapSpace = 0;


				}
			}
	
		}

	#endif
	
	
	
	
//	g_MotoSTBStatus = 0;
	if (s_PrinterMOTOPar.m_In_printing == ENABLE_VAR)//����ENABLE_VAR ��ʾ��һ�ν����ӡ������ҪԤ�����ܶණ�� The ENABLE_VAR variable is used to control the behavior of the program.
	{ //ENABLE_VAR indicates that the first time you enter the printing program, you need to preprocess a lot of things
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A6\r\n");
#endif
first_Pro_printDataList:
		//�õ���ӡ��������
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("GA45\r\n");
#endif			
		if(g_PrintStatusReg != FINISH_PROCESS)
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A7\r\n");
#endif			
			goto Pro_printDataList_EX;
		}
		g_PrintStatusReg = 0;
		g_BufferSwitch = ~g_BufferSwitch;//ȡ����ӡ�����л���־
		
		if(g_BufferSwitch != 0)   //First time print setup
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A8\r\n");
#endif			
			p_ListParmeters = &s_ListParmeter_A;
		}
		else
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A9\r\n");
#endif			
			p_ListParmeters = &s_ListParmeter_B;
		}

		s_PrinterMOTOPar.m_MutualFlag = ENABLE_VAR;//�ֶ���־ʹ��
		
		g_PrintLineCount = 0; //��ӡ��һ�е�����   Print the data of the first line
		s_PrinterMOTOPar.m_PrintLSbit_f = DISABLE_VAR;//�м���־���� Line spacing flag clear
		s_PrinterMOTOPar.m_PrintLSbit = DISABLE_VAR;//���м�� ��־  No inter-row spacing
		s_PrinterMOTOPar.m_MotoRun = ENABLE_VAR;//������б�־ʹ��  (Enable Motor) Motor running indicator function
		s_PrinterMOTOPar.m_StopPrint = DISABLE_VAR;//ֹͣ��ӡ��ֹ  Stop shooting
		s_PrinterMOTOPar.m_PrintEnd = DISABLE_VAR;//��ӡ������ֹ   Clear end of print flag
		s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;//���� DISABLE_VAR ��ʾ��ӡ�����ڴ�ӡ
		if(s_PrinterMOTOPar.m_InFirstPrint == ENABLE_VAR) //Check if it is first print
		{ //This block runs only during the very first step of printing.
			//��һ�ν����ӡԤ����
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A10\r\n");
#endif			
			s_PrinterMOTOPar.m_InFirstPrint = DISABLE_VAR;//�����һ�δ�ӡ��־   Clear "first print" flag
			s_PrinterMOTOPar.m_MotoStep = 0;//��ʼ��ӡmoto���в������  Reset motor step counter
		//	TIM_ENABLE(TIMx,20000);//20ms����ʱ��
		//	TIM_ENABLE(TIM3,20);//������ʱ��3����һ������
			
			//First motor step starts : 
			PRINTER_PDL.SYS._SystemPrintIRQ_EN(20000); //Enable 20 ms interrupt for print timing
			PRINTER_PDL.SYS._SystemPrintLineDat_EN(0); //Enable line data timer2
			PRINTER_PDL.MOTO._SetMotoOutputPWM(PrintMotoHalfStep[(g_MotoAll ) & 7],s_PrintParameters.m_CurMotoPWM); //Stepper motor half-step //Motor is stepped using half-step table PrintMotoHalfStep
			//g_PaperOutAD = PRINTER_PDL.ADC._GetRefPhotoelectric();                                                 //(g_MotoAll & 7) ensures value is within 0�7 index. Sets PWM duty to start the motor smoothly
			g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();			//Detect paper
			
			return;
		}
		//TIM_ENABLE(TIM3,10);//������ʱ��3����һ������ Start the timer 3 to process a row of data
		PRINTER_PDL.SYS._SystemPrintLineDat_EN(0);
		goto timer_run;
	}
Pro_printDataList_EX:
	if ((s_PrinterMOTOPar.m_MotoStep & p_ListParmeters->m_PrinterDip) == 0)
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A36\r\n");
#endif		
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Skip QR and barcode row counters.
 * 2. Keep the motor stop and strobe paths shared.
 * 3. Preserve the original row counters for production.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
		if(g_QR_enable == 0xA123)
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A37\r\n");
#endif			
			g_QR_SpaceCount++;
		}
		if(g_BarCode_enable == 0xA123)
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A38\r\n");
#endif			
			g_BarCode_SpaceCount++;
		}
#endif
		//*********************************************
		//�ж�ֹͣ��ӡ
		if(s_PrinterMOTOPar.m_PrintEnd == ENABLE_VAR)
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A39\r\n");
#endif			
			s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;//;;;;;û�п��Դ�ӡ������
			//��������ߺ͵�������ź���
		//	SET_L_STB1;SET_L_STB2;//�������
			g_lindotnu = 0;
				PRINTER_PDL.SYS._STB_ALL_CLEAR();
		//	ClearMoto();
				PRINTER_PDL.MOTO._MotoDisable();
			
			s_PrinterMOTOPar.m_MutualFlag = ENABLE_VAR;//��ת
		
			s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;//��ӡ�Ѿ�ֹͣ
			//TIM_DISABLE(TIMx);//�رն�ʱ��//ֹͣ������ʱ��
			PRINTER_PDL.SYS._SystemPrintIRQ_DIS();   //Disable timer 1
			//g_PaperOutAD = PRINTER_PDL.ADC._GetRefPhotoelectric();
			g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();			
			g_FeedStepCount = 0;
			return;
		}
		//*********************************************
			for(temp=0;temp<BUFFER_SHORT_LENGTH;temp++)  //Load one line of print data
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A40\r\n");
#endif				
				SendBufferToSPI[temp] = SaveToBuffer[temp]; //Copies one raster line into SPI buffer 
			}
			g_StandbyPar = GetPaerStb(g_lineBitCount);//�õ�������׼

		
		g_lindotnu = g_lineBitCount; //Number of dots to print in this line
		//*********************************************
		s_PrinterMOTOPar.m_PrintLSbit_f = s_PrinterMOTOPar.m_PrintLSbit;
		//*********************************************
		//�м�������һ   //Line counter and spacing 
		g_PrintLineCount++;//׼��������һ�е����ݣ���ǰ��һ

		// *********************************************
		//��ӡ�����һ��,���п�ʼ��ӡ�ּ��
#ifdef DEBUG_ProcessMotoLineData
			MyPrintf("PLH:%d\r\n",p_ListParmeters->m_PrintLineHigh);
			MyPrintf("PLC:%d\r\n",g_PrintLineCount); 
			MyPrintf("PLH:%d, (PLSpace:%d, LS:%d, m_GetData:%d)\r\n",p_ListParmeters->m_PrintLineHigh,p_ListParmeters->m_PrintLineSpace,s_PrintParameters.m_LineSpace,m_GetData);
#endif	

		if(g_PrintLineCount >= p_ListParmeters->m_PrintLineHigh)//Checks if page/label line count completed
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A41\r\n");
#endif				
			if(p_ListParmeters->m_PrintLineSpace != 0) //Add spacing OR
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A42\r\n");
			 MyPrintf("AfterA42_PLH:%d\r\n",p_ListParmeters->m_PrintLineHigh);
			 MyPrintf("AfterA42_PLS:%d\r\n",p_ListParmeters->m_PrintLineSpace);				
#endif					
				p_ListParmeters->m_PrintLineHigh = p_ListParmeters->m_PrintLineSpace;
#ifdef DEBUG_ProcessMotoLineData   
			 MyPrintf("AfterA42.1_PLH:%d\r\n",p_ListParmeters->m_PrintLineHigh);	
#endif				
				p_ListParmeters->m_PrintLineSpace = 0;
				g_PrintLineCount = 0;
				s_PrinterMOTOPar.m_PrintLSbit = ENABLE_VAR;//ʹ�ܼ�� ��־
			}
			else
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A43\r\n");
#endif					
				if(g_PrintStatusReg == FINISH_PROCESS) //Or stop printing 
				{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A44\r\n");
#endif						
					//����ȱֽ�Ͱ�����־

					//*********************************************
					goto first_Pro_printDataList;

				}
				else
				{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A46\r\n");
#endif						
					s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;//ͣ��;
					goto timer_run;
				}
			}
		}
		//****************ʹ�����ݷ���*****************************
		 //�������ͳ���
		//��ʱ��3ʱ��ʹ�ܷ�������
		PRINTER_PDL.SYS._SystemPrintLineDat_EN(0);
	}//if((Moto_Step & 0x3) == 0)
timer_run:
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("GA47\r\n");
#endif		
	g_RunFlag = 0;
	g_runLstep = 0;
	
	g_RunLTime = g_pinrtStb;//*2  Base heating time
	
	if(p_ListParmeters->m_MapFlag == 0xAA)
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A11\r\n");
#endif		
		g_RunLTime = g_pinrtStb * 2.2;
	}
		
	
	if((g_THDeep & 0x8000) == 0) //Base heating time (adjusted for temperature,Dot density, Darkness(TMIndex)
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A12\r\n");
#endif		
		g_RunLTime += g_THDeep;//�õ���ӡͷ�ļ���ʱ��
	}
	else
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A13\r\n");
#endif		
		if(g_RunLTime > (g_THDeep & 0x7FFF))
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A14\r\n");
#endif			
			g_RunLTime -= (g_THDeep & 0x7FFF);//�õ���ӡͷ�ļ���ʱ��
		}
	}		
	

//	
//	if(s_PrintrConfig.m_InterFace == 0)
//	{
//		g_RunLTime = g_RunLTime * 2;
//	}	
	
	s_PrintParameters.m_VolTemAdd = (g_RunLTime * 15)/100; 
	s_PrintParameters.m_VolTemSubb = (g_RunLTime * 6)/100;	
	
	if(p_ListParmeters->m_TMIndex > 9)
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A15\r\n");
#endif		
		g_RunLTime += ( p_ListParmeters->m_TMIndex - 9) * s_PrintParameters.m_VolTemAdd*2;//����ʱ��
	}
	else
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A16\r\n");
#endif		
		g_runLstep = (9 - (p_ListParmeters->m_TMIndex)  ) * s_PrintParameters.m_VolTemSubb;//����ʱ��
		g_RunLTime -= g_runLstep;
	}	

//		if(p_ListParmeters->m_ThType	 == 1)
//		{
//			g_RunLTime = (g_RunLTime * 2)/3;
//		}
	
	gStbProDataCon.m_StbHot = g_RunLTime;//�õ����ȵ�ʱ��  Final heating duration per strobe
	gStbProDataCon.m_SoftwarePart = s_PrintrConfig.m_SoftwarePart;//ϵͳ������ʽ
	gStbProDataCon.m_StandbyPar = 2;//��ǰ�ķ�����ʽ

	g_RunCuStep = s_PrinterMOTOPar.m_MotoStep & 1;
	
#ifdef DEBUG_CODE_L1
     MyPrintf("SoftwarePart=%X",s_PrintrConfig.m_SoftwarePart);
#endif	

	
//	if(s_PrinterMOTOPar.m_PrintLSbit_f != ENABLE_VAR)
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A17\r\n");
#endif		
		if(s_PrintrConfig.m_SoftwarePart != 2) //Check for software version 
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A18\r\n");
#endif			
			if(g_StandbyPar == 0) //g_StandbyPar == 0 -> No strobe slicing
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A19\r\n");
#endif				
				gStbProDataCon.m_StbHot = s_PrintParameters.m_CurFreeTime;//����ֽ�ٶ� Uses default heating time,Comment (Chinese): idle running speed / free running time
				gStbProDataCon.m_StatusFlag = 1;//Indicates only one strobe cycle.No multi-slice printing
			}
			else
			{   //Perform strobe processing (applies time-sliced strobing, Prevents over current, Sets busy flag)
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A20\r\n");
#endif				
				g_RunLTime += 10 * g_StandbyPar;//g_RunLTime = cumulative heating time. Each standby level increases heating time by 10 � standby parameter
				//g_RunLTime used by ProcessStbSingle() during _ServiceIRQ_A_EN()
				gStbProDataCon.m_StbHot = g_RunLTime;//�õ����ȵ�ʱ�� Set strobe heating time (Final heating time passed to strobe engine)
				gStbProDataCon.m_StandbyPar = g_StandbyPar; //Store standby level (Remembers which strobe slicing level is active)
				//-----
				gStbProDataCon.m_StbHot = g_RunLTime;//�õ����ȵ�ʱ��
				//-----g_RunFlagArry ----> Determines how many strobe passes are needed for this standby level
				//g_RunFlag = g_RunFlagArry[g_StandbyPar];
				gStbProDataCon.m_StatusFlag = g_RunFlagArry[g_StandbyPar] + 1; //Set number of strobe cycles (+1 because One strobe is already in progress Or lower byte is used as a counter)
				//-----Calculate data offset (strobe slicing)
				gStbProDataCon.m_MarkOffset = g_RunCuStep * g_ForArry[g_StandbyPar];//�õ�ƫ�Ʊ��� g_RunCuStep = current slice index
				       //g_ForArry[] = step multiplier per standby level. This selects which part of the bitmap to send for this strobe
				//------
				//p_GetParSTB = bySTBExp[g_StandbyPar]; 
				//Select strobe expansion table
				gStbProDataCon.p_GetParSTB =  bySTBExp[g_StandbyPar];//�õ���������� Points to a strobe expansion table
				
				gStbProDataCon.m_RunStatus = 0;//��һ����ʼ���� Initialize strobe state machine (0 means first data transmission)
				
				//Start strobe processing
				ProcessStbSingle();	 //Sends first DMA block,Enables interrupts. Begins heating & latching sequence
				g_EnstbFlag = 0xA123; //sets busy flag
			}
			

		}
		else
		{ //g_lindotnu -->number of dots in current line 
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A21\r\n");
#endif			
			if(g_lindotnu > 300)
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A22\r\n");
#endif				
				g_StandbyPar = 8;
			}
			else if(g_lindotnu > 250)
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A23\r\n");
#endif				
				g_StandbyPar = 6;
			}
			else if(g_lindotnu > 150)
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A24\r\n");
#endif				
				g_StandbyPar = 4;
			}
			else if(g_lindotnu < 130)
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A25\r\n");
#endif				
				g_StandbyPar = 1;
			}			
			else
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A26\r\n");
#endif				
				g_StandbyPar = 2;//��ǰ�ķ�����ʽ	 No meaning of this else writen here
			}
			
			if(g_lindotnu)
			{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A27\r\n");
#endif				
				if(g_StandbyPar != 1)
				{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A28\r\n");
#endif					
					g_RunLTime += (g_RunLTime >> 4) * g_StandbyPar;//
				}
				gStbProDataCon.m_StandbyPar = g_StandbyPar;
				//-----
				gStbProDataCon.m_StbHot = g_RunLTime;//�õ����ȵ�ʱ��
				//-----
				//g_RunFlag = g_RunFlagArry[g_StandbyPar];
				gStbProDataCon.m_StatusFlag = g_RunFlagArry[g_StandbyPar] + 1;
				//-----
				gStbProDataCon.m_MarkOffset = g_RunCuStep * g_ForArry[g_StandbyPar];//�õ�ƫ�Ʊ���
				//------
				//p_GetParSTB = bySTBExp[g_StandbyPar]; 
				gStbProDataCon.p_GetParSTB =  bySTBExp[g_StandbyPar];//�õ����������
				
				gStbProDataCon.m_RunStatus = 0;//��һ����ʼ����
				

				ProcessStbSingle();
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A29\r\n");
#endif				
				g_EnstbFlag = 0xA123;
			}
		}
	}
	if(g_lindotnu)
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A30\r\n");
#endif		
		g_RunLTime = (gStbProDataCon.m_StbHot + g_runLstep)  * (gStbProDataCon.m_StatusFlag & 0xF);
	}
	//********************************************
	if(g_lindotnu == 0)  //Initially this loop works for g_lindotnu=0
	{ //Motor step + latch
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A31\r\n");
#endif		
		g_MotoAll++;
		g_RunLTime = 450;// g_pinrtStb / 3; <<< Current blank row speed
		PRINTER_PDL.MOTO._SetMotoOutputPWM(PrintMotoHalfStep[g_MotoAll & 7],10); //Advances paper by one half-step
		SendParData(0); 
		PRINTER_PDL.SYS._LAT_L(); //Latches shift register data into print head
		PRINTER_PDL.SYS._LAT_H();				
	}
	else
	{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A32\r\n");
#endif		
		if(s_PrintrConfig.m_SoftwarePart == 2)
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A33\r\n");
#endif			
			g_MotoAll++;
			PRINTER_PDL.MOTO._SetMotoOutputPWM(PrintMotoHalfStep[g_MotoAll & 7],100);
		}
		else
		{
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A34\r\n");
#endif			
			g_MotoAll++;
			PRINTER_PDL.MOTO._SetMotoOutputPWM(PrintMotoHalfStep[g_MotoAll & 7],s_PrintParameters.m_CurMotoPWM);
		}
	}
	
//	if(g_FeedStepCount < 40)
//	{
//		g_RunLTime += 5 * (40 - g_FeedStepCount);
//		g_FeedStepCount++;
//	}		
	
	//Timer controls motor speed + print speed
	PRINTER_PDL.SYS._SystemPrintIRQ_EN(g_RunLTime); //Schedule next interrupt
	s_PrinterMOTOPar.m_MotoStep++;
	
	g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();	
#ifdef DEBUG_ProcessMotoLineData   
	     MyPrintf("A35\r\n");
#endif	
	
}

/****************************************************************************
* �ļ�����Timer1PrintDataSend     Function Name: void SendDICLK(unsigned short u16_data)
* ��  �ܣ����ӡ��ͷ��������      Input Parameter: unsigned short u16_data
* ��ڲ�����                      Return value: void
* ˵  �����ڽ���timer1�жϺ�����һ����Ҫ��ӡ�����ݣ�PrintLineCount ��ӡ����������
*Ϊ���ܲ������ӡͷ���з������ݵ�ʱ����CPU��ʱ�䣬ʹ��SSC�����Ԫ��������
Description:
-it is actually building one print-line data word
-combining multiple data sources
-counting active dots, and storing the result for the print head.
-Prepares one column (or slice) of print data
****************************************************************************/

void SendDICLK(unsigned short u16_data) 
{
#ifdef DEBUG_CODE_L1
	  MyPrintf((char *)"*15-u16D=%x,SBC=%d\r\n",u16_data,SendBuffer_counter);
#endif	
	unsigned short mdat; 
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Combine only text and line data in guided mode.
 * 2. Exclude QR and barcode overlays.
 * 3. Keep the same dot count and head timing.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
	mdat = u16_data | p_ListParmeters->m_LineProArry[SendBuffer_counter];
#else
	mdat = (u16_data | *(p_ListParmeters->m_LineProArry + SendBuffer_counter))|g_QRCodeBuffer[SendBuffer_counter]|g_BarCodeBuffer[SendBuffer_counter];
#endif
	//u16_data -->Base Data (Often 0 for padding)
#ifdef DEBUG_CODE_L1
	  MyPrintf((char *)"*15-mdat=%x\r\n",mdat);
#endif	
	SaveToBuffer[SendBuffer_counter] = mdat; //This is used to store exactly one ROW in Save buffer for printing 
	g_lineBitCount += CalintCount(mdat); //CalintCount(mdat)--> Counts how many "1" bits are in mdat
	SendBuffer_counter++; //Move to next dot column
#ifdef DEBUG_CODE_L1
	  MyPrintf((char *)"*15-SBC=%d\r\n",SendBuffer_counter);
#endif	
}

unsigned char buuff[80];
void SendParData(unsigned short u16_anddata)
{
	int i,j;
	unsigned short mdat;

	SendToSPI_counter = 0;
	j = 0;
	for(i=0;i<BUFFER_SHORT_LENGTH;i++)
	{

		mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
//		PRINTER_PDL.SDTH._SendToHead_u16(&mdat,1);
		buuff[j++] = mdat >> 8;
		buuff[j++] = mdat;
		
	}
	PRINTER_PDL.SDTH._DMA_SendToHead_u8(buuff,BUFFER_SHORT_LENGTH*2);
	
	
	
	PRINTER_PDL.SDTH._IS_Send_Empty();

}

void SendDMAData(unsigned short u16_anddata)
{
	unsigned short mdat,j;

	SendToSPI_counter = 0;

	j = 0;
	//1---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//2---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//3---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//4---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//5---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//6---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//7---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//8---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//9---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//10---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//11---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//12---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//13---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//14---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//15---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//16---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//17---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//18---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//19---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//20---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//21---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//22---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//23---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	//24---
	mdat = (SendBufferToSPI[SendToSPI_counter++]& u16_anddata);
	buuff[j++] = mdat >> 8;
	buuff[j++] = mdat;
	
	PRINTER_PDL.SDTH._DMA_SendToHead_u8(buuff,48);

}
/*
Function name: void ProcessStbSingle(void);
Input parameters: void
Return value: void
Description:
-controls single-line strobing of a thermal printer head using a state machine.
-Sends print data via DMA
-Controls LAT, STB A/B signals
-Manages heating timing
-Stops strobing safely when done
*/
void ProcessStbSingle(void)
{
	//PRINTER_PDL.SYS._STB_ALL_CLEAR();
	if((gStbProDataCon.m_StatusFlag&0xFF00) == 0xAA00) //Upper byte of m_StatusFlag must be 0xAA.This acts as a valid strobe command signature
	{
		switch(gStbProDataCon.m_RunStatus) //The function behavior depends on m_RunStatus.
		{ //Start printing
			case 0://��һ�ν�����Ҫ��ӡ��һ�����ݳ�ȥ (First Entry)Strat DMA (Direct Memory Access) transfer,Prepares for strobe and heating sequence, Interrupt delay (30) likely allows DMA data to settle
					SendDMAData(gStbProDataCon.p_GetParSTB[gStbProDataCon.m_MarkOffset++]); //Send first line of print data
					gStbProDataCon.m_RunStatus = 1; //Move to next state
					PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(30); //Enable service interrupt
					break;
			case 1: //�жϵ�һ�������Ƿ���ȥ Data strobing & heating
//				if(PRINTER_PDL.SDTH._IS_Send_Empty() == 0)
//				{
//					//�ȴ����ݷ������
//					PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(6);
//					break;
//				}
				//ʹ�ܼ���  //This prints the current line
				PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(gStbProDataCon.m_StbHot); //Enable heating delay (m_StbHot=HEating time)Controls how long the thermal head is energized
				PRINTER_PDL.SYS._LAT_L(); //Prepare latch
				PRINTER_PDL.SYS._STB_A_EN();//Enable strobe group A
				PRINTER_PDL.SYS._STB_B_EN(); //Enable strobe group B
				PRINTER_PDL.SYS._LAT_H();		//Latch data to print head	
				if((gStbProDataCon.m_StatusFlag&0xFF)) //Check remaining print count (Lower byte = number of remaining data blocks)
				{
					gStbProDataCon.m_StatusFlag--; //Decrement remaining count
					if((gStbProDataCon.m_StatusFlag&0xFF))
					{
						//������0���Լ�����������
						SendDMAData(gStbProDataCon.p_GetParSTB[gStbProDataCon.m_MarkOffset++]); //If more data remains then Continue sending next data block
					}
					else
					{
						//�ȴ����ݼ�����ɺ��ֹͣ����
						gStbProDataCon.m_RunStatus = 2; //If no data left then Move to stop / cleanup state
					}
				}
				else
				{
					//�ȴ����ݼ�����ɺ��ֹͣ����
					gStbProDataCon.m_RunStatus = 2;
				}
				break;
			case 2://ȡ����ӡ Stop printing
					g_EnstbFlag = 0;    //Disable strobe enable flag
					gStbProDataCon.m_StatusFlag = 0; //Clear status
					gStbProDataCon.m_RunStatus = 2;  //Keep state at STOP
					PRINTER_PDL.SYS._STB_ALL_CLEAR(); //Turn off all strobes
				break;  //Printing cycle completed safely
		}
	}
	else //Invalid status case (fails signature)
	{//If m_StatusFlag does NOT start with 0xAA then immediately disable all strobe outputs 
		PRINTER_PDL.SYS._STB_ALL_CLEAR(); 
	}
	

}


/****************************************************************************
* �ļ�����Timer1PrintDataSend
* ��  �ܣ����ӡ��ͷ��������
* ��ڲ�����
* ˵  �����ڽ���timer1�жϺ�����һ����Ҫ��ӡ�����ݣ�PrintLineCount ��ӡ����������
*Ϊ���ܲ������ӡͷ���з������ݵ�ʱ����CPU��ʱ�䣬ʹ��SSC�����Ԫ��������
****************************************************************************/
void OneLinePrintDataSend(void)
{	
	p_PrintListPar			p_PrParmeters	;//�����ṹָ��
	DataCon					m_SSCdata;//SSC���ݷ��ͽṹ
	int 					dummy;						// temporary
	unsigned short mTempcount,i;
	unsigned int			m_Dotdata;
	unsigned int			m_Tempdata;
//	int						m_xount;
	unsigned short			addpar;
	unsigned short			m_IndexCounter;//������
	unsigned short			*p_PrinterData;//����ָ��
	unsigned short			m_GOrder;//����

	unsigned short			m_CharWide;//�ַ��Ŀ���
	unsigned short			m_WideZoom;//���ȷŴ�
	unsigned short			m_CharHigh;//�ַ��ĸ߶�
	unsigned short			m_HighZoom;//�߶ȷŴ�
	unsigned short			m_calZe;//������
	unsigned short			m_calR0;//������
	unsigned short			m_alignSpace;//���¶�����ּ��

#ifdef 	DEBUG_CODE_L1
	   MyPrintf("\r\nEnterInOLPDS");
	   MyPrintf("*14-QREn=%x, BREn=%x\r\n",g_QR_enable,g_BarCode_enable);
#endif
//---------------����жϱ�־----------------------------------------
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Skip the two overlay buffers and their row generators.
 * 2. Keep text rasterization and line transmission active.
 * 3. Preserve all production overlays.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
	for(i=0;i<48;i++) //Clears 48 bytes of QR & barcode buffers (48bytes * 8 bits = 384 dots ----> one full horizontal print line)
	{ 
		g_QRCodeBuffer[i] = 0;
		g_BarCodeBuffer[i] = 0;
	}
	if(g_QR_enable == 0xA123) //If QR code is currently printing then 
	{
		//Skip printing until paper reaches QR's vertical start. Before that---> blank rows only
		if(g_QR_SpaceCount >= g_QR_y)  //Vertical positioning inside QR code 
		{ //g_QR_SpaceCount --> Current vertical print line count   & g_QR_y ---> Y-start position of QR code  
			mTempcount = (g_QR_SpaceCount - g_QR_y)/s_PrintParameters.m_QRZoom; //Converts paper line number -> QR matrix row. m_QRZoom = how many printer rows per QR pixel
			if(mTempcount < qrcode->width) //Ensure that we are still inside QRcode?
			{ //Print QR line
				SetQRCodeBuffLine(mTempcount); 
			}
			else
			{ //QR is finished. Printer returns to normal text/barcode printing
				g_QR_enable = 0;
			}
		}
	}
	if(g_BarCode_enable == 0xA123)  //Check bar code printing is active or not
	{
		if(g_BarCode_SpaceCount >= g_BarCode_y) //Wait until barcode reaches until Y position -->until prints blank rows until barcode start position
		{
			mTempcount = g_BarCode_SpaceCount - g_BarCode_y; //Calculate which barcode row is being printed. First barcode row = mTempcount = 0
			if(mTempcount < g_BarCodeHigh_Pro) //Ensures barcode prints for exactly its defined height
			{
				SetBarCodeBuffLine(mTempcount); //Fill barcode buffer for this row. Called for every row
			}
			else
			{ //stops barcode printing when done
				g_BarCodeHigh_Pro = 0;
				g_BarCode_enable = 0;
			}
		}
	}

//-------------��ֹ�ж�------------------------------------------

#endif
	SendBuffer_counter = 0;
	g_lineBitCount = 0;
	g_SendFlag = DATA_IN_SEND;
	SendBuffer_counter = 0;
	m_SSCdata.m_data = 0;
	m_SSCdata.m_len = 0;

	//This loop executes to print all 24 words stored in m_LineProArry[] buffer (main loop for ROW printing)
	if(s_PrinterMOTOPar.m_PrintLSbit == ENABLE_VAR) //Here this loop is used to fill the row 0 to row23 of 12x24 dot printing
	{
		for (dummy = BUFFER_SHORT_LENGTH;dummy > 0;dummy--)
		{
			SendDICLK(0); //Here passing 0 means no extra bits added. Only existing buffered data is used (Ideal for padding)
		}
		g_SendFlag = DATA_SEND_OK; //Flag set to indicate that data shifting for this line is complete, Print head is ready, Motor stepping/latch can proceed
		return; //Exits function immediately to avoid duplicate data sending 
	}
//Below code implements double-buffer switching for print parameters.It decides which parameter buffer is active for the next print operation.
	if(g_BufferSwitch != 0) //Double buffering use to run both interrupt context and main/parser context in parallel without corruption
		p_PrParmeters = &s_ListParmeter_A; //Line N printing ---> Uses buffer A
	else
		p_PrParmeters = &s_ListParmeter_B; //Line n+1 parsing ---> Fills buffer B
    //After Line N completes -->g_BufferSwitch = !g_BufferSwitch; then printer interrupts reads new line data
//---------------------�ȴ�ӡ��ͷ�Ŀհ׵�------------------
//==========================��һ��========================================

//It calculates how many zero (blank) dots must be added
//And in which direction data should be shifted, depending on print direction
	if(p_PrParmeters->m_PrintDir == PRINT_DIRECT_NOR)
	{//Normal print direction (Left--> Right)
		m_SSCdata.m_len = p_PrParmeters->m_LeftFreeDot + g_dotSwitch; //m_LeftFreeDot-->unused dots before content & g_dotSwitch -->fine alignment offset
		//Total blank dots before bitmap is stored in m_len
		addpar = 1; //Increment buffer index,Shift data forward from MSB->LSB progression                                     
	}
	else //Reverse print direction
	{
		m_SSCdata.m_len = p_PrParmeters->m_RightFreeDot + g_dotSwitch;//Printing starts from the right edge,Data flows right to left
		addpar = 0xffff; //Decrement buffer index,Shift data backward from LSB->MSB progression 
	}
	while(m_SSCdata.m_len >= 32) //This loop is used for padding the print line with blank dots (zero data) in chunks of 32 dots
	{//Each SendDICLK() sends one 16-bit word,So One word = 16 dots, Two calls --> 32 dots So,So this loop inserts 32 blank dots per iteration.
		SendDICLK(0);
		SendDICLK(0);
		m_SSCdata.m_len -= 32;
	} //After m_SSCdata.m_len < 32, Remaining dots (<32) are handled by bit-shift logic Then actual bitmap words are sent.Finally, line latch & motor step happens 
//==================================================================
	m_IndexCounter = p_PrParmeters->m_PrintStartPos;  //Start printing from '['
	m_GOrder = p_PrParmeters->m_ListIndex[m_IndexCounter]; //// '[' glyph value would be this  (m_ListIndex -->stores the glyph values of printing data & can be calculated as m_GetData - 0x20 = Glyph index)
#ifdef DEBUG_CODE_L1	
	  MyPrintf("\r\n OLPD m_GOrder=%X\r\n",m_GOrder);
#endif	
	while (m_GOrder != LIST_END) //This loop iterates over each print item in the current line, in order:
	{
		//===========��ʼ��ӡ���� m_GOrder is an index into m_ListBuffer,m_ListBuffer contains serialized print commands. First word tells what type of object this is
		p_PrinterData = p_PrParmeters->m_ListBuffer + m_GOrder;//�õ�������ʼ��ַ //Get data Start Address
#ifdef DEBUG_CODE_L1	
	  MyPrintf("\r\n OLPD p_PrinterData=%X\r\n",(*p_PrinterData));
#endif		
		m_GOrder = *p_PrinterData++; //Read value at current buffer position,assign that value to m_GOrder & then moves pointer to next byte
		if (m_GOrder == PRINT_DATA ) //Main loop to print the exact data
		{
#ifdef DEBUG_CODE_L1
	 MyPrintf("*14-mGO=PD\r\n");
#endif			
			//Reads Character parameters
			m_CharWide = ((*p_PrinterData) >> 4) & 0xff;
			m_WideZoom = (*p_PrinterData++) & 0xf;
			m_CharHigh = ((*p_PrinterData) >> 4) & 0xff;
			m_HighZoom = (*p_PrinterData++) & 0xf;
			m_alignSpace = *p_PrinterData++;
			m_calZe = m_CharHigh * m_HighZoom;


			//---------------�жϿɴ�ӡ����-------------------------
			if ((m_alignSpace & 0x8000) != 0)
			{//Decide if this character contributes dots to this print row
				//-----------�±�--------------------- This compares Current print row (g_PrintLineCount) & Character vertical position 
				dummy = g_PrintLineCount + m_calZe - p_PrParmeters->m_PrintLineHigh;//��ӡ���и�
				} //Rewsult: if dummy < 0 --> character not visible on this row & if dummy >= 0 --> character has dots to print
			else
			{
				//-----------�ϱ�---------------------
				if(g_PrintLineCount < m_calZe)
					dummy = g_PrintLineCount;
				else
					dummy = -1;
			}
			m_alignSpace &= 0x7fff;//ȥ�����λ�����¶����־
			//---------------��ӡ�հ׵�
			m_calZe = m_CharWide * m_WideZoom;
			if (dummy < 0) //if dummy<0 --->Do not fetch font bitmap Just insert:Character width worth of blank dots & Alignment space
			{

				if ((m_SSCdata.m_len + m_calZe) >= 32)
				{
					m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
					m_SSCdata.m_len = m_calZe + m_SSCdata.m_len - 32;

					SendDICLK(m_SSCdata.m_data >> 16);
					SendDICLK(m_SSCdata.m_data );
					m_SSCdata.m_data = 0;
					while(m_SSCdata.m_len >= 32)
					{
						SendDICLK(0);
						SendDICLK(0);
						m_SSCdata.m_len -= 32;
					}
				}
				else
				{
					m_SSCdata.m_len += m_calZe;
					m_SSCdata.m_data = m_SSCdata.m_data << m_calZe;
				}
				if ((m_SSCdata.m_len + m_alignSpace) >= 32)
				{
					m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
					m_SSCdata.m_len = m_alignSpace + m_SSCdata.m_len - 32;

					SendDICLK(m_SSCdata.m_data >> 16);
					SendDICLK(m_SSCdata.m_data );

					m_SSCdata.m_data = 0;
					while(m_SSCdata.m_len >= 32)
					{
						SendDICLK(0);
						SendDICLK(0);
						m_SSCdata.m_len -= 32;
					}
				}
				else
				{
					m_SSCdata.m_len += m_alignSpace;
					m_SSCdata.m_data = m_SSCdata.m_data << m_alignSpace;
				}
				m_IndexCounter += addpar;
				m_GOrder = p_PrParmeters->m_ListIndex[m_IndexCounter];
				continue;
			}
			//=--------------��ӡʵ������------------------------------------------
			//Calculate which font row to use
			m_calR0 = (dummy * DiV_config[m_HighZoom]) >> 16;//�õ�����
			if (m_CharWide > 16)//15)//Fetch font bitmap data
			{ //this gives you raw font bits for ONE row of ONE character.
				p_PrinterData  +=  (m_calR0 << 1);//�õ��������ݴ�ŵ���ʼλ��
				m_Dotdata = *p_PrinterData++;
				m_Dotdata = (m_Dotdata << 16) | (*p_PrinterData++);

			}
			else
			{
				p_PrinterData  +=  m_calR0;
				m_Dotdata = *p_PrinterData++;
			}
			if (m_WideZoom == 1) //Horizontal zoom handling. //This builds W0, W1, W2� like in your bitmap table.
			{//This loop Directly append bitmap bits into m_SSCdata,Shift left OR with bitmap,Flush when reaching 16 or 32 bits. 
				if((m_SSCdata.m_len + m_calZe) <= 32) 
				{
					m_SSCdata.m_len =  m_calZe + m_SSCdata.m_len;
					m_SSCdata.m_data = (m_SSCdata.m_data << m_calZe) | m_Dotdata;
					if (m_SSCdata.m_len == 32)
					{
						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );

						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
					if (m_SSCdata.m_len == 16)
					{
						SendDICLK(m_SSCdata.m_data );
						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
				}
				else
				{//else Break bitmap into 4-bit nibbles,Expand each nibble using Config_zoom[]
					m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
					m_calR0 = m_calZe + m_SSCdata.m_len -32;
					m_Tempdata = m_Dotdata >> m_calR0;
					m_SSCdata.m_data |= m_Tempdata;

					SendDICLK(m_SSCdata.m_data >> 16);
					SendDICLK(m_SSCdata.m_data );

					m_SSCdata.m_data = m_Dotdata;
					m_SSCdata.m_len = m_calR0;
				}
				if((m_SSCdata.m_len + m_alignSpace) <= 32)
				{
					m_SSCdata.m_len =  m_alignSpace + m_SSCdata.m_len;
					m_SSCdata.m_data = (m_SSCdata.m_data << m_alignSpace) ;
					if (m_SSCdata.m_len == 32)
					{
						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );

						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
					if (m_SSCdata.m_len == 16)
					{
						SendDICLK(m_SSCdata.m_data );

						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
				}
				else
				{
					m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
					m_calR0 = m_alignSpace + m_SSCdata.m_len -32;
					SendDICLK(m_SSCdata.m_data >> 16);
					SendDICLK(m_SSCdata.m_data );

					m_SSCdata.m_data = 0;
					m_SSCdata.m_len = 0;
					while(m_calR0 >= 32)
					{
						SendDICLK(0);
						SendDICLK(0);

						m_calR0 -= 32;
					}
					m_SSCdata.m_len = m_calR0;
				}
			}
			else
			{

				dummy = m_CharWide;
				while (dummy > 4)
				{
					m_Tempdata = (m_Dotdata >> (dummy - 4)) & 0xf;
					m_calR0 = m_WideZoom << 2;
					m_Tempdata = m_Tempdata + ((m_WideZoom -1)<< 4);
					m_Tempdata = Config_zoom[m_Tempdata];//�õ��Ŵ�������
					if((m_SSCdata.m_len + m_calR0) <= 32)
					{
						m_SSCdata.m_len =  m_calR0 + m_SSCdata.m_len;
						m_SSCdata.m_data = (m_SSCdata.m_data << m_calR0) | m_Tempdata;
						if (m_SSCdata.m_len == 32)
						{
							SendDICLK(m_SSCdata.m_data >> 16);
							SendDICLK(m_SSCdata.m_data );

							m_SSCdata.m_data = 0;
							m_SSCdata.m_len = 0;
						}
						if (m_SSCdata.m_len == 16)
						{
							SendDICLK(m_SSCdata.m_data );
							m_SSCdata.m_data = 0;
							m_SSCdata.m_len = 0;
						}
					}
					else
					{
						m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
						m_calR0 = m_calR0 + m_SSCdata.m_len -32;
						m_SSCdata.m_data |= m_Tempdata >> m_calR0;
						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );

						m_SSCdata.m_data = m_Tempdata;
						m_SSCdata.m_len = m_calR0;
					}
					dummy -= 4;
				}
				if (dummy != 0)
				{
					m_Tempdata = m_Dotdata  & 0xf;
					m_calR0 = m_WideZoom * dummy;//�õ���λ��С
					m_Tempdata = m_Tempdata + ((m_WideZoom -1)<< 4);
					m_Tempdata = Config_zoom[m_Tempdata];//�õ��Ŵ�������
					if((m_SSCdata.m_len + m_calR0) <= 32)
					{
						m_SSCdata.m_len =  m_calR0 + m_SSCdata.m_len;
						m_SSCdata.m_data = (m_SSCdata.m_data << m_calR0) | m_Tempdata;
						if (m_SSCdata.m_len == 32)
						{
							SendDICLK(m_SSCdata.m_data >> 16);
							SendDICLK(m_SSCdata.m_data );

							m_SSCdata.m_data = 0;
							m_SSCdata.m_len = 0;
						}
						if (m_SSCdata.m_len == 16)
						{
							SendDICLK(m_SSCdata.m_data );
							m_SSCdata.m_data = 0;
							m_SSCdata.m_len = 0;
						}
					}
					else
					{
						m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
						m_calR0 = m_calR0 + m_SSCdata.m_len -32;
						m_SSCdata.m_data |= m_Tempdata >> m_calR0;
						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );

						m_SSCdata.m_data = m_Tempdata;
						m_SSCdata.m_len = m_calR0;
					}
				}
				if((m_SSCdata.m_len + m_alignSpace) <= 32)
				{
					m_SSCdata.m_len =  m_alignSpace + m_SSCdata.m_len;
					m_SSCdata.m_data = (m_SSCdata.m_data << m_alignSpace) ;
					if (m_SSCdata.m_len == 32)
					{
						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );

						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
					if (m_SSCdata.m_len == 16)
					{
						SendDICLK(m_SSCdata.m_data );
						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
				}
				else
				{
					m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
					m_calR0 = m_alignSpace + m_SSCdata.m_len -32;

					SendDICLK(m_SSCdata.m_data >> 16);
					SendDICLK(m_SSCdata.m_data );

					m_SSCdata.m_data = 0;
					m_SSCdata.m_len = 0;
					while(m_calR0 >= 32)
					{
						SendDICLK(0);
						SendDICLK(0);
						m_calR0 -= 32;
					}
					m_SSCdata.m_len = m_calR0;
				}

			}
		}
		else
		{
#ifdef DEBUG_CODE_L1
	  MyPrintf((char *)"*14-mGO=else\r\n");
#endif			
			//���� �յ� ��ͼ�� ����
			//========================================
//Directly sends pre-computed dot data,Typically lines, borders, separators Bypasses font logic completely

			if (m_GOrder == PRINT_CURVE )
			{
				p_PrinterData++; //�õ���ӡ�ķ���

				dummy = BUFFER_SHORT_LENGTH;//print_head_length >> 4;

				for (;dummy > 0;dummy--)
				{
					SendDICLK(*p_PrinterData++ );
				}
				m_SSCdata.m_len =0;
				m_calR0 = 0;

			}
			if (m_GOrder == PRINT_SPACE )
			{
				m_CharWide = *p_PrinterData;//�õ���ӡ�յ�Ŀ���

				if((m_SSCdata.m_len + m_CharWide) <= 32)
				{
					m_SSCdata.m_len =  m_CharWide + m_SSCdata.m_len;
					m_SSCdata.m_data = (m_SSCdata.m_data << m_CharWide) ;
					if (m_SSCdata.m_len == 32)
					{
						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );
						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
					if (m_SSCdata.m_len == 16)
					{
						SendDICLK(m_SSCdata.m_data );
						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
				}
				else
				{
					m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
					m_calR0 = m_CharWide + m_SSCdata.m_len -32;
					SendDICLK(m_SSCdata.m_data >> 16);
					SendDICLK(m_SSCdata.m_data );
					m_SSCdata.m_data = 0;
					m_SSCdata.m_len = 0;
					while(m_calR0 >= 32)
					{
						SendDICLK(0);
						SendDICLK(0 );
						m_calR0 -= 32;
					}
					m_SSCdata.m_len = m_calR0;
				}
			}
			if (m_GOrder == PRINT_MAP ) //Used for logos, QR codes, images (processed row-by-row)
			{
				g_SpeedEnstu = 0xA123;
				m_CharWide = ((*p_PrinterData) >> 4) & 0x3ff;
				m_WideZoom = (*p_PrinterData++) & 0xf;
				m_CharHigh = ((*p_PrinterData) >> 4) & 0x3ff;
				m_HighZoom = (*p_PrinterData++) & 0xf;
				m_alignSpace = *p_PrinterData++;
				m_calZe = m_CharHigh * m_HighZoom;
				//---------------�жϿɴ�ӡ����-------------------------
				if ((m_alignSpace & 0x8000) != 0)
				{
					//-----------�±�---------------------
					dummy = g_PrintLineCount + m_calZe - p_PrParmeters->m_PrintLineHigh;//��ӡ���и�
				}
				else
				{
					//-----------�ϱ�---------------------
					if(g_PrintLineCount < m_calZe)
						dummy = g_PrintLineCount;
					else
						dummy = -1;
				}
				m_alignSpace &= 0x7fff;//ȥ�����λ�����¶����־
				//---------------��ӡ�հ׵�
				m_calZe = m_CharWide * m_WideZoom;
				if (dummy < 0)
				{
					if ((m_SSCdata.m_len + m_calZe) >= 32)
					{
						m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
						m_SSCdata.m_len = m_calZe + m_SSCdata.m_len - 32;

						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );
						m_SSCdata.m_data = 0;
						while(m_SSCdata.m_len >= 32)
						{
							SendDICLK(0);
							SendDICLK(0);
							m_SSCdata.m_len -= 32;
						}
					}
					else
					{
						m_SSCdata.m_len += m_calZe;
						m_SSCdata.m_data = m_SSCdata.m_data << m_calZe;
					}
					if ((m_SSCdata.m_len + m_alignSpace) >= 32)
					{
						m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
						m_SSCdata.m_len = m_alignSpace + m_SSCdata.m_len - 32;

						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );

						while(m_SSCdata.m_len >= 32)
						{
							SendDICLK(0);
							SendDICLK(0);
							m_SSCdata.m_len -= 32;
						}
					}
					else
					{
						m_SSCdata.m_len += m_alignSpace;
						m_SSCdata.m_data = m_SSCdata.m_data << m_alignSpace;
					}

					m_IndexCounter += addpar;
					m_GOrder = p_PrParmeters->m_ListIndex[m_IndexCounter];
					continue;
				}
				//=--------------��ӡʵ������------------------------------------------

				m_calR0 = (dummy * DiV_config[m_HighZoom]) >> 16;//�õ�����
				//---------�õ�ͼ�ο����ֽ�
				m_calZe = m_CharWide >> 4;
				if ((m_CharWide & 0xf) != 0)
				{
					m_calZe++;
				}
				//������ʼ��ַ
				//--------------------
				p_PrinterData  +=  m_calR0 * m_calZe;
				//--------------------
				dummy = m_CharWide;
				while (m_CharWide > 16)
				{
					m_Dotdata = *p_PrinterData++;
					dummy = 16;
					while(dummy!=0)
					{
						m_Tempdata = (m_Dotdata >> (dummy - 4)) & 0xf;
						m_calR0 = m_WideZoom << 2;
						m_Tempdata = m_Tempdata + ((m_WideZoom -1)<< 4);//
						m_Tempdata = Config_zoom[m_Tempdata];//�õ��Ŵ�������
						//-------------��������
						if((m_SSCdata.m_len + m_calR0) <= 32)
						{
							m_SSCdata.m_len =  m_calR0 + m_SSCdata.m_len;
							m_SSCdata.m_data = (m_SSCdata.m_data << m_calR0) | m_Tempdata;
							if (m_SSCdata.m_len == 32)
							{
								SendDICLK(m_SSCdata.m_data >> 16);
								SendDICLK(m_SSCdata.m_data );

								m_SSCdata.m_data = 0;
								m_SSCdata.m_len = 0;
							}
							if (m_SSCdata.m_len == 16)
							{
								SendDICLK(m_SSCdata.m_data );
								m_SSCdata.m_data = 0;
								m_SSCdata.m_len = 0;
							}
						}
						else
						{
							m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
							m_calR0 = m_calR0 + m_SSCdata.m_len -32;
							m_SSCdata.m_data |= m_Tempdata >> m_calR0;
							SendDICLK(m_SSCdata.m_data >> 16);
							SendDICLK(m_SSCdata.m_data );
							m_SSCdata.m_data = m_Tempdata;
							m_SSCdata.m_len = m_calR0;
						}

						dummy -= 4;
					}
					m_CharWide -= 16;
				}
				if (m_CharWide > 0)
				{
					//����ʣ������

					m_Dotdata = *p_PrinterData++;
					dummy = m_CharWide;
					while(dummy!=0)
					{
						if (dummy > 4)
						{
							m_Tempdata = (m_Dotdata >> (dummy - 4)) & 0xf;
							m_calR0 = m_WideZoom << 2;
							dummy -= 4;
						}
						else
						{
							m_Tempdata = m_Dotdata & 0xf;
							m_calR0 = m_WideZoom * dummy;
							dummy = 0;
						}
						m_Tempdata = m_Tempdata + ((m_WideZoom -1)<< 4);//
						m_Tempdata = Config_zoom[m_Tempdata];//�õ��Ŵ�������
						//-------------��������
						if((m_SSCdata.m_len + m_calR0) <= 32)
						{
							m_SSCdata.m_len =  m_calR0 + m_SSCdata.m_len;
							m_SSCdata.m_data = (m_SSCdata.m_data << m_calR0) | m_Tempdata;
							if (m_SSCdata.m_len == 32)
							{
								SendDICLK(m_SSCdata.m_data >> 16);
								SendDICLK(m_SSCdata.m_data );
								m_SSCdata.m_data = 0;
								m_SSCdata.m_len = 0;
							}
							if (m_SSCdata.m_len == 16)
							{
								SendDICLK(m_SSCdata.m_data );
								m_SSCdata.m_data = 0;
								m_SSCdata.m_len = 0;
							}
						}
						else
						{
							m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
							m_calR0 = m_calR0 + m_SSCdata.m_len -32;
							m_SSCdata.m_data |= m_Tempdata >> m_calR0;
							SendDICLK(m_SSCdata.m_data >> 16);
							SendDICLK(m_SSCdata.m_data );
							m_SSCdata.m_data = m_Tempdata;
							m_SSCdata.m_len = m_calR0;
						}

					}
				}
				if((m_SSCdata.m_len + m_alignSpace) <= 32)
				{
					m_SSCdata.m_len =  m_alignSpace + m_SSCdata.m_len;
					m_SSCdata.m_data = (m_SSCdata.m_data << m_alignSpace) ;
					if (m_SSCdata.m_len == 32)
					{
						SendDICLK(m_SSCdata.m_data >> 16);
						SendDICLK(m_SSCdata.m_data );
						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
					if (m_SSCdata.m_len == 16)
					{
						SendDICLK(m_SSCdata.m_data );
						m_SSCdata.m_data = 0;
						m_SSCdata.m_len = 0;
					}
				}
				else
				{
					m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len);
					m_calR0 = m_alignSpace + m_SSCdata.m_len -32;
					SendDICLK(m_SSCdata.m_data );
					m_SSCdata.m_data = 0;
					m_SSCdata.m_len = 0;
					while(m_calR0 >= 32)
					{
						SendDICLK(0);
						SendDICLK(0);
						m_calR0 -= 32;
					}
					m_SSCdata.m_len = m_calR0;
				}
			}
		}
		m_IndexCounter += addpar; //Move to next glyph (this is +1 so left---> right)
		m_GOrder = p_PrParmeters->m_ListIndex[m_IndexCounter];
	}
	//*********************����******************************************
	if(p_PrParmeters->m_PrintDir == PRINT_DIRECT_NOR) //Decides which side needs blank dots
	{
		m_calR0 = p_PrParmeters->m_RightFreeDot + g_dotSwitch ; //This will print remaining empty space is on the right side
	}
	else
	{//m_calR0 = number of blank dots still needed to complete the line.
		m_calR0 = p_PrParmeters->m_LeftFreeDot + g_dotSwitch; //This will print remaining empty space is on the right side
	}                                         //g_dotSwitch = fine alignment correction./
	if((m_SSCdata.m_len + m_calR0) == 0) //if there is nothing to send then exit 
	{
		g_SendFlag = DATA_SEND_OK;//if both are zero then, No dot data, no padding and nothing to print on this line
		return; //this will return from function
	}
	if((m_SSCdata.m_len + m_calR0) <= 32) //Case 1: total bits fit within one 32 bit word
	{//Existing buffered bits + trailing blanks fit in = 32 bits. Can be handled without overflow
		m_SSCdata.m_len =  m_calR0 + m_SSCdata.m_len; //Update buffer length
		m_SSCdata.m_data = (m_SSCdata.m_data << m_calR0) ; //Shift data to make room for blanks/
		if (m_SSCdata.m_len == 32) //If buffer reaches exactly 32 bits --> send two words
		{
			SendDICLK(m_SSCdata.m_data >> 16);
			SendDICLK(m_SSCdata.m_data );
			m_SSCdata.m_data = 0;
			m_SSCdata.m_len = 0;
		}
		if (m_SSCdata.m_len == 16) //If buffer reaches exactly 16 bits ? send one word
		{
			SendDICLK(m_SSCdata.m_data );
			m_SSCdata.m_data = 0;
			m_SSCdata.m_len = 0;
		}
	}
	else //Case 2: Padding overflows 32 bits
	{
		m_SSCdata.m_data = m_SSCdata.m_data << (32 - m_SSCdata.m_len); //First, fill current word and flush it (Pad current data to full 32 bits.)
		m_calR0 = m_calR0 + m_SSCdata.m_len -32; //Calculate remaining blank dots after flush
		SendDICLK(m_SSCdata.m_data >> 16); //Send full 32-bit data
		SendDICLK(m_SSCdata.m_data );
		m_SSCdata.m_data = 0; //Reset buffer
		m_SSCdata.m_len = 0;  //Reset buffer
		while(m_calR0 >= 16) //Send remaining blanks in 16-bit blocks
		{
			SendDICLK(0);
			m_calR0 -= 16;
		}
		m_SSCdata.m_len = m_calR0; //Store leftover bits (<16) These bits will be combined with next data or flushed later.
	}
	//**************************************************************
	g_SendFlag = DATA_SEND_OK;
#ifdef DEBUG_CODE_L1
	  MyPrintf("g_SendFlag=%x\r\n",g_SendFlag);
#endif	
}

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Omit the legacy diagnostic receipt and configuration actions.
 * 2. Keep the guided report as the only self-test.
 * 3. Preserve the paper sensor routines.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
extern unsigned char bt_name[15];
extern 	uint8_t chip_id[6];
void SetStringTobuffer(char * buf)
{
	unsigned short i;	
	i = 0;
	while(buf[i])
	{
		receive_bufer[(*p_REAndSAcount)++] = buf[i++];
	}	
}
extern void GetPIN(char * pstr)	;
void SetSelftestData(void)
{
	char m_string[16];
	unsigned char m_buf[64];
	unsigned char m_mac[16];
	unsigned short m_type;
	unsigned short i,com,m_DaSpave;
	unsigned int m_judgeyear;

	__SETPRIMASK(); //Disable all maskable interrups
	PrinterParameterInt();  //Load printer parameters
	g_Receive_count = 0;//����ջ��������
	Receive_count = 0;//����ռ�����
	g_Order_count = 0;//���ȡ���Ĵ���	
	__RESETPRIMASK();  //Enables all interrupts globally
	g_SelfRunFlag = 0xAA;
//	g_DumpReceiveFlage = 0xAAAA;	
	PRINTER_PDL.SYS._POWER_EN();  //Set PA11 LOW to enable (Default state of this pin is Active HIGH)
	s_PrintParameters.m_LineSpace = 6;
	PRINTER_PDL.SYS._WDG_ReloadCounter();
	
#ifdef VALIDATION_TEST_CODE_CR1	
	SetStringTobuffer("\r\n  <<< POSIFLOW TEST PRINT >>>   \r\n");
#endif	

#ifdef DEBUG_CHAR_PRINTING
    SetStringTobuffer("A");
#else
	SetStringTobuffer("\r\n[PrinterInfo]\r\n");
	//SetStringTobuffer("System: SR588[ESC]\r\n");
  //Temp Comment	
	memset(m_buf,0,32);	
	sprintf(m_buf,"System: %s[ESC]\r\n",bt_name);
	SetStringTobuffer(m_buf);			
	
	
	SetStringTobuffer("Version: V1.34\r\n");  //Version change for EMS vendore test code deployment (V1.33.1 --->CR2 & V1.34 --->CR3)
	

	memset(m_buf,0,64);
PRINTER_PDL.SYS._PaperGapDet();			
sprintf(m_buf,"Modify:%s %s\r\n",CompileTime,	CompileDate);
	SetStringTobuffer(m_buf);

#ifdef VALIDATION_TEST_CODE_CR1
		sprintf(m_buf,"Checksum:%X\r\n",g_Flash_Calculated_Checksum);
		SetStringTobuffer(m_buf);
#endif 
	
	memset(m_buf,0,32);
	if(g_PowerVol > BATTERY_POWER_100)
	{//100%

		sprintf(m_buf,"Vol:%.02fV  100%%\r\n",(float)g_PowerVol/1000);	
	}
	else if(g_PowerVol > BATTERY_POWER_70)
	{//60%
		sprintf(m_buf,"Vol:%.02fV  60%%\r\n",(float)g_PowerVol/1000);	
	}		
	else if(g_PowerVol > BATTERY_POWER_30)
	{//30%
		sprintf(m_buf,"Vol:%.02fV  30%%\r\n",(float)g_PowerVol/1000);	
	}		
	else
	{
		// <10%
		sprintf(m_buf,"Vol:%.02fV  <10%%\r\n",(float)g_PowerVol/1000);	
	}		
	SetStringTobuffer(m_buf);
	
	
	

	
	memset(m_buf,0,32);
	sprintf(m_buf,"Temp: %d\r\n",PRINTER_PDL.ADC._GetPTemperature());
	SetStringTobuffer(m_buf);

	SetStringTobuffer("Milemeter:0.246m\r\n");
	SetStringTobuffer("Encode:ASCII\r\n");	
	SetStringTobuffer("Codepage:CP437\r\n");		
	SetStringTobuffer("MBCS:ENABLE\r\n");	
	SetStringTobuffer("CmdEnlarge: ENABLE\r\n");	
	SetStringTobuffer("FontSize:Normal\r\n");	
	
	
	SetStringTobuffer("[BlueToothInfo]\r\n");
	memset(m_buf,0,32);	
	sprintf(m_buf,"BT Name: %s\r\n",bt_name);
	SetStringTobuffer(m_buf);	
	memset(m_string,0,16);		
	GetPIN(m_string);
	sprintf(m_buf,"BT PWD: %s\r\n",m_string);
	SetStringTobuffer(m_buf);	
	SetStringTobuffer("BT Mode: BR/EDR+BLE\r\n");	
	memset(m_buf,0,32);
	sprintf(m_buf,"MAC:%02X-%02X-%02X-%02X-%02X-%02X\r\n",chip_id[5],chip_id[4],chip_id[3],chip_id[2],chip_id[1],chip_id[0]);	
	SetStringTobuffer(m_buf);	
	SetStringTobuffer("BT Ver: Ver1.2.5\r\n");	
	
	SetStringTobuffer("[FontInfo]\r\n");	
	
	SetStringTobuffer("ASCII: 12x24,9x17\r\n");		
	SetStringTobuffer("DODEPAGE: 12x24,9x17\r\n");		
	
	SetStringTobuffer("[QRTest]\r\n");		
	
	i =0;
	while(QRTest_S[i] != 0xFF)  //Insert QR test data
	{
		receive_bufer[(*p_REAndSAcount)++] = QRTest_S[i++];
	}	
	receive_bufer[(*p_REAndSAcount)++] = 0x0D;
	SetStringTobuffer("[BT ADDR]\r\n");			
	
	memset(m_buf,0,64);
	i =0;
	while(Barcodetest_S[i]) //create Barcodetest_S string  
	{
		m_buf[i] = Barcodetest_S[i];
		i++;
	}
	
		memset(m_mac,0,16);
	
		sprintf(m_mac,"%02X%02X%02X%02X%02X%02X",chip_id[5],chip_id[4],chip_id[3],chip_id[2],chip_id[1],chip_id[0]);	
	
	i = 0;
	while(m_mac[i]) 
	{
		m_buf[6+i] = m_mac[i];
		i++;
	}	
	
	i =0;
	while(m_buf[i] )
	{
		receive_bufer[(*p_REAndSAcount)++] = m_buf[i];
		printf("%02X ",m_buf[i]);
		i++;
	}		
	 
	for (i=0x20;i<0x100;i++)   //Store ASCII characters from 0x20 to 0xFF into receive buffer 
	{
		receive_bufer[(*p_REAndSAcount)++] = i;
	}
	receive_bufer[(*p_REAndSAcount)++] = 0x0D; //Escape character
	receive_bufer[(*p_REAndSAcount)++] = 0x0D; //Escape character

	i =0;
	while(SelfTest_COM[i]) //Add COM test command for serial communication
	{
		receive_bufer[(*p_REAndSAcount)++] = SelfTest_COM[i++];
	}
#endif	
	receive_bufer[(*p_REAndSAcount)++] = 0x0D;
	receive_bufer[(*p_REAndSAcount)++] = 0x0D;
//	receive_bufer[(*p_REAndSAcount)++] = 0x12;
//	receive_bufer[(*p_REAndSAcount)++] = 0xAD;//����DUMPģʽ
	receive_bufer[(*p_REAndSAcount)++] = 0x1B;
	receive_bufer[(*p_REAndSAcount)++] = 0x40;       //Printer Reset command 
//	receive_bufer[(*p_REAndSAcount)++] = 0x1B;
//	receive_bufer[(*p_REAndSAcount)++] = 0x31;
//	receive_bufer[(*p_REAndSAcount)++] = 0x06;

//	receive_bufer[(*p_REAndSAcount)++] = 0x12;
//	receive_bufer[(*p_REAndSAcount)++] = 0x11;

	(*p_SaveDrREcount) = (*p_REAndSAcount);

	PRINTER_PDL.SYS._WDG_ReloadCounter();
}

void SetSerialContrl(unsigned char baudvalue)
{
	const char*  p_SetDataParity;
	unsigned char i;

	switch(baudvalue&0xF)
	{
		case 0x0:
			p_SetDataParity = SelfTestD_Ctrl;
			break;
		case 0x1:
			p_SetDataParity = SelfTestD_XFCtrl;
			break;
	}
	i =0;
	while(p_SetDataParity[i])
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] =p_SetDataParity[i++];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
	for(i=0;i<4;i++)
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}


}
void DefaultSet(void)
{

	unsigned char i;
	i =0;
	while(Setresort[i])
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] =Setresort[i++];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
	for(i=0;i<4;i++)
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}


}

void SetSoftwarePart(unsigned char baudvalue)
{
	const char*  p_SetDataParity;
	unsigned char i;

	i =0;
	p_SetDataParity = Setenergy;
	while(p_SetDataParity[i])
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] =p_SetDataParity[i++];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}

	(*p_REAndSAcount)++;//�������õ������ݸ���
	receive_bufer[(*p_SaveDrREcount)++] = (6 - baudvalue) + 0x30;
	(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	for(i=0;i<4;i++)
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}


}

void SetPrintFont(unsigned char baudvalue)
{
	const char*  p_SetDataParity;
	unsigned char i;

	switch(baudvalue&0xF)
	{
		case 0x0:
			p_SetDataParity = GB2312_24x24;
			break;
		case 0x1:
			p_SetDataParity = GB18030_24x24;
			break;
		case 0x2:
			p_SetDataParity = GB2312_16x16;
			break;
	}

	i =0;
	while(p_SetDataParity[i])
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] =p_SetDataParity[i++];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
	for(i=0;i<4;i++)
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}


}


void SetPrtintDir(unsigned char baudvalue)
{
	const char*  p_SetDataParity;
	unsigned char i;

	switch(baudvalue&0xF)
	{
		case 0x0:
			p_SetDataParity = Self_Forward;
			break;
		case 0x1:
			p_SetDataParity = Self_Reverse;
			break;
	}

	i =0;
	while(p_SetDataParity[i])
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] =p_SetDataParity[i++];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
	for(i=0;i<4;i++)
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}


}

void SetPrtintDataParity(unsigned char baudvalue)
{
	const char*  p_SetDataParity;
	unsigned char i;

	SetDataBaud(g_cruve_arry[1]);
	switch(baudvalue&0x3)
	{
		case 0x0:
			p_SetDataParity = SelfTestD_8N1;
			break;
		case 0x1:
			p_SetDataParity = SelfTestD_8O1;
			break;
		case 0x2:
			p_SetDataParity = SelfTestD_8E1;
			break;
		case 0x3:
			p_SetDataParity = SelfTestD_7E1;
			break;
		case 0x4:
			p_SetDataParity = SelfTestD_8N1;
	}
	i =0;
	while(p_SetDataParity[i])
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] =p_SetDataParity[i++];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
	for(i=0;i<4;i++)
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
}
void SetDataBaud(unsigned char baudvalue)
{
	const char*  p_SetDataBaude;
	unsigned char i;

	switch(baudvalue&0xF)
	{
		case 0x0:
	//150
			p_SetDataBaude = SelfTestD_150;
			break;
		case 0x1:
	//300
			p_SetDataBaude = SelfTestD_300;
			break;
		case 0x2:
	//600
			p_SetDataBaude = SelfTestD_600;
			break;
		case 0x3:
	//1200
			p_SetDataBaude = SelfTestD_1200;
			break;
		case 0x4:
	//2400
			p_SetDataBaude = SelfTestD_2400;
			break;
		case 0x5:
	//4800
			p_SetDataBaude = SelfTestD_4800;
			break;
		case 0x6:
	//9600
			p_SetDataBaude = SelfTestD_9600;
			break;
		case 0x7:
	//19200  0000
			p_SetDataBaude = SelfTestD_19200;
			break;
		case 0x8:
	//19200  0000
			p_SetDataBaude = SelfTestD_38400;
			break;
		case 0x9:
	//19200  0000
			p_SetDataBaude = SelfTestD_57600;
			break;
		case 0xA:
	//19200  0000
			p_SetDataBaude = SelfTestD_115200;
			break;
	}
	i =0;
	while(p_SetDataBaude[i])
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] =p_SetDataBaude[i++];
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
}

void SetPrtintDataBaud(unsigned char baudvalue)
{

	unsigned char i;

	SetDataBaud(baudvalue);
	for(i=0;i<4;i++)
	{
		(*p_REAndSAcount)++;//�������õ������ݸ���
		receive_bufer[(*p_SaveDrREcount)++] = 0x0D;
		(*p_SaveDrREcount) = (*p_SaveDrREcount) & MASK_DATA;
	}
}
//������
#endif
unsigned short GetDETPaper(void)
{
	unsigned short dat;
	#ifdef AD_PAPER_GAP_FX
	dat = 1200 - g_PaperGapAD;
	#endif
	#ifndef AD_PAPER_GAP_FX
	dat = g_PaperGapAD;
	#endif
	return dat;

}

//������

unsigned short GetPaper(void)
{
	unsigned short dat;
	#ifdef AD_PAPER_FX
	//dat = 1200 - PRINTER_PDL.ADC._GetRefPhotoelectric();
	dat = 1200 - g_PaperOutAD;
	#endif
	#ifndef AD_PAPER_FX
	//dat = PRINTER_PDL.ADC._GetRefPhotoelectric();
	dat = g_PaperOutAD;
	#endif
	
	
	return dat;

}
 /****************************************************************************
 * �������� PrinterLPS()
 * ��  �ܣ����ȱֽ

 ****************************************************************************/
 void PrinterLPS(void)   //Runs in while()
 { 
 	unsigned int count;
	 	unsigned int DelayCount;
	 unsigned char data;
 	g_LPSStatus = GetPaper();//AD_Value[1]>>4;
 	PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog
  	if(g_LPSStatus < g_PE_Standard)
 	{
 		for(count = 0;count<0xA50;count++);
		//g_PaperOutAD = PRINTER_PDL.ADC._GetRefPhotoelectric();
		g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
			
  		g_LPSStatus = GetPaper();// AD_Value[1]>>4;
		if(g_LPSStatus > g_PE_Standard)
 		{
 			return;
 		}
 		for(count = 0;count<0x200;count++);
		//g_PaperOutAD = PRINTER_PDL.ADC._GetRefPhotoelectric();
		g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
			
 		g_LPSStatus = GetPaper();// AD_Value[1]>>4;
 		if(g_LPSStatus > g_PE_Standard)
 		{
 			return;
 		}
 	//	g_PaperEnd = 0xAA55;

		count= 0;
		g_sysTime = 0;
		g_sysTime = 0;
		 
		
 lps_feed:
		DelayCount = 0;
 		while(g_LPSStatus < g_PE_Standard)  //If paper not detected then this loop execute
 		{
			if((g_sysTime == 1000)||(g_sysTime == 2000)||(g_sysTime == 3000))
			{
				PRINTER_PDL.SYS._BEEP_EN();
				Delay1ms(100);			
				PRINTER_PDL.SYS._BEEP_DIS();
				Delay1ms(100);	
				g_sysTime++;
				g_sysTime++;
			}

			
			
			g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
				
 			g_LPSStatus = GetPaper();//AD_Value[1]>>4; 
 			PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog
#ifdef DEBUG_BT_MESSAGE_ENABLE
		MyPrintf("------------_GetKey_LF!=0\r\n--------");
#endif			
 			while(PRINTER_PDL.SYS._GetKey_LF() == 0)   //This check if User feed button pressed during paper is not present if button pressed then loop execute
 			{
#ifdef DEBUG_BT_MESSAGE_ENABLE
		MyPrintf("------------_GetKey_LF\r\n--------");
#endif				
				Delay1ms(10);
				DelayCount++;
				
				if(DelayCount > 500)
				{
						//�ָ�Ĭ��ֵ
					g_LedPFlag = 0;
					PRINTER_PDL.SYS._LED_Stauts_ON();
					PRINTER_PDL.SYS._LED_Stauts_ON();
					PRINTER_PDL.SYS._LED_Stauts_ON();
#ifdef DEBUG_BT_MESSAGE_ENABLE
		MyPrintf("------------Before_PrinterConfigLPS\r\n--------");
#endif					
					PrinterConfigInt();
					PRINTER_PDL.SYS._WDG_ReloadCounter();
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE		//SavePrinterConfig() is commented out, as saving printer configuration to flash is not required and the paper feed issue is resolved.					
					//		SavePrinterConfig();                      //(Modify: Kajal 28 Mar 2026) -->Commented
			//		PRINTER_PDL.SYS._WDG_ReloadCounter();         //(Modify: Kajal 28 Mar 2026) -->Commented
			//		ReadPrinterConfig();                          //(Modify: Kajal 28 Mar 2026) -->Commented
#endif					
					Delay1ms(2000);
					DelayCount = 0;
					g_LedPFlag = 0xA100;
				}
 			}
			
			if(PRINTER_PDL.SYS._GetKey_LF())
			{
				DelayCount = 0;				
			}
			g_LedPFlag = 0xA100;
			if(Receive_count)
			{
				__SETPRIMASK();   // ʹ�ܴ���1�ж�
				Receive_count--;
				__RESETPRIMASK();//��ֹ����1�ж�

				data = receive_bufer[g_Order_count++];
				g_Order_count &= MASK_DATA;
				NpReturnStatus(data);
				
			}



 		}
		g_LedPFlag = 0;
		g_LedPFlag = 0;
		g_LedPFlag = 0;
		//SET_L_LED;		  // turn LED  on
		PRINTER_PDL.SYS._LED_Stauts_OFF();


	
		g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
			
 		for(count = 0;count<50;count++);
 		PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog
 		for(count = 0;count<0xA00;count++);
 		g_LPSStatus = GetPaper();//AD_Value[1]>>4;
 		if(g_LPSStatus < g_PE_Standard)
 		{
 			goto lps_feed;
 		}
 			
		g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
	
		PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog
 		for(count = 0;count<0x150;count++);
 		g_LPSStatus = GetPaper();//AD_Value[1]>>4;
 		if(g_LPSStatus < g_PE_Standard)
 		{
 			goto lps_feed;
 		}
		#ifdef AUTO_PAPERFEED
		for(count = 0;count<0x200000;count++)
			PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog
			AutoMOTORUN();
		#endif
		#ifdef PRINTER_AND_USB
		for(count = 0;count<0x800;count++)
			PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog
		#endif
		#ifndef PRINTER_AND_USB
		for(count = 0;count<0x200000;count++)
			PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog
		#endif


		g_DetPaperValueFlag = 0xA5EF;
		g_DetPV_Count = 0;


		#ifdef PRINTER_LABEL
		if(g_PaperType == 0)
		{
			Delay1ms(4000);
			//RunFeedLabPaperLPS();
			RunFeedLabPaper();
		}
		#endif


		while(Receive_count)
		{
				__SETPRIMASK();   // ʹ�ܴ���1�ж�
				Receive_count--;
				__RESETPRIMASK();//��ֹ����1�ж�

				data = receive_bufer[g_Order_count++];
				g_Order_count &= MASK_DATA;
				NpReturnStatus(data);
				
		}

		s_PrintOrderstr.m_GetdataPos = 0;

		//if(s_PrintParameters.m_InterFace == INTERFACE_SERIAL)
		//{
		//	SET_L_BUSY_S;
		//}
		//else
		//{
		//	SET_L_BUSY_P;
		//}
			g_ProFlagVelue = 0xaa00;
	//	PrinterIdle();//���ô�ӡ������
		#ifdef RD_TYPE_PARALLEL
		#ifdef RD_PARALLEL_PE
		SET_L_PE_P;
		#endif
		#endif

		PRINTER_PDL.SYS._LED_Stauts_OFF();


 		g_PaperEnd = 0;
		#ifdef RD_TYPE_PARALLEL
		PRINTER_PDL.PARALLEL._ClearPE();
		#endif
 	}
}




void GetLabPaperSta(void)
{
	unsigned short i,j,sw;
	unsigned int count;
		unsigned short RunstarStepTime,StepTime;
	unsigned short Feedcont;
	double a,valu_a;
	PRINTER_PDL.SYS._Drive_Power_EN();

	for(i=0;i<30;i++)
	{
		Delay1ms(2);
		PRINTER_PDL.SYS._PaperGapDet();	
		SetFreValue(PRINTER_PDL.SYS._PaperGapDet());
	}
	sw = 0;
	
	count = 3200;
	valu_a = 0;
	RunstarStepTime = 3000;
	j=0;
	Feedcont =0;
	while(count--)
	{
		
		PRINTER_PDL.MOTO._MotoDisable();
		
		PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
		g_MotoAll++;
		PRINTER_PDL.MOTO._SetMotoOutputPWM(PrintMotoHalfStep[g_MotoAll  & 7],400);
		g_Tim3ProFlag = 0;
		
	//	GetNoPaperStatus();	
		if(RunstarStepTime > (j * 100))
		{
			StepTime = RunstarStepTime - j * 100;
		}
		else
		{
			StepTime = 0;
		}		
		if(StepTime < 900)
		{
			StepTime = 900;
		}			
		j++;
		
		PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(StepTime);
		while(g_Tim3ProFlag == 0);


		g_PaperGapAD = PRINTER_PDL.SYS._PaperGapDet();		
		
		
		if((g_MotoAll & 1) == 0)
		{
			if(Feedcont < 32)
			{
				Feedcont++;
			}
			SetFreValue(GetDETPaper());//���ò������ֵ
			if(Feedcont > 31)
			{
				if(sw == 0)
				{
					linearRegression_31();
					sw = 1;
				}
				else
				{
					sw = 0;
					linearRegression_32(&a);
					if(valu_a < a)
					{
						valu_a = a;
					}
					printf("%3.3f ",a);
				}
			}				
		}
		

	}	
		
//	PRINTER_PDL.RS232._SendChar(0xAA);
//	PRINTER_PDL.RS232._SendChar(0);
//	
//	PRINTER_PDL.RS232._SendChar(data_L);
//	PRINTER_PDL.RS232._SendChar(data_L>>8);

//	PRINTER_PDL.RS232._SendChar(data_H);
//	PRINTER_PDL.RS232._SendChar(data_H>>8);
	


	s_PrintrConfig.m_PE_LabValue_H =  ((unsigned short)valu_a * 2 )/3;//data_H- (i *5);//5

	printf("s_PrintrConfig.m_PE_LabValue_H:%d \r\n",s_PrintrConfig.m_PE_LabValue_H);

	if(s_PrintrConfig.m_PE_LabValue_H < 10 )
	{
		//����ֽ
		g_PaperType = 1;
		s_PrintrConfig.m_InterFace = 1;
	}
	else
	{
		g_PaperType = 0;
		s_PrintrConfig.m_InterFace = 0;
	}
#ifdef PF_ISSUE_SOLUTION_CR3_RELEASE		//SavePrinterConfig() is commented out, as saving printer configuration to flash is not required and the paper feed issue is resolved.	
	// SavePrinterConfig();   //(Modify: Kajal 28 Mar 2026)
#endif	
//	// MyPrintf("s_PrintrConfig.m_PE_LabValue_H: %04X  g_PaperType= %d\r\n",s_PrintrConfig.m_PE_LabValue_H ,g_PaperType);
	
	if(g_PaperType == 0)
	{
		RunFeedLabPaper();
	}
	PRINTER_PDL.MOTO._MotoDisable();
	PRINTER_PDL.SYS._Drive_Power_DIS();
}
void RunFeedLabPaper(void)
{	
	unsigned short j,k,Feedcont,count,runcount,m_SpaceStatus,sw;
	unsigned short StepTime;
	unsigned short RunstarStepTime;
	double a;
	sw = 0;
//	SET_H_VCC_CON;//�رճ��
	g_DetPaperValueFlag = 0xA5EF;
	g_DetPV_Count = 0;

	m_SpaceStatus = 0;
	PRINTER_PDL.SYS._Drive_Power_EN();

	RunstarStepTime = 3000;
	PRINTER_PDL.MOTO._SetMotoOutputPWM(PrintMotoHalfStep[g_MotoAll  & 7],500);
	g_Tim3ProFlag = 0;
	PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(RunstarStepTime);
	while(g_Tim3ProFlag == 0)
	{
	}

	RunstarStepTime = 3000;

	j = 0;
	k = 0;
	Feedcont = 0;
	count = 4800;
	while(count--)
	{

		PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
		g_MotoAll++;
		PRINTER_PDL.MOTO._SetMotoOutputPWM(PrintMotoHalfStep[g_MotoAll  & 7],400);
		
		if(RunstarStepTime > (j * 100))
		{
			StepTime = RunstarStepTime - j * 100;
		}
		else
		{
			StepTime = 0;
		}		
		if(StepTime < 950)
		{
			StepTime = 950;
		}
		g_Tim3ProFlag = 0;
		PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(StepTime);
		while(g_Tim3ProFlag == 0)
		{
	
		}
		k++;
		j++;

		g_PaperOutAD = PRINTER_PDL.SYS._PaperOutDet();
		g_LPSStatus = GetPaper();//AD_Value[1]>>4;

		if(g_LPSStatus < g_PE_Standard)
		{
				
			PRINTER_PDL.MOTO._MotoDisable();
			PRINTER_PDL.SYS._Drive_Power_DIS();			
			return;				
		}		
		if((g_MotoAll & 1) == 0)
		{
			if(Feedcont < 32)
			{
				Feedcont ++;
			}
			SetFreValue(g_PaperOutAD);//���ò������ֵ
			if(Feedcont > 31)
			{
				if(sw == 0)
				{
					linearRegression_31();
					sw = 1;
				}
				else
				{
					sw = 0;
					linearRegression_32(&a);
					if(a > s_PrintrConfig.m_PE_LabValue_H)
					{
						m_SpaceStatus = 0xA501;
					}
				}
			}				
		}
		if(m_SpaceStatus == 0xA501)
		{
			m_SpaceStatus = 0;
			//runcount = (s_PrintrConfig.m_HotLineTOPD + s_PrintrConfig.m_HotLineTOOUT )*32;
#ifdef DEBUG //4th Log
			runcount = (s_PrintrConfig.m_HotLineTOPD + 6 )*32;   //Added Fixed Value (Paper Feed issue Kajal:13 mar 2026 16:42)
			MyPrintf("runcount=%d\r\n",runcount);
#else		
			runcount = (s_PrintrConfig.m_HotLineTOPD + 6 )*32;
#endif				
			#ifdef RD_D20
			runcount = s_PrintrConfig.m_HotLineTOPD * 32  + s_PrintrConfig.m_HotLineTOOUT*32 -32;//  - 8- 4;//��⵽ֽ�����������ߵ������ߵĲ�����
			#endif
			
			#ifdef RD_TYPE_D30
			runcount = s_PrintrConfig.m_HotLineTOPD * 32  + s_PrintrConfig.m_HotLineTOOUT*32;//  - 8- 4;//��⵽ֽ�����������ߵ������ߵĲ�����
			#endif
			
			
			//PrintLineTest();

			break;
		}
	}
		g_Tim3ProFlag = 0;
	//	GetNoPaperStatus();
		//	PRINTER_PDL.SYS._STB_A_EN();
		//PRINTER_PDL.SYS._STB_B_EN();	
		//PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(10000);
//		while(g_Tim3ProFlag == 0)
		{
			
		}		
		//--ֽ���ٴ�ʶ��
		PRINTER_PDL.SYS._STB_A_DIS();
		PRINTER_PDL.SYS._STB_B_DIS();		
	
	StepTime = 950;
	for(;runcount>0;runcount--)
	{
#ifdef DEBUG
		MyPrintf("RunModeC:%d ",runcount);
#endif		
		PRINTER_PDL.SYS._WDG_ReloadCounter(); //reload the watchdog ��װ�ؿ��Ź���ʱ��
		g_MotoAll++;
		SetMotoPWM(PrintMotoHalfStep[g_MotoAll  & 7],300);
		g_Tim3ProFlag = 0;
	//	GetNoPaperStatus();
		PRINTER_PDL.SERVICE._ServiceIRQ_A_EN(StepTime);
		while(g_Tim3ProFlag == 0)
		{
			
		}		

		
		
	}
//		SavePrinterConfig();
	PRINTER_PDL.MOTO._MotoDisable();
	PRINTER_PDL.SYS._Drive_Power_DIS();		

		PRINTER_PDL.SYS._STB_A_DIS();
		PRINTER_PDL.SYS._STB_B_DIS();	
}


void LED_SetStatus(unsigned char mleddat)
{
	if(mleddat&1)
	{
		PRINTER_PDL.SYS._LED_Stauts_ON();
	}
	else
	{
		PRINTER_PDL.SYS._LED_Stauts_OFF();
	}
	if(mleddat&2)
	{
		PRINTER_PDL.SYS._LED_BT_Link_ON();
	}
	else
	{
		PRINTER_PDL.SYS._LED_BT_Link_OFF();
	}		
	if(mleddat&4)
	{
		PRINTER_PDL.SYS._Charge_LED3_ON();
	}
	else
	{
		PRINTER_PDL.SYS._Charge_LED3_OFF();
	}		
	if(mleddat&8)
	{
		PRINTER_PDL.SYS._Charge_LED2_ON();
	}
	else
	{
		PRINTER_PDL.SYS._Charge_LED2_OFF();
	}				
	if(mleddat&0x10)
	{
		PRINTER_PDL.SYS._Charge_LED1_ON();
	}
	else
	{
		PRINTER_PDL.SYS._Charge_LED1_OFF();
	}	
	if(mleddat&0x20)
	{
		PRINTER_PDL.SYS._LED_Power_ON();
	}
	else
	{
		PRINTER_PDL.SYS._LED_Power_OFF();
	}	
}



void LedRun(void)
{
	unsigned short i;
	unsigned short mdat;
	mdat = 0x3F;
	LED_SetStatus(mdat);
	Delay1ms(300);		
	for(i=0;i<7;i++)
	{
		LED_SetStatus(mdat);
		Delay1ms(70);	
		mdat = mdat << 1;
	}
	Delay1ms(100);	
	mdat= 0xFFC0;
	for(i=0;i<6;i++)
	{
		LED_SetStatus(mdat);
		Delay1ms(70);	
		mdat = mdat >> 1;
	}	
	Delay1ms(100);	
	LED_SetStatus(0x21);

	
}




















