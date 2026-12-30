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
#include "macros.h"
/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Addition
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Reference chip ID storage owned by the device BSP in guided builds.
 * 2. Keep the BT unit from defining duplicate guided storage.
 * 3. Preserve existing chip ID users in the retained BT code.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
extern uint8_t chip_id[6];
#endif

/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Keep the legacy BT unit as chip ID owner for non-guided builds.
 * 2. Let the device BSP own chip ID storage in guided builds.
 * 3. Preserve the public chip ID symbol used by existing BT code.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
uint8_t chip_id[6]={0};
#endif

unsigned short g_Bt_Connect;

 #define CON_BT_Name_arry (0x1080000 - 0x2000)
 #define CON_BT_KEY_arry (0x1080000 - 0x1800)


/*
ÐÂ½¨servicesÊý×é¸ñÊ½ÈçÏÂ£º
byte0£ºservice uuid length, 0x10¼´16¸ö×Ö½Ú³¤¶ÈµÄuuid
byte1-16: uuid, 49535343-FE78-4AE5-8FA9-9FAFD205E455   
*/
uint8_t ble_service_uuid_test[] = {0x10,0x55,0xe4,0x05,0xd2,0xaf,0x9f,0xa9,0x8f,0xe5,0x4a,0x7d,0xfe,0x43,0x53,0x53,0x49};

/*
ÐÂ½¨ÌØÕ÷Êý×é¸ñÊ½ÈçÏÂ£º
byte0: ÌØÕ÷µÄÊôÐÔ,¼´´ËuuidÖ§³ÖµÄ¹¦ÄÜ¡£
    bit7-ExtendedProperites
    bit6-AuthenticatedSigned Writes
    bit5-Indicate
    bit4-Notify
    bit3-Write
    bit2-Write WithoutResponse
    bit1-Read
    bit0-Broadcast

byte1:characterisitic uuid length  
byte2-17:characterisitic uuid 
byte18:write/read payload length 
byte19-20:write/read payload
*/
//49535343-6daa-4d02-abf6-19569aca69fe
uint8_t ble_Characteristic_uuid_test_Wr[] = {0x08,0x10,0xfe,0x69,0xca,0x9a,0x56,0x19,0xf6,0xab,0x02,0x4d,0xaa,0x6d,0x43,0x53,0x53,0x49,0x01,0x00};
//49535343-1E4D-4BD9-BA61-23C647249616
uint8_t ble_Characteristic_uuid_test_tx[] = {0x10,0x10,0x16,0x96,0x24,0x47,0xc6,0x23,0x61,0xba,0xd9,0x4b,0x4d,0x1e,0x43,0x53,0x53,0x49,0x01,0x00};
//49535343-8841-43F4-A8D4-ECBE34729BB3
uint8_t ble_Characteristic_uuid_test_rx[] = {0x0c,0x10,0xb3,0x9b,0x72,0x34,0xbe,0xec,0xd4,0xa8,0xf4,0x43,0x41,0x88,0x43,0x53,0x53,0x49,0x01,0x00};
//49535343-aca3-481c-91ec-d85e28a60318
uint8_t ble_Characteristic_uuid_test_ctrl[] = {0x18,0x10,0x18,0x03,0xa6,0x28,0x5e,0xd8,0xec,0x91,0x1c,0x48,0xa3,0xac,0x43,0x53,0x53,0x49,0x01,0x00};
  
		
	
	
//ble ff000·þÎñ
uint8_t ble_service_uuid_lsps[] = {0x02,0x00,0xff};
uint8_t ble_Characteristic_uuid_lsps_tx[] = {0x10,0x02,0x01,0xff,0x01,0x00};
uint8_t ble_Characteristic_uuid_lsps_rx[] = {0x0c,0x02,0x02,0xff,0x01,0x00};
uint8_t ble_Characteristic_uuid_flow_ctrl[] = {0x10,0x02,0x3,0xff,0x01,0x01};   //Á÷¿ØµÄuuid


//ble FFF0·þÎñ
uint8_t ble_FFF0_service_uuid_lsps[] = {0x02,0xF0,0xFF};
uint8_t ble_FFF0_Characteristic_uuid_lsps_tx[] = {0x30,0x02,0xF1,0xff,0x01,0x00};
uint8_t ble_FFF0_Characteristic_uuid_lsps_rx[] = {0x0c,0x02,0xF2,0xff,0x01,0x00};



//ble 18F0·þÎñ
uint8_t ble_service_uuid_2[] = {0x02,0xf0,0x18};
uint8_t ble_Characteristic_uuid_lsps_tx2_1[] = {0x10,0x02,0xf0,0x2a,0x01,0x00};
uint8_t ble_Characteristic_uuid_lsps_rx2_2[] = {0x0c,0x02,0xf1,0x2a,0x01,0x00};

uint8_t ble_Characteristic_uuid_lsps_tx2_2[] = {0x0c,0x02,0xf1,0x2a,0x01,0x00};


//ble fee7·þÎñ
uint8_t ble_FEE7_service_uuid_lsps[] = {0x02,0xE7,0xFE};

uint8_t ble_FEE7_Characteristic_uuid_lsps_rx[] = {0x08,0x02,0xC7,0xFE,0x01,0x00};

uint8_t ble_FEE7_Characteristic_uuid_lsps_In[] = {0x20,0x02,0xC8,0xFE,0x01,0x00};

uint8_t ble_FEE7_Characteristic_uuid_lsps_tx[] = {0x02,0x02,0xC9,0xFE,0x01,0x00};


//uint8_t ble_service_uuid_3[] = {0x02,0x0a,0x18};
//uint8_t ble_Characteristic_uuid_lsps_tx3_1[] = {0x02,0x02,0x24,0x2a,0x01,0x00};
//uint8_t ble_Characteristic_uuid_lsps_tx3_2[] = {0x02,0x02,0x29,0x2a,0x01,0x00};
//uint8_t ble_Characteristic_uuid_lsps_tx3_3[] = {0x02,0x02,0x27,0x2a,0x01,0x00};
//uint8_t ble_Characteristic_uuid_lsps_tx3_4[] = {0x02,0x02,0x28,0x2a,0x01,0x00};
//uint8_t ble_Characteristic_uuid_lsps_tx3_5[] = {0x02,0x02,0x25,0x2a,0x01,0x00};	



uint8_t ble_service_uuid_3[] = {0x02,0x0A,0x18};
uint8_t ble_Characteristic_uuid_lsps_tx3_1[] = {0x02,0x02,0x24,0x2A,0x04,0x33,0x31,0x32,0x31};
uint8_t ble_Characteristic_uuid_lsps_tx3_2[] = {0x02,0x02,0x29,0x2A,0x02,0x30,0x31};
uint8_t ble_Characteristic_uuid_lsps_tx3_3[] = {0x02,0x02,0x27,0x2A,0x02,0x30,0x31};
uint8_t ble_Characteristic_uuid_lsps_tx3_4[] = {0x02,0x02,0x28,0x2A,0x02,0x30,0x31};
uint8_t ble_Characteristic_uuid_lsps_tx3_5[] = {0x02,0x02,0x25,0x2A,0x02,0x30,0x31};



  uint8_t ble_service_uuid_1[] = {0x10,0xf2,0xc3,0xf0,0xae,0xa9,0xfa,0x15,0x8c,0x9d,0x49,0xae,0x73,0x71,0x0a,0x81,0xe7};
//uint8_t ble_service_uuid_1[] = {0x10,0xf2,0xc3,0xf0,0xae,0xa9,0xfa,0x15,0x8c,0x9d,0x49,0xae,0x73,0x71,0x0a,0x81,0xe7};
  uint8_t ble_Characteristic_uuid_lsps_tx1[] = {0x3E,0x10,0x9f,0x9f,0x00,0xc1,0x58,0xbd,0x32,0xb6,0x9e,0x4c,0x21,0x9c,0xc9,0xd6,0xf8,0xbe,0x01,0x00};
