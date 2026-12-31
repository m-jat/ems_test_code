#ifndef MACROS_H
#define MACROS_H

void Before_PrinterCOnfig(void);

/******************************VENDOR CODE LOGIC MACROS*************************************/
#define EMS_VENDOR_CODE  0        //If Required EMD vendore Test Code --> set it to 1 else set to 0 
#define ACTUAL_Implementation 1  //For required EMS Vendor test code---> set this to 0 else set to 1

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Keep guided EMS disabled by default.
 * 2. Enable the V1.0 guard only for the guided build.
 * 3. Reject conflicting vendor and guided startup modes.
 */
#define EMS_TEST_CODE_ENABLE 1

#if EMS_TEST_CODE_ENABLE
#define PSF20_EMS_TEST_CODE_V1_0
#if EMS_VENDOR_CODE
#error "Select either guided EMS or legacy vendor EMS"
#endif
#endif

#define DELAY_IN_MS  2000

#define ON_TIME  100
#define OFF_TIME  100
/*------------------------------------------------------------------------------------------------------------*/
/**********************************************Validation Test Code***********************************************/
#ifdef PSF20_EMS_TEST_CODE_V1_0
#define VALIDATION_CODE 0
#else
#define VALIDATION_CODE 1
#endif


/**********************************************ISSUES_Findings_MACROS******************************************/

#define CR2_RELEASE_FW     0              //----------Paper Feed solution (Checksum:348C Compile D&T: 17:45:24 Mar 14 2026)
#define CR3_RELEASE_FW     1


/*------------------------------------------------------------------------------------------------------------*/
/*************************************************DEBUG*****************************************************/
#define MYDEBUG     0    //Debug 0   D //For Debug Message on console
#define DEBUG_CODE  0   //Debug 1    A

#define DEBUG_CODE_CHAR 0

#define DEBUG_FOR_REVERSE_PRINT    1   //Solution of reverse printing macros

#define OUR_DEBUG_BT_OUT   0     //BT Message Command









/*----------------------Actual Implementation-----------------------------------------------------------------*/

#if OUR_DEBUG_BT_OUT
#define DEBUG_BT_MESSAGE_ENABLE
void BT_CONFIGURATION_DATA(void);
#endif

#if DEBUG_FOR_REVERSE_PRINT
#define SOLUTION_REVERSE_PRINT
#endif














#if EMS_VENDOR_CODE
#define EMS_VENDOR_TEST_CODE
#endif 

#if VALIDATION_CODE
#define VALIDATION_TEST_CODE_CR1 
#endif

#if ACTUAL_Implementation
#define Actual_Code
#endif

/*
1) PF_ISSUE_SOLUTION_CR3_RELEASE macro used to comment the save configuration parameters to flash
*/
#if CR3_RELEASE_FW 
#define PF_ISSUE_SOLUTION_CR3_RELEASE
#endif

#if CR2_RELEASE_FW    //----------Paper Feed solution (Checksum:348C Compile D&T: 17:45:24 Mar 14 2026)
#define PF_ISSUE_SOLUTION_CR2_RELEASE
#endif

#if MYDEBUG
#define DEBUG
#define DEBUG_ProcessMotoLineData
#endif

#if DEBUG_CODE
#define DEBUG_CODE_L1 
#endif

#if DEBUG_CODE_CHAR
#define DEBUG_CHAR_PRINTING
#endif



/*----------------------Actual Implementation ENDS-----------------------------------------------------------------*/
#endif