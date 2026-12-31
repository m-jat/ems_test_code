/*
 * File Name    : ems_test_code.h
 * Author       : Mukesh Jat
 * Version      : EMS V1.0
 * Date         : 30-12-2026
 * Description  : SR588 guided EMS test interface.
 */

#ifndef EMS_TEST_CODE_H
#define EMS_TEST_CODE_H

#include "macros.h"

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Expose the interface only in guided builds.
 * 2. Use a fixed-width return value for print cancellation.
 * 3. Keep all test state private to the module.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
#include <stdint.h>

void EMS_Init(void);
void EMS_Tick1ms(void);
/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Expose a status-returning guided RAM byte reader.
 * 2. Distinguish cancellation from a valid printer byte.
 * 3. Preserve PrinterCore_RAM for shared callers.
 */
uint8_t EMS_ReadPrintByte(uint8_t *l_byte);
uint8_t EMS_RunTestSequence(void);
#endif

#endif