//uint8_t ble_Characteristic_uuid_lsps_tx1[] = {0x3e,0x10,0x9f,0x9f,0x00,0xc1,0x58,0xbd,0x32,0xb6,0x9e,0x4c,0x21,0x9c,0xc9,0xd6,0xf8,0xbe,0x01,0x00};
	
#define IFLASH_NVRAM_ADDR 0x1000000+((512-4)*1024)
#define NVRAM_LEN 238//Nvram ³¤¶È170bytes,Ã¿×éNvram³¤¶ÈÎª34bytes,×î¶à¿É´æ´¢5×éÅä¶ÔÐÅÏ¢

uint16_t tx_handle=0;
uint16_t rx_handle=0;
uint16_t flow_ctrl_handle=0;


uint16_t tx_handle_FF00=0;
uint16_t rx_handle_FF00=0;
uint16_t flow_ctrl_handle_FF00=0;


uint16_t Wr_handle_4953=0;
uint16_t tx_handle_4953=0;
uint16_t rx_handle_4953=0;
uint16_t flow_ctrl_handle_4953=0;



uint16_t tx_handle_FFF0=0;
uint16_t rx_handle_FFF0=0;

uint16_t In_handle_FEE7=0;
uint16_t tx_handle_FEE7=0;
uint16_t rx_handle_FEE7=0;


uint16_t tx_handle_CDD0=0;
uint16_t rx_handle_CDD0=0;


uint16_t tx_handle_2AF0=0;
uint16_t rx_handle_2AF1=0;

uint16_t temp_handle_3E=0;



uint16_t ble_send_handle=0x2a;
//uint8_t bt_cod[3] = {0x24,0x04,0x04};

uint8_t bt_cod[3] = {0x80,0x06,0x04};

uint8_t NvramData[NVRAM_LEN]={0};


//write flash
uint8_t   ReserveNV(uint8_t* nvram);
extern tick SystickCount;

/*
 * Change Annotation
 * Author       : jatmukesh
 * Change Type  : Modification
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Exclude BT and radio SysTick vector roots in guided builds.
 * 2. Keep both original handlers unchanged for legacy radio operation.
 * 3. Leave unrelated device interrupt vectors available.
 */
#ifndef PSF20_EMS_TEST_CODE_V1_0
void BT_IRQHandler()
{
	while(IPC_have_data())
	{
		BT_ParseBTData();
	}

	BT_CONFIG &= (~(1<<BT_INIT_FLAG));
}

void SYSTICK_IRQHandler()
{
	SystickCount++;
	if(SystickCount>=TICK_MAX_VALUE)	SystickCount=0;
}

#endif


static uint8_t hex_lookup[16] = { '0', '1', '2', '3', '4', '5', '6', '7','8','9', 'a', 'b', 'c', 'd', 'e', 'f' };

static void array2hex(uint8_t* in, int inlen, uint8_t* out)
{
	int i;
	for (i = 0; i < inlen; ++i)
	{
		out[2 * i] = hex_lookup[in[inlen-1-i] >> 4];
		out[2 * i + 1] = hex_lookup[in[inlen-1-i] & 0x0f];
	}
}

void genBleAdvData3(uint8_t *ble_name,int ble_name_len,uint8_t *ble_mac,uint8_t *ble_adv_data)
{
    int index=0;
    //property
    ble_adv_data[index++]=0x02;
    ble_adv_data[index++]=0x01;
    ble_adv_data[index++]=0x02|0x04;
    //name
    ble_adv_data[index++]=(ble_name_len+1);
    ble_adv_data[index++]=0x09;//name flag
    for(int i=0;i<ble_name_len;i++)
    {
        ble_adv_data[index++]=ble_name[i];
    }
    //manufacturer info
    ble_adv_data[index++]=0x09;
    ble_adv_data[index++]=0xff;//manufacturer info flag
    ble_adv_data[index++]=0x00;
    ble_adv_data[index++]=0x00;
    for(int i=0;i<6;i++)
    {
        ble_adv_data[index++]=ble_mac[5-i];
    }
    //fill
    while(index<31)
    {
        ble_adv_data[index++]=0x00;
    }
}



unsigned short genBleAdvDataA(uint8_t *ble_name, int ble_name_len, uint8_t *ble_mac, uint8_t *ble_adv_data)
{
    int index = 0;
    //property
    ble_adv_data[index++] = 0x02;
    ble_adv_data[index++] = 0x01;
    ble_adv_data[index++] = 0x02;
		//f·þÎñ
    ble_adv_data[index++] = 0x11;
    ble_adv_data[index++] = 0x06;
    ble_adv_data[index++] = 0xF2;
    ble_adv_data[index++] = 0xC3;
    ble_adv_data[index++] = 0xF0;
    ble_adv_data[index++] = 0xAE;
    ble_adv_data[index++] = 0xA9;
    ble_adv_data[index++] = 0xFA;
    ble_adv_data[index++] = 0x15;
    ble_adv_data[index++] = 0x8C;
    ble_adv_data[index++] = 0x9D;
    ble_adv_data[index++] = 0x49;
    ble_adv_data[index++] = 0xAE;
    ble_adv_data[index++] = 0x73;
    ble_adv_data[index++] = 0x71;
    ble_adv_data[index++] = 0x0A;
    ble_adv_data[index++] = 0x81;
    ble_adv_data[index++] = 0xE7;	
	
  		
		return index;
}

unsigned short genBleAdvDataB(uint8_t *ble_name, int ble_name_len, uint8_t *ble_mac, uint8_t *ble_adv_data)
{
    int index = 0;

	
    //manufacturer info
    ble_adv_data[index++] = 0x09;
    ble_adv_data[index++] = 0xff; //manufacturer info flag
    ble_adv_data[index++] = 0x4B;
    ble_adv_data[index++] = 0x43;
    for (int i = 0; i < 6; i++)
    {
        ble_adv_data[index++] = ble_mac[5 - i];
    }	
    //property
    ble_adv_data[index++] = 0x02;
    ble_adv_data[index++] = 0x01;
    ble_adv_data[index++] = 0x02;	
		
    //name
    ble_adv_data[index++] = (ble_name_len + 1);
    ble_adv_data[index++] = 0x09; //name flag
    for (int i = 0; i < ble_name_len; i++)
    {
        ble_adv_data[index++] = ble_name[i];
    }
    ble_adv_data[index++] = 0x03;
    ble_adv_data[index++] = 0x02;
    ble_adv_data[index++] = 0xF0;	
    ble_adv_data[index++] = 0x18;			   
		
		
		return index;
}







void SetBTName(unsigned char *Pbabuf)
{
	unsigned char mbuff[48];
	unsigned short i;
	mbuff[0] = 0xA5;
	mbuff[1] = 0x5A;
	mbuff[2] = 0x55;
	mbuff[3] = 0xAA;
	
	mbuff[4] = strlen(Pbabuf);
	if(mbuff[4] == 0)
	{
		mbuff[0] = 0xFF;
		mbuff[1] = 0xFF;
		mbuff[2] = 0xFF;
		mbuff[3] = 0xFF;
	}	
	i = 0;
	while(Pbabuf[i])
	{
		mbuff[i+5] = Pbabuf[i];
		i++;
	}
	
	enc_erase_flash_32byte((unsigned int)CON_BT_Name_arry);
	enc_write_flash((unsigned int)CON_BT_Name_arry, mbuff, 32);	
}

void ReadBTName(unsigned char *Pbabuf)
{
	
#ifdef DEBUG_CODE_L1
 MyPrintf("*7-PBF=%s\r\n",Pbabuf);
 MyPrintf("*7-PBF=%x\r\n",Pbabuf);
#endif	
	unsigned int i;
	enc_read_flash((unsigned int)CON_BT_Name_arry, Pbabuf,32);
	
#ifdef DEBUG_CODE_L1	
	for(i=0;i<32;i++)
	{
			 MyPrintf("%02X ",Pbabuf[i]);
	}
#endif	
	
	
}
	
void SetBT_KEY(unsigned char *Pbabuf)
{
	unsigned char mbuff[48];
	unsigned short i;
	mbuff[0] = 0xA5;
	mbuff[1] = 0x5A;
	mbuff[2] = 0x55;
	mbuff[3] = 0xAA;
	
	mbuff[4] = strlen(Pbabuf);
	if(mbuff[4] == 0)
	{
		mbuff[0] = 0xFF;
		mbuff[1] = 0xFF;
		mbuff[2] = 0xFF;
		mbuff[3] = 0xFF;
	}
		
	
	i = 0;
	while(Pbabuf[i])
	{
		mbuff[i+5] = Pbabuf[i];
		i++;
	}
		enc_erase_flash_32byte((unsigned int)CON_BT_KEY_arry);
		enc_write_flash((unsigned int)CON_BT_KEY_arry, mbuff, 32);	
	
	
	

}

void ReadBTKEY(unsigned char *Pbabuf)
{
	int i;
	enc_read_flash((unsigned int)CON_BT_KEY_arry, Pbabuf,32);
	
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)	
	for(i=0;i<32;i++)
	{
			 MyPrintf("%02X ",Pbabuf[i]);
	}
#endif	
}

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */
unsigned short g_ConnectFlag = 0;
uint8_t BT_KEY_arry[32];
void Power_off_test(void);
uint8_t bt_name[15] = "PSF588";
uint8_t BT_Name_arry[32];
uint8_t pin_code[15] = "0000";
	uint8_t bt_addr[6] =  {0xBE,0xE0,0x0A,0x8C,0x47,0xC8};
	
	
	
void GetPIN(char * pstr)	
{
	unsigned int i;
	ReadBTKEY(BT_KEY_arry);
	if((BT_KEY_arry[0] == 0xA5)&&(BT_KEY_arry[1] == 0x5A)&&(BT_KEY_arry[2] == 0x55)&&(BT_KEY_arry[3] == 0xAA))
	{	
			/*
			Mode ¶ÔÓ¦µÄÅä¶ÔÄ£Ê½
			0x00:pincode
			0x01:just work
			0x02:passkey
			0x03:confirm	
			*/
		if(BT_KEY_arry[4]<15)
		{
			memset(pin_code,0,15);
			for(i=0;i<BT_KEY_arry[4];i++)
			{
				pin_code[i] = BT_KEY_arry[5+i];
			}
			pin_code[i] = 0;
			strcpy(pstr,(char*)pin_code);
		}
		else
		{
			strcpy(pstr,"NULL");
		}
	}
	else
	{
		
		strcpy(pstr,"NULL");
	}

}	
/*
Function Name: int BTSysInit(void)
Input parameter: void
return type: void
Description:
-This code initializes the BLE stack, configures timing and interrupts 
-assigns a unique Bluetooth address, retrieves a stored device name from non-volatile memory 
-prepares the device for BLE advertising.
*/
int BTSysInit(void)
{
  //Array holds dvertising payload
  //0x02 --> Length of this AD structure (2 bytes follow), 0x01->AD type = Flags , 0x02->Flags = LE General Discoverable Mode , 0x00 -> Padding/reserved
    uint8_t ble_adv_data[31]={0x02,0x01,0x02,0x00}; //BLE advertising packet max size = 31 bytes
	uint16_t temp_handle,m_len; //temp_handle -> GATT attribute handle, m_len -> data length

	int UARTCMD = 0; //UARTCMD -> command received via UART
	uint8_t getbtstatus = 0; //getbtstatus -> Bluetooth state flag
	int i = 0; //Loop counter


	// MyPrintf("bt ble demo\n");
	SysTick_Config(CPU_MHZ/100); //Configure SysTick interrupt at interval ~ 10ms
	          //Used for BLE timing,timeout,periodic tasks
	BT_Init();   //BT initialize (This is mandatory before any BLE operation)           
	enable_intr(INTR_BT);   //Enables Bluetooth interrupt line  
#ifdef DEBUG_CODE_L1		
		 MyPrintf("*6-ICBT\n");
#endif		
//	read_chipid(chip_id);
//	array2hex(chip_id,3,bt_name+5);
//	bt_name[14]='\0';
//	memcpy(bt_addr,chip_id,3);

	//array2hex(chip_id,3,bt_name+5);
		   //Copy chip ID into Bluetooth address (Each device has unique Bluetooth identity)
	bt_addr[0] = chip_id[0];  
	bt_addr[1] = chip_id[1];
	bt_addr[2] = chip_id[2];
//	bt_addr[3] = chip_id[3];
//	bt_addr[4] = chip_id[4];
//	bt_addr[5] = chip_id[5];
//		
	ReadBTName(BT_Name_arry); //Read stored Bluetooth name
	
     //Validate Bluetooth name header 0xA5 0x5A 0x55 0xAA = magic header (Common firmware technique for NVM validation)
		 //Confirms: Data in flash is valid & Not erased or corrupted
	if((BT_Name_arry[0] == 0xA5)&&(BT_Name_arry[1] == 0x5A)&&(BT_Name_arry[2] == 0x55)&&(BT_Name_arry[3] == 0xAA))
	{
		if(BT_Name_arry[4]<20) //Validate Bluetooth name length (Byte 4 holds name length)
		{
			memset(bt_name,0,15);  //Clear current Bluetooth name buffer
			for(i=0;i<BT_Name_arry[4];i++) //Copy Bluetooth name
			{
				bt_name[i] = BT_Name_arry[5+i]; //bt_name[] now contains custom BLE device name
			}
		}
	}	
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)	
	 MyPrintf("\n name:%s\r\n",bt_name);
	
    //if (BT_SetBleName(bt_name, sizeof(bt_name) - 1) == TRUE)
   
  if (BT_SetBleName(bt_name, strlen(bt_name)) == TRUE) 
		 MyPrintf("BleName :%s\n",bt_name);
	else
		 MyPrintf("SetBleName_failed\n");
#else
			BT_SetBleName(bt_name, strlen(bt_name));
#endif	

   // if (BT_SetBtName(bt_name, sizeof(bt_name) - 1) == TRUE) //btÓëbleÃû×ÖµØÖ·¿ÉÒÔÉèÖÃ³ÉÒ»Ñù//
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)
	if (BT_SetBtName(bt_name, strlen(bt_name)) == TRUE) //btÓëbleÃû×ÖµØÖ·¿ÉÒÔÉèÖÃ³ÉÒ»Ñù
		 MyPrintf("bt Name is Set\r\n");
	else
		 MyPrintf("bt Name NOT set \r\n");
#else
			BT_SetBtName(bt_name, strlen(bt_name));
#endif	

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)
	if(BT_SetBleAddr(bt_addr) == TRUE)
		 MyPrintf("Ble Addr Set\r\n");
	else
		 MyPrintf("Ble Addr NOT Set\r\n");
#else
			BT_SetBleAddr(bt_addr);
#endif

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)
	if(BT_SetBtAddr(bt_addr) == TRUE)
		 MyPrintf("SetBtAddr_Set\r\n");
	else
		 MyPrintf("SetBtAddr_NotSet\r\n");
#else
			BT_SetBtAddr(bt_addr);
#endif
			/*
			Mode ¶ÔÓ¦µÄÅä¶ÔÄ£Ê½
			0x00:pincode
			0x01:just work
			0x02:passkey
			0x03:confirm	
			*/	
		//---------------------------------------------------	
//---------------------------------------------------
	ReadBTKEY(BT_KEY_arry);//Reads stored Bluetooth pairing information from Flash / EEPROM & Stores it into BT_KEY_arry[]
	 MyPrintf("---\r\n");
	 MyPrintf(BT_KEY_arry);
	 MyPrintf("---\r\n");
	
	if((BT_KEY_arry[0] == 0xA5)&&(BT_KEY_arry[1] == 0x5A)&&(BT_KEY_arry[2] == 0x55)&&(BT_KEY_arry[3] == 0xAA))
	{	
			/*
			Mode ¶ÔÓ¦µÄÅä¶ÔÄ£Ê½
			0x00:pincode
			0x01:just work
			0x02:passkey
			0x03:confirm	
			*/
		if(BT_KEY_arry[4]<15)
		{
			memset(pin_code,0,15);
			for(i=0;i<BT_KEY_arry[4];i++)
			{
				pin_code[i] = BT_KEY_arry[5+i];
			}
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)			
			if(BT_SetParingMode(0) == TRUE)//ÉèÖÃÅä¶ÔÄ£Ê½Îª0x00:pincode
				 MyPrintf("set 0 confirmkey mode success\r\n");
			else
				 MyPrintf("set 0 confirmkey mode failed\r\n");
#else
			BT_SetParingMode(0);
#endif			

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)			
			if(BT_SetPincode(pin_code,BT_KEY_arry[4]) == TRUE)//ÉèÖÃpincode
				 MyPrintf("set pin_code success\r\n");
			else
				 MyPrintf("set pin_code failed\r\n");	
#else
			BT_SetPincode(pin_code,BT_KEY_arry[4]);
#endif			
		}
		else
		{
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)			
			if(BT_SetParingMode(0x01) == TRUE)//ÉèÖÃÅä¶ÔÄ£Ê½Îªconfirmkey 0x03
				 MyPrintf("set 0x01 confirmkey mode success\r\n");
			else
				 MyPrintf("set 0x01 confirmkey mode failed\r\n");
#else
			BT_SetParingMode(0x01);
#endif			
		}	
	}
	else
	{
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
		if(BT_SetParingMode(0x01) == TRUE)//ÉèÖÃÅä¶ÔÄ£Ê½Îªconfirmkey 0x03
			 MyPrintf("set 0x01 confirmkey mode success\r\n");
		else
			 MyPrintf("set 0x01 confirmkey mode failed\r\n");
#else
			BT_SetParingMode(0x01);
#endif		
		
	}	
	//---------------------------------------------------	
	//---------------------------------------------------	

//	if(BT_SetParingMode(0x01) == TRUE)//ÉèÖÃÅä¶ÔÄ£Ê½Îªconfirmkey
//		// MyPrintf("set confirmkey mode success\r\n");
//	else
//		// MyPrintf("set confirmkey mode failed\r\n");	
	
	//=====================================	
	
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)	
	if(BT_SetCOD(bt_cod) == TRUE) //ÉèÖÃCOD
		 MyPrintf("set COD sucess\r\n");
	else
		 MyPrintf("set COD failed\r\n");
#else
		BT_SetCOD(bt_cod);
#endif	
	
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)	
	if(BT_SetLpmMode(0x00) == TRUE) //ÉèÖÃµÍ¹¦ºÄÄ£Ê½
		 MyPrintf("set lpm mode sucess\r\n");
	else
		 MyPrintf("set lpm mode failed\r\n");
#else
			BT_SetLpmMode(0x00);
#endif

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)
	if(BT_DeleteService() == TRUE) //  É¾³ýÓÃ»§×Ô¶¨Òå·þÎñ
		 MyPrintf("delete service sucess\r\n");
	else
		 MyPrintf("delete service failed\r\n");
#else
			BT_DeleteService();
#endif

	#if 1

    //===============uuid, 49535343-FE78-4AE5-8FA9-9FAFD205E455  ======================================================================

	temp_handle=BT_AddBleService(ble_service_uuid_test,sizeof(ble_service_uuid_test));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		 MyPrintf("add service success,handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add service failed,return=%04x\r\n",temp_handle);
#endif

//	Wr_handle_4953=BT_AddBleCharacteristic(ble_Characteristic_uuid_test_Wr,sizeof(ble_Characteristic_uuid_test_Wr));
//	if( Wr_handle_4953!= 0)  //Ôö¼Ó·þÎñÌØÕ÷  write·µ»ØµÄhandleÐèÒª±£´æ£¬·¢Êý¾ÝÊ¹ÓÃ
//		// MyPrintf("add Characteristic tx sucess,Wr_handle_4953=%04x\r\n",Wr_handle_4953);
//	else
//		// MyPrintf("add Characteristic tx failed,Wr_handle_4953=%04x\r\n",Wr_handle_4953);
	
	//It creates a BLE GATT characteristic (TX) with a given UUID and returns its handle, which is stored in tx_handle_4953.
	//Without handler the BLE stack cannot identify which characteristic to send data from.

	tx_handle_4953=BT_AddBleCharacteristic(ble_Characteristic_uuid_test_tx,sizeof(ble_Characteristic_uuid_test_tx));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( tx_handle_4953!= 0)  //Ôö¼Ó·þÎñÌØÕ÷  write·µ»ØµÄhandleÐèÒª±£´æ£¬·¢Êý¾ÝÊ¹ÓÃ
		 MyPrintf("add Characteristic tx sucess,tx_handle_4953=%04x\r\n",tx_handle_4953);
	else
		 MyPrintf("add Characteristic tx failed,tx_handle_4953=%04x\r\n",tx_handle_4953);
#endif

	rx_handle_4953=BT_AddBleCharacteristic(ble_Characteristic_uuid_test_rx,sizeof(ble_Characteristic_uuid_test_rx));

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( rx_handle_4953!= 0)
		 MyPrintf("add Characteristic rx sucess;rx_handle_4953=%04x\r\n",rx_handle_4953);
	else
		 MyPrintf("add Characteristic rx failed,rx_handle_4953=%04x\r\n",rx_handle_4953);
#endif

	flow_ctrl_handle_4953=BT_AddBleCharacteristic(ble_Characteristic_uuid_test_ctrl,sizeof(ble_Characteristic_uuid_test_ctrl));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( flow_ctrl_handle_4953!= 0)
		 MyPrintf("add Characteristic flow_ctrl sucess;flow_ctrl_handle_4953=%04x\r\n",flow_ctrl_handle_4953);
	else
		 MyPrintf("add Characteristic flow_ctrl failed,flow_ctrl_handle_4953=%04x\r\n",flow_ctrl_handle_4953);	
#endif	 
	 //=============================FFF0========================================================
	
    temp_handle=BT_AddBleService(ble_service_uuid_1,sizeof(ble_service_uuid_1));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)			
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		 MyPrintf("add service sucess,handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add service failed,return=%04x\r\n",temp_handle);
#endif		 

	temp_handle_3E=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx1,sizeof(ble_Characteristic_uuid_lsps_tx1));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle_3E!= 0)
		 MyPrintf("add Characteristic rx sucess;ble_Characteristic_uuid_lsps_tx1=%04x\r\n",temp_handle_3E);
	else
		 MyPrintf("add Characteristic rx failed,rx_handle_FFF0=%04x\r\n",temp_handle_3E);	
#endif	
	
	
	//===============Ôö¼ÓFF00·þÎñ ======================================================================

    temp_handle=BT_AddBleService(ble_service_uuid_2,sizeof(ble_service_uuid_2));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)			
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		 MyPrintf("add service sucess,handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add service failed,return=%04x\r\n",temp_handle);
#endif		 

	tx_handle_2AF0=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx2_1,sizeof(ble_Characteristic_uuid_lsps_tx2_1));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( tx_handle_2AF0!= 0)  //Ôö¼Ó·þÎñÌØÕ÷  write·µ»ØµÄhandleÐèÒª±£´æ£¬·¢Êý¾ÝÊ¹ÓÃ
		 MyPrintf("add Characteristic tx sucess,tx_handle_FFF0=%04x\r\n",tx_handle_2AF0);
	else
		 MyPrintf("add Characteristic tx failed,tx_handle_FFF0=%04x\r\n",tx_handle_2AF0);
#endif

	rx_handle_2AF1=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_rx2_2,sizeof(ble_Characteristic_uuid_lsps_rx2_2));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)	
	if( rx_handle_FFF0!= 0)
		 MyPrintf("add Characteristic rx sucess;rx_handle_FFF0=%04x\r\n",rx_handle_2AF1);
	else
		 MyPrintf("add Characteristic rx failed,rx_handle_FFF0=%04x\r\n",rx_handle_2AF1);
#endif		
	
	
	
	
	
	
	 //===============================FEE7======================================================
	temp_handle=BT_AddBleService(ble_service_uuid_3,sizeof(ble_service_uuid_3));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		 MyPrintf("add service sucess,handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add service failed,return=%04x\r\n",temp_handle);
#endif		 

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_1,sizeof(ble_Characteristic_uuid_lsps_tx3_1));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle!= 0)
		 MyPrintf("add Characteristic rx sucess;handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add Characteristic rx failed,return=%04x\r\n",temp_handle);
#endif	
	
	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_2,sizeof(ble_Characteristic_uuid_lsps_tx3_2));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle!= 0)
		 MyPrintf("add Characteristic rx sucess;handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add Characteristic rx failed,return=%04x\r\n",temp_handle);
#endif		 

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_3,sizeof(ble_Characteristic_uuid_lsps_tx3_3));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle!= 0)
		 MyPrintf("add Characteristic rx sucess;handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add Characteristic rx failed,return=%04x\r\n",temp_handle);
#endif

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_4,sizeof(ble_Characteristic_uuid_lsps_tx3_4));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle!= 0)
		 MyPrintf("add Characteristic rx sucess;handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add Characteristic rx failed,return=%04x\r\n",temp_handle);
#endif		 

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_5,sizeof(ble_Characteristic_uuid_lsps_tx3_5));
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if( temp_handle!= 0)
		 MyPrintf("add Characteristic rx sucess;handle=%04x\r\n",temp_handle);
	else
		 MyPrintf("add Characteristic rx failed,return=%04x\r\n",temp_handle);	
#endif	
	#endif	
	 //=====================================================================================
#if 0	

	temp_handle=BT_AddBleService(ble_service_uuid_lsps,sizeof(ble_service_uuid_lsps));
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		// MyPrintf("add service sucess,handle=%04x\n",temp_handle);
	else
		// MyPrintf("add service failed,return=%04x\n",temp_handle);

	ble_send_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx,sizeof(ble_Characteristic_uuid_lsps_tx));
	if( ble_send_handle!= 0)  //Ôö¼Ó·þÎñÌØÕ÷  write·µ»ØµÄhandleÐèÒª±£´æ£¬·¢Êý¾ÝÊ¹ÓÃ
		// MyPrintf("add Characteristic tx sucess,handle=%04x\n",ble_send_handle);
	else
		// MyPrintf("add Characteristic tx failed,return=%04x\n",ble_send_handle);

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_rx,sizeof(ble_Characteristic_uuid_lsps_rx));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);
//
	temp_handle=BT_AddBleService(ble_service_uuid_1,sizeof(ble_service_uuid_1));
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		// MyPrintf("add service sucess,handle=%04x\n",temp_handle);
	else
		// MyPrintf("add service failed,return=%04x\n",temp_handle);
	
	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx1,sizeof(ble_Characteristic_uuid_lsps_tx1));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);
//
	temp_handle=BT_AddBleService(ble_service_uuid_2,sizeof(ble_service_uuid_2));
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		// MyPrintf("add service sucess,handle=%04x\n",temp_handle);
	else
		// MyPrintf("add service failed,return=%04x\n",temp_handle);
		
	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx2_1,sizeof(ble_Characteristic_uuid_lsps_tx2_1));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);
	
	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx2_2,sizeof(ble_Characteristic_uuid_lsps_tx2_2));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);
//
	
	temp_handle=BT_AddBleService(ble_service_uuid_3,sizeof(ble_service_uuid_3));
	if( temp_handle!= 0)  //Ôö¼Ó·þÎñ ·µ»ØhandleÎÞÐè±£´æ
		// MyPrintf("add service sucess,handle=%04x\n",temp_handle);
	else
		// MyPrintf("add service failed,return=%04x\n",temp_handle);

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_1,sizeof(ble_Characteristic_uuid_lsps_tx3_1));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);
	
	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_2,sizeof(ble_Characteristic_uuid_lsps_tx3_2));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_3,sizeof(ble_Characteristic_uuid_lsps_tx3_3));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_4,sizeof(ble_Characteristic_uuid_lsps_tx3_4));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);

	temp_handle=BT_AddBleCharacteristic(ble_Characteristic_uuid_lsps_tx3_5,sizeof(ble_Characteristic_uuid_lsps_tx3_5));
	if( temp_handle!= 0)
		// MyPrintf("add Characteristic rx sucess;handle=%04x\n",temp_handle);
	else
		// MyPrintf("add Characteristic rx failed,return=%04x\n",temp_handle);
		#endif
	
	
	#if 0  
	genBleAdvData(bt_name,sizeof(bt_name)-1,bt_addr,ble_adv_data);
    if(BT_SetLEAdvData(ble_adv_data,sizeof(ble_adv_data)) == TRUE)
		// MyPrintf("BT_SetLEAdvData sucess\n");
	else
		// MyPrintf("BT_SetLEAdvData failed\n");

    if(BT_SetLEScanData(ble_adv_data,sizeof(ble_adv_data)) == TRUE)
		// MyPrintf("BT_SetLEScanData sucess\n");
	else
		// MyPrintf("BT_SetLEScanData failed\n");

	#endif

//This function generates BLE advertising data using the device name and Bluetooth address, stores it into ble_adv_data[], and returns the total advertising data length.
   m_len =  genBleAdvDataA(bt_name, strlen(bt_name), bt_addr, ble_adv_data);
   //if (BT_SetLEAdvData(ble_adv_data, sizeof(ble_adv_data)) == TRUE)
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)			 
		if (BT_SetLEAdvData(ble_adv_data, m_len) == TRUE)
         MyPrintf("BT_SetLEAdvData sucess\r\n");
    else
         MyPrintf("BT_SetLEAdvData failed\r\n");
#else
		BT_SetLEAdvData(ble_adv_data, m_len);
#endif
		//if (BT_SetLEScanData(ble_adv_data, sizeof(ble_adv_data)) == TRUE)
		
		   m_len =  genBleAdvDataB(bt_name, strlen(bt_name), bt_addr, ble_adv_data);
#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
    if (BT_SetLEScanData(ble_adv_data, m_len) == TRUE)
         MyPrintf("BT_SetLEScanData sucess\r\n");
    else
         MyPrintf("BT_SetLEScanData failed\r\n");
#else
		BT_SetLEScanData(ble_adv_data, m_len);
#endif

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)		
	if(BT_SetVisibility(0x01,0x01,0x01) == TRUE)  //ÉèÖÃ¿É·¢ÏÖ
		 MyPrintf("SetVisibility sucess\r\n");
	else
		 MyPrintf("SetVisibility failed\r\n");

    if(BT_ConfigMultiConnect(0x01) == TRUE)       //  ÉèÖÃÊÇ·ñ¿ªÆô¶àÁ¬½Ó     0x00£ºµ¥Á´½ÓÄ£Ê½  0x01:¶àÁ¬½ÓÄ£Ê½      Ä¬ÈÏÎª¶àÁ¬½ÓÄ£Ê½
         MyPrintf("MultiMode Set sucess\r\n");
    else
         MyPrintf("MultiMode Set failed\r\n");
    
	 MyPrintf("bt version=%x\r\n",BT_GetVersion());
#else
		BT_SetVisibility(0x01,0x01,0x01);
		BT_ConfigMultiConnect(0x01);
		BT_GetVersion();
#endif

qspi_flash_read(IFLASH_NVRAM_ADDR,NvramData,NVRAM_LEN); //Read NVRAM data from external flash & Stores it into NvramData[]

//	// MyPrintf("\r\nbefore set nvram:\r\n");
//					while(i<NVRAM_LEN)
//						// MyPrintf("0x%02X ",NvramData[i++]);
//					// MyPrintf("\n");

	if(NvramData[34*0] > 0x05||NvramData[34*1] > 0x05||NvramData[34*2] > 0x05||NvramData[34*3] > 0x05||NvramData[34*4] > 0x05)
	{ //Checks specific fix offsets in NVRAM 	
		memset(NvramData,0x00,NVRAM_LEN);
		
	}

#ifdef DEBUG 	//To hide Data in Consol port (Kajal:14 mar 2026  16:26)	
	i=0;
	if(BT_SetNVRAM(NvramData,NVRAM_LEN) == TRUE)
	{
		 MyPrintf("set nvram success:\r\n");
		while(i<NVRAM_LEN)
			MyPrintf("0x%02X ",NvramData[i++]);
		 MyPrintf("\n");
	}
	else
		 MyPrintf("set nvram failed\r\n");
#else
		BT_SetNVRAM(NvramData,NVRAM_LEN);
#endif	

}

/**
  * @brief  deal with data from bt core event
  * @param  None
  * @retval None
  */
extern unsigned short BT_IRQ_ReceiveNBytes(unsigned char *mbuff,unsigned short mlen);

unsigned short  g_BLE_RxProhandle=0xFFFF;
unsigned short  g_bt_handle,g_spp_handle;
void PrintBle_SPP_Send(unsigned char * mBuf,unsigned char mLen)
{
#ifdef DEBUG_CODE_L1
     MyPrintf("*9-mBuf=%s,mL=%d\r\n",mBuf,mLen);
		 MyPrintf("*9-BLERx=%x\r\n",g_BLE_RxProhandle);
#endif	
	unsigned char SendBuffer[64];
	unsigned char i,k;
	if( g_BLE_RxProhandle == 0xFFFF)
	{
		return;
	}	
	if(g_BLE_RxProhandle)
	{
		SendBuffer[0] = g_BLE_RxProhandle;
		SendBuffer[1] = g_BLE_RxProhandle>>8;
		
		i = 2;
		for(k=0;k<mLen;k++)
		{
			SendBuffer[i] = mBuf[k];
#ifdef DEBUG_CODE_L1
     MyPrintf("*9-SBBLE[%d]=%s\r\n",i,SendBuffer[i]);
#endif			
			i++;
		}
		BT_SendBleData(SendBuffer,mLen+2);
	}
	else
	{
#ifdef DEBUG_CODE_L1
     MyPrintf("*9-SPPH=%s\r\n",g_spp_handle);
#endif			
		SendBuffer[0] = g_spp_handle;
		for(i=0;i<mLen;i++)
		{
			SendBuffer[i+1] = mBuf[i];
#ifdef DEBUG_CODE_L1
     MyPrintf("*9-SBSPP[%d]=%s\r\n",i,SendBuffer[i]);
#endif			
		}
		BT_SendSppData(SendBuffer,mLen+1);
	}
}

unsigned short PrintBleFCFlag=0;
unsigned short PrintSPPFCFlag=0;
unsigned short PrintBleFCOK=0;
void PrintBle_FC_Send(void)
{
	uint8_t bleData_send[MAX_BLUETOOTH_DATA_LEN]={0};
	if(g_BLE_RxProhandle == tx_handle_FF00)
	{	
	if(PrintBleFCOK == 0xA510)
	{
		if(BT_SendFineok() == FALSE)
		{
			PrintBleFCFlag++;
		}
		PrintBleFCOK = 0;
	}
	
	
	if(PrintBleFCFlag == 0)
	{
		return;
	}
	PrintBleFCFlag--;

			bleData_send[0]=(flow_ctrl_handle_FF00&0xff);
			bleData_send[1]=((flow_ctrl_handle_FF00>>8)&0xff);
			bleData_send[2]= 0x01;
			bleData_send[3]= 0x01;
		PrintBleFCOK = 0xA510;
		BT_SendBleData_one(bleData_send,4);
//			if(BT_SendBleData(bleData_send,4) == TRUE)
//			{
//				//·¢ËÍ³É¹¦
//				PrintBleFCFlag--;
//			}
	}

}

void PrintSPP_FC_Send(void)
{
	uint8_t bleData_send[MAX_BLUETOOTH_DATA_LEN]={0};
	if(PrintSPPFCFlag == 0)
	{
		return;
	}
	//PrintSPPFCFlag--;
	if(g_BLE_RxProhandle == 0)
	{
		BT_SetSppFlowcontrol(g_bt_handle,PrintSPPFCFlag) ;
	}
	PrintSPPFCFlag = 0;
}
/*
Function name: void BT_Progress(void)
Input parameter: void
Return type: void
Description: 
-Polls Bluetooth events
-Identifies the event type (SPP / BLE / connect / disconnect / pairing…)
-Reads related data from the Bluetooth RX buffer
-Routes payload to the correct handler (UART, printer, BLE characteristic, etc.)
This function is called periodically in the TIMER0 IRQ handler in every 3 msec.
*/
void BT_Progress(void)
{//Get event opcode -> Switch on event -> Process event -> Return
	uint8_t btData[MAX_BLUETOOTH_DATA_LEN];//MAX_BLUETOOTH_DATA_LEN=255
	int eventCmd= BT_GetEventOpcode();  //Reads one Bluetooth event from the ring buffer
	#ifdef DEBUG_CODE_L1 
			// MyPrintf("\r\n EventCmd: %d\r\n",eventCmd);
	#endif
	switch(eventCmd) //(Returns:BT_DATA,BLE_DATA,BT_CONNECTED,BLE_DISCONNECTED,PAIRING_STATE)
	{
		case BT_DATA:
			{
				uint8_t i = 0;
				//uint8_t btData[MAX_BLUETOOTH_DATA_LEN];
				int BtDataLen=0; //Returns length of received data in BtDataLen							
				BtDataLen=BT_ReadBTData(btData); //BT_ReadBTData(btData) reads the data from the Bluetooth RX ring buffer
#ifdef DEBUG	       
					MyPrintf("BtDataLen = %d\n",BtDataLen);
#endif				
				if(BtDataLen>0)
				{
#ifdef DEBUG_BT_MESSAGE_ENABLE  //For Debug purpose (this code commented by coder bt want to debug from our side so consider for our need)
							MyPrintf("\r\n BT Received Data:\r\n");
							for(int i=0;i<BtDataLen;i++)	
							{
								MyPrintf("%02x ",btData[i]);  //BT Received Data
							}
							MyPrintf("\r\n");
							
							g_bt_handle = btData[0]; //resets BLE RX processing handle because this is Classic BT, not BLE.
							MyPrintf("H:%02x \r\n",g_bt_handle);
							g_BLE_RxProhandle = 0;
							//MyPrintf("BT_IRQ_Received Bytes = %d\r\n",BT_IRQ_ReceiveNBytes(&btData[1],BtDataLen-1)); //This line of code print 2 times Actual DATA (E.g. It is work It is work)
							if(BT_IRQ_ReceiveNBytes(&btData[1],BtDataLen-1) == 0)//BT_IRQ_ReceiveNBytes() usually writes data to the application buffer or handles flow
							{//Return 0 if successful
								//MyPrintf("MEM_SPP_FLOWCTRL = %02x ",MEM_SPP_FLOWCTRL_FLAG_VALUE);
								#if (MEM_SPP_FLOWCTRL_FLAG_VALUE==0x01) //Conditional compilation: Only enabled if SPP flow control is active.
								//Prevents RX buffer overflow.
								if(BT_SetSppFlowcontrol(btData[0],1) != TRUE)	
									MyPrintf("set Flowcontrol failed\r\n");
								else
									MyPrintf("set Flowcontrol Successfull\r\n");
								#endif
							} 
							else
							{
#ifdef DEBUG_CODE_L1
		MyPrintf("BT received bytes Not Eq 0");
#endif								
								PrintSPPFCFlag++;//Increment a flag/counter
							}
						//	MyPrintf("Loop_BtDataLen = %d\n",BtDataLen);
#else
					g_bt_handle = btData[0]; 
					g_BLE_RxProhandle = 0; //resets BLE RX processing handle because this is Classic BT, not BLE.
					if(BT_IRQ_ReceiveNBytes(&btData[1],BtDataLen-1) == 0)//BT_IRQ_ReceiveNBytes() usually writes data to the application buffer or handles flow
					{//Return 0 if successful
						#if (MEM_SPP_FLOWCTRL_FLAG_VALUE==0x01) //Conditional compilation: Only enabled if SPP flow control is active.
						//Prevents RX buffer overflow.
						if(BT_SetSppFlowcontrol(btData[0],1) != TRUE)	 MyPrintf("set Flowcontrol failed\n");
						#endif
					} 
					else
					{
						PrintSPPFCFlag++;//Increment a flag/counter
					}
#endif
				}
				else
				{	
					// MyPrintf("read bt data error\r\n");
				}
			}
		break;
		
		case BLE_DATA:
			{
				uint8_t bleData_rec[MAX_BLUETOOTH_DATA_LEN]={0}; //received BLE packet
                uint8_t bleData_send[MAX_BLUETOOTH_DATA_LEN]={0}; //outgoing BLE response
				int BleDataLen_rec=0; //Separate RX -> avoids corruption
                int BleDataLen_send=0; //TX buffers
				BleDataLen_rec=BT_ReadBTData(bleData_rec); //Read BLE data from stack
#ifdef DEBUG								
								// MyPrintf("bleData_rec---%02X-%02X\r\n",bleData_rec[0],bleData_rec[1]);
#endif				
				if(BleDataLen_rec>0)  //Validate a data
				{
						if ((flow_ctrl_handle_FF00+1) == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
								//send package num
								//add handle
								bleData_send[0]=(flow_ctrl_handle_FF00&0xff);
								bleData_send[1]=((flow_ctrl_handle_FF00>>8)&0xff);
								bleData_send[2]= 0x01;
								bleData_send[3]= 0x07;
								BleDataLen_send = 4;
								BT_SendBleData(bleData_send,BleDataLen_send);
#ifdef DEBUG							
//								// MyPrintf("1-send %d bytes ble data[%02x %02x]:\r\n",BleDataLen_send-2,bleData_send[0],bleData_send[1]);
//                        for(int i=0;i<(BleDataLen_send-2);i++)	// MyPrintf("%02x ",bleData_send[2+i]);
//                        // MyPrintf("\r\n");
#endif								
								//send support mtu
								bleData_send[2]= 0x02;
								bleData_send[3]= 0xF0;
								bleData_send[4]= 0x00;
								BleDataLen_send = 5;
								BT_SendBleData(bleData_send,BleDataLen_send);
#ifdef DEBUG							
//								// MyPrintf("2-send %d bytes ble data[%02x %02x]:\r\n",BleDataLen_send-2,bleData_send[0],bleData_send[1]);
//                        for(int i=0;i<(BleDataLen_send-2);i++)	// MyPrintf("%02x ",bleData_send[2+i]);
//                        // MyPrintf("\r\n");
								 MyPrintf("FC1-\r\n");
#endif						
						}
						
						if (rx_handle_FF00 == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
							g_BLE_RxProhandle = tx_handle_FF00;
#ifdef DEBUG							
//								bleData_send[0]=(flow_ctrl_handle_FF00&0xff);
//								bleData_send[1]=((flow_ctrl_handle_FF00>>8)&0xff);
//								bleData_send[2]= 0x01;
//								bleData_send[3]= 0x01;
//								BleDataLen_send = 4;
//								BT_SendBleData(bleData_send,BleDataLen_send);

							// MyPrintf("RX1-\r\n");
#endif							
							if(BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2))
							{
									bleData_send[0]=(flow_ctrl_handle_FF00&0xff);
									bleData_send[1]=((flow_ctrl_handle_FF00>>8)&0xff);
									bleData_send[2]= 0x01;
									bleData_send[3]= 0x01;
									BleDataLen_send = 4;
									BT_SendBleData_one(bleData_send,BleDataLen_send);
									//PrintBleFCFlag = 0;

								
							}
							else
							{
								PrintBleFCFlag++;
							}
						//	UART_SendBuf(UART0,&bleData_rec[2],BleDataLen_rec-2);
						}
            
						if (rx_handle_4953 == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
							g_BLE_RxProhandle = tx_handle_4953;
							//// MyPrintf("rx_handle_4953-\r\n");
							BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2);
						//	UART_SendBuf(UART0,&bleData_rec[2],BleDataLen_rec-2);
						}
						if (Wr_handle_4953 == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
							g_BLE_RxProhandle = tx_handle_4953;
//							gsum += (BleDataLen_rec-2);
//							// MyPrintf("rx_handle_4953-%d\r\n",gsum);
							BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2);
						//	UART_SendBuf(UART0,&bleData_rec[2],BleDataLen_rec-2);
						}
						if (rx_handle_FFF0 == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
							g_BLE_RxProhandle = tx_handle_FFF0;
						//	// MyPrintf("rx_handle_FFF0-\r\n");
							BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2);
						//	UART_SendBuf(UART0,&bleData_rec[2],BleDataLen_rec-2);
						}
						if (rx_handle_FEE7 == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
							g_BLE_RxProhandle = tx_handle_FEE7;
							//// MyPrintf("rx_handle_FEE7-\r\n");
							BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2);
						//	UART_SendBuf(UART0,&bleData_rec[2],BleDataLen_rec-2);
						}
						if (rx_handle_2AF1 == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
							g_BLE_RxProhandle = tx_handle_2AF0;
							//// MyPrintf("rx_handle_FEE7-\r\n");
							BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2);
						//	UART_SendBuf(UART0,&bleData_rec[2],BleDataLen_rec-2);
						}	
						if (temp_handle_3E == (bleData_rec[1]*0x100+bleData_rec[0]))
						{
							g_BLE_RxProhandle = temp_handle_3E;
							//// MyPrintf("rx_handle_FEE7-\r\n");
							BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2);
						//	UART_SendBuf(UART0,&bleData_rec[2],BleDataLen_rec-2);
						}
						//BT_IRQ_ReceiveNBytes(&bleData_rec[2],BleDataLen_rec-2);
//					// MyPrintf("4-received %d bytes ble data[handle:%02x %02x]:\r\n",BleDataLen_rec-2,bleData_rec[0],bleData_rec[1]);
//					for(int i=0;i<(BleDataLen_rec-2);i++)	// MyPrintf("%02x ",bleData_rec[2+i]);
//					// MyPrintf("\r\n");
				}
				else	 MyPrintf("read ble data error\r\r\n");
			}		
			
		break;

				case BT_CONNECTED: //A Classic Bluetooth SPP link is established,Remote device paired and connected,Data will be sent as serial stream
					g_Bt_Connect = 0xA1; //Flag set for Bluetooth connected and ready
//            MyPrintf("bt connected\r\n"); 
//            {        
//                uint8_t i = 0;
//                uint8_t btData[MAX_BLUETOOTH_DATA_LEN];
                int BtDataLen=0;
                BtDataLen=BT_ReadBTData(btData); //When BT_CONNECTED occurs, the Bluetooth stack pushes event data into the RX buffer
							g_spp_handle = btData[0];//btData[0] = SPP connection handle (SPP->Serial port profile)
#ifdef DEBUG   //For Debug purpose (this code commented by coder bt want to debug from our side so consider for our need)/
				MyPrintf("\r\ng_spp_handle=%X\r\n",g_spp_handle);
				if(BtDataLen>0) //Debug block Comment out for debug purpose(Kajal: 15:44)
                {
                    MyPrintf("\r\nreceived %d bytes bt data:\r\n",BtDataLen);
									for(int i=1;i<BtDataLen;i++)	MyPrintf("BTD1:0x%02x ",btData[i]);
                    MyPrintf("\r\n");
                    MyPrintf("byte1==>connect device handle\r\n");
                    MyPrintf("btData[0] = 0x%02x\r\n ",btData[0]);
                    MyPrintf("byte2-%d==>connect device mac addr\r\n",BtDataLen-1);
									for(int i=1;i<BtDataLen;i++)	MyPrintf("BTD2:0x%02x ",btData[i]);
                    MyPrintf("\r\n");
                }
                else	MyPrintf("read bt data error\r\n");
 //           }	
 #endif

						#if (MEM_SPP_FLOWCTRL_FLAG_VALUE==0x01) //Enable SPP flow control (if enabled at compile time)
						//Configure SPP flow control: btData[0]-->SPP connection handle & 7 --> Flow control window / credit value

						if(BT_SetSppFlowcontrol(btData[0],7) != TRUE)	 MyPrintf("set Flowcontrol failed\n");
						#endif

		break;

		case BLE_CONNECTED: //BLE link established,Device connected but no data path yet,Communication depends on GATT handles
					g_Bt_Connect = 0xA1; //
#ifdef DEBUG 		
            // MyPrintf("ble connected\n");
#endif		
		break;

		case BT_DISCONNECTED: //when BT disable
			g_Bt_Connect = 0; //Reset flag 
#ifdef DEBUG 		
			// MyPrintf("bt disconnected\n");
#endif            
					{
                uint8_t i = 0;
                uint8_t btData[MAX_BLUETOOTH_DATA_LEN];
                int BtDataLen=0;
                BtDataLen=BT_ReadBTData(btData);
#ifdef DEBUG                
								if(BtDataLen>0)//Ensures valid event payload was received.
                {
                     MyPrintf("received %d bytes bt data:\n",BtDataLen);
                   for(int i=1;i<BtDataLen;i++)	// MyPrintf("0x%02x ",btData[i]);
                     MyPrintf("\n");
                    
                     MyPrintf("byte==>disconnect device handle\n");
									MyPrintf("BD:0x%02x\n ",btData[0]);  //btData[0] identifies which SPP link was disconnected                 
                }
                else	 MyPrintf("read bt data error\r\n"); //Indicates buffer read failure
#endif            
						}
		break;

		case BLE_DISCONNECTED:
			g_Bt_Connect = 0;
#ifdef DEBUG		
			// MyPrintf("ble disconnected\n");
#endif		
		break;

		case NVRAM_DATA: //NvramDataLen will be fetch on console
			{
				uint8_t NvramData[MAX_BLUETOOTH_DATA_LEN];
				int NvramDataLen=0;
				NvramDataLen=BT_ReadBTData(NvramData);
				if(NvramDataLen>0)
				{
					// MyPrintf("receive %dbytes Nvramdata:",NvramDataLen);
#ifdef DEBUG					
					for(int i=0;i<NvramDataLen;i++)
					{
						MyPrintf("NV:%02X ",NvramData[i]);
					}
					 MyPrintf("\n");
					 MyPrintf("go ReserveNV :\n");
#endif					
					ReserveNV(NvramData);//½«×îÐÂµÄ5¸öÉè±¸ÐÅÏ¢£¨NVRAM£© Ð´Èëflash ,
				}
				else
					 MyPrintf("read Nvram data error\r\n");
			}
		break;

		case CONFIRM_GKEY:
			{
				uint8_t GkeyData[MAX_BLUETOOTH_DATA_LEN];
				int GkeyDataLen=0;
				GkeyDataLen=BT_ReadBTData(GkeyData);
				if(GkeyDataLen>0)
				{
					// MyPrintf("receive %dbytes CONFIRM_GKEY:",GkeyDataLen);
					for(int i=0;i<GkeyDataLen;i++)
					{
#ifdef DEBUG						
						// MyPrintf("%02X ",GkeyData[i]);
#endif 					
					}
					// MyPrintf("\n");
				}
				else	 MyPrintf("read CONFIRM_GKEY data error\r\n");

				if(BT_ConfirmGkey(0) == TRUE)//BT_ConfirmGkey²ÎÊýÎª0Ôò¼ÌÐøÅä¶Ô£¬1ÔòÈ¡ÏûÅä¶Ô¡£
					 MyPrintf("set confirmkey  success");
				else
					 MyPrintf("set confirmkey  failed\n");
		}
		break;

		case PASSKEY:
			 MyPrintf("request Passkey");
		break;

		case PAIRING_COMPLETED: 
			{
				uint8_t PairingData[MAX_BLUETOOTH_DATA_LEN];
				int PairingDataLen=0;
				PairingDataLen=BT_ReadBTData(PairingData);
				if(PairingDataLen>0)
				{
					// MyPrintf("receive %dbytes paring data:",PairingDataLen);
					for(int i=0;i<PairingDataLen;i++)
					{
#ifdef DEBUG						
						MyPrintf("PD:%02X ",PairingData[i]);
#endif					
				 }
#ifdef DEBUG					
					// MyPrintf("\n");
#endif				
				}
				else	 MyPrintf("read PAIRING_COMPLETED data error\r\n");
			}
		break;

		case PAIRING_STATE: //1St Execution //This state activate while pairing from BT
			{
				#ifdef DEBUG  //fOR DEBUG PURPOSE (Kajal: 07 January 2026)
				    uint8_t PairingData[MAX_BLUETOOTH_DATA_LEN];
						int PairingDataLen=0;
						uint16_t pairing_status=0;
						PairingDataLen=BT_ReadBTData(PairingData);
							MyPrintf("PairingDataLen = %d\r\n",PairingDataLen);
							for(int i=0; i<MAX_BLUETOOTH_DATA_LEN; i++)
							MyPrintf("PS:%d \n",PairingData[i]);
						if(PairingDataLen==2)
						{
							pairing_status |=PairingData[0];
							pairing_status |=(PairingData[1]<<8);
								MyPrintf("pairing_status = %4x\r\n",pairing_status);
							switch(pairing_status) //When connected to BT 0x0001 command received from printer
							{
								case 0x0001:
									MyPrintf("BT Pairing Success\r\n");
								break;

								case 0x0101:
									MyPrintf("BT Pairing fail\r\n");
								break;

								case 0x0080:
									MyPrintf("BLE Pairing Success\r\n");
								break;

								case 0x0180:
									MyPrintf("BLE Pairing fail\r\n");
								break;

								default:
									MyPrintf("unknown pairing_status[%04x]\r\n",pairing_status);
								break;
							}
						}
						else	MyPrintf("read PAIRING_STATE data error\r\n");
				#else
				uint8_t PairingData[MAX_BLUETOOTH_DATA_LEN];
				int PairingDataLen=0;
				uint16_t pairing_status=0;
				PairingDataLen=BT_ReadBTData(PairingData);
				if(PairingDataLen==2)
				{
					pairing_status |=PairingData[0];
					pairing_status |=(PairingData[1]<<8);
#ifdef DEBUG_BT_MESSAGE_ENABLE					
					switch(pairing_status) //When connected to BT 0x0001 command received from printer
					{
						case 0x0001:
							 MyPrintf("BT Pairing Success\r\n");
						break;

						case 0x0101:
							 MyPrintf("BT Pairing fail\r\n");
						break;

						case 0x0080:
							 MyPrintf("BLE Pairing Success\r\n");
						break;

						case 0x0180:
							 MyPrintf("BLE Pairing fail\r\n");
						break;

						default:
							 MyPrintf("unknown pairing_status[%04x]\r\n",pairing_status);
						break;
					}
#endif					
				}
				else	 MyPrintf("read PAIRING_STATE data error\r\n");
				#endif
			}
		break;

		case -1:
			//no event
		break;

		default:
		{
#ifdef DEBUG			
			 MyPrintf("unknown event:%02x\r\n",eventCmd);
#endif			
			uint8_t unknownData[MAX_BLUETOOTH_DATA_LEN];
			int unknownDataLen=0;
			unknownDataLen=BT_ReadBTData(unknownData);
			if(unknownDataLen>0)
			{
#ifdef DEBUG				
				 MyPrintf("datalen:%d\r\n",unknownDataLen);
#endif				
				for(int i=0;i<unknownDataLen;i++)
				{
#ifdef DEBUG					
					MyPrintf("UD:%02X ",unknownData[i]);
#endif				
				}
				// MyPrintf("\n");
			}
		}
		break;
	}//Returns -1 if no event available
}

uint8_t   ReserveNV(uint8_t* nvram)
{
#ifdef DEBUG	
	 MyPrintf("new nvram data,updata to flash\r\n");
#endif	
	qspi_flash_sectorerase(IFLASH_NVRAM_ADDR);
	return qspi_flash_write(IFLASH_NVRAM_ADDR,nvram,NVRAM_LEN);
}

