/*
 * File Name    : ems_test_code.c
 * Author       : Mukesh Jat
 * Version      : EMS V1.0
 * Date         : 30-12-2026
 * Description  : SR588 guided EMS test module.
 */

#include "ems_test_code.h"

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Share the 1 ms key driver across both active-low inputs.
 * 2. Keep the shutdown hold independent of operator responses.
 * 3. Drive timed sound and indicators without blocking the printer.
 */
#ifdef PSF20_EMS_TEST_CODE_V1_0
#include <stdio.h>
#include <string.h>
#ifdef __CC_ARM
#include "PrinterParType.h"
#include "PDL.h"
#include "misc.h"
#include "LED_Status.h"
#include "yc_power.h"
extern _PDL PRINTER_PDL;
extern unsigned char receive_bufer[BUFFERSIZE];
extern unsigned int Receive_count, g_Order_count, g_Receive_count;
extern unsigned short g_PrintStatusReg, g_LPSStatus, g_PE_Standard;
extern unsigned short g_PowerVol;
extern void EMS_StopPrinter(void);
extern PrintControl s_PrinterMOTOPar;
extern GetOrderPoint s_PrintOrderstr;
extern uint8_t chip_id[6];
#endif

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Share existing RAM, parser and motor status with the guided session.
 * 2. Distinguish a completed line from a parser waiting for its next byte.
 * 3. Use one input gate for prompts, overlapping presses and sound.
 */
#define EMS_VERSION "V1.0"
#define EMS_TEST_COUNT 6U
#define EMS_LINE_WIDTH 32U
#define EMS_RULE "--------------------------------\r\n"
#define EMS_BORDER "================================\r\n"
#define EMS_ANSWER "K1 = YES          K2 = NO\r\n"
#define EMS_ID_FORMAT "%02X %02X %02X %02X %02X %02X\r\n"
#define EMS_ID_BYTES chip_id[5], chip_id[4], chip_id[3], chip_id[2], chip_id[1], chip_id[0]

#define EMS_INPUT_OFF          0U
#define EMS_INPUT_READY        1U
#define EMS_WAIT_RELEASE       2U
#define EMS_WAIT_SOUND         3U

#define EMS_PRINTER_IDLE() (Receive_count == 0U && s_PrintOrderstr.m_GetdataPos == 0U && \
                            (g_PrintStatusReg == 0U || g_PrintStatusReg == PRASE_PROCESS) && \
                            s_PrinterMOTOPar.m_PrintEnd == ENABLE_VAR && \
                            s_PrinterMOTOPar.m_StopPrint == ENABLE_VAR && \
                            s_PrinterMOTOPar.m_In_printing != ENABLE_VAR)

#define KEY_PRESS_DEBOUNCE_MS       20U
#define KEY_RELEASE_DEBOUNCE_MS     20U
#define KEY_DOUBLE_TAP_MS          300U
#define KEY_HOLD_MS                500U

#define EMS_RESPONSE_WINDOW_MS    3000U
#define EMS_BUTTON_TIMEOUT_MS     3500U
#define EMS_POWER_OFF_HOLD_MS     3000U
#define EMS_SHORT_ON_MS            100U
#define EMS_SHORT_GAP_MS           100U
#define EMS_LONG_ON_MS            1000U
#define EMS_BLINK_MS               500U

typedef enum
{
    KEY_STATE_IDLE = 0,
    KEY_STATE_DEBOUNCE_PRESS,
    KEY_STATE_WAIT_RELEASE,
    KEY_STATE_DEBOUNCE_RELEASE,
    KEY_STATE_WAIT_SECOND_TAP,
    KEY_STATE_HOLD
} KeyState_t;

typedef enum
{
    KEY_EVENT_NONE = 0,
    KEY_EVENT_SINGLE_TAP,
    KEY_EVENT_DOUBLE_TAP,
    KEY_EVENT_HOLD
} KeyEvent_t;

typedef struct
{
    KeyState_t state;
    uint16_t timer;
    uint8_t debounceTimeMs;
    uint8_t secondTap;
    KeyEvent_t event;
} Key_t;

typedef enum
{
    EMS_TEST_INIT = 0,
    EMS_TEST_K1,
    EMS_TEST_K2,
    EMS_TEST_LED_ON,
    EMS_CONFIRM_LED_ON,
    EMS_TEST_LED_OFF,
    EMS_CONFIRM_LED_OFF,
    EMS_TEST_SHORT_BEEP,
    EMS_CONFIRM_SHORT_BEEP,
    EMS_TEST_LONG_BEEP,
    EMS_CONFIRM_LONG_BEEP,
    EMS_WAIT_DOUBLE_TAP_K2,
    EMS_PRINT_RESULTS,
    EMS_TEST_PASSED,
    EMS_TEST_FAILED
} EmsTestState_t;

typedef enum
{
    EMS_NOT_TESTED = 0,
    EMS_PASS,
    EMS_FAIL
} EmsTestResult_t;

typedef enum
{
    BUZZER_OFF = 0,
    BUZZER_THREE_SHORT_BEEPS,
    BUZZER_LONG_BEEP
} BuzzerPattern_t;

static volatile enum
{
    EMS_FAULT_NONE = 0,
    EMS_FAULT_STOPPED,
    EMS_FAULT_RECOVERING
} s_faultState = EMS_FAULT_NONE;


static uint8_t s_testResults[EMS_TEST_COUNT];
static const char * const s_testNames[EMS_TEST_COUNT] =
{
    "K1 Button", "K2 Button", "LED ON", "LED OFF", "3 Short Beeps", "Long Beep"
};

static volatile Key_t s_keyK1;
static volatile Key_t s_keyK2;
static volatile uint8_t s_buttonInputState = 0U;

static volatile uint8_t s_ems_enabled_flag = 0U;
static volatile uint8_t s_powerOffRequested_flag = 0U;
static volatile uint8_t s_shutdownLatched_flag = 0U;

static volatile uint32_t s_emsTimeMs = 0U;
static volatile uint32_t s_buttonTestStartTimeMs = 0U;
static volatile uint32_t s_buzzerStartTimeMs = 0U;
static uint32_t s_faultRecoveryStartMs = 0U;

static volatile EmsTestState_t s_currentTestState = EMS_TEST_INIT;
static volatile BuzzerPattern_t s_buzzerPattern = BUZZER_OFF;

/*
 * Function name    : EMS_SetALL_LEDS
 * Return Value     : None
 * Input Parameters : uint8_t l_on
 * Local Variables  : None
 * Global Variables : PRINTER_PDL
 * Description      : Set the six test indicators without starting the radio.
 */
static void EMS_SetALL_LEDS(uint8_t l_on)
{
    if (l_on)
    {
        PRINTER_PDL.SYS._LED_Power_ON();
        PRINTER_PDL.SYS._Charge_LED1_ON();
        PRINTER_PDL.SYS._Charge_LED2_ON();
        PRINTER_PDL.SYS._Charge_LED3_ON();
        PRINTER_PDL.SYS._LED_BT_Link_ON();
        PRINTER_PDL.SYS._LED_Stauts_ON();
    }
    else
    {
        PRINTER_PDL.SYS._LED_Power_OFF();
        PRINTER_PDL.SYS._Charge_LED1_OFF();
        PRINTER_PDL.SYS._Charge_LED2_OFF();
        PRINTER_PDL.SYS._Charge_LED3_OFF();
        PRINTER_PDL.SYS._LED_BT_Link_OFF();
        PRINTER_PDL.SYS._LED_Stauts_OFF();
    }
}

/*
 * Function name    : EMS_Set_BuzzerPattern
 * Return Value     : None
 * Input Parameters : BuzzerPattern_t l_pattern
 * Local Variables  : uint32_t l_mask
 * Global Variables : s_buzzerPattern, s_buzzerStartTimeMs, s_emsTimeMs,
 *                    s_buttonInputState, PRINTER_PDL
 * Description      : Start or cancel sound atomically. Only a fresh prompt arms input.
 */
static void EMS_Set_BuzzerPattern(BuzzerPattern_t l_pattern)
{
    uint32_t l_mask = get_primask();

    __SETPRIMASK();
    if (l_pattern != BUZZER_OFF)
    {
        s_buttonInputState = EMS_INPUT_OFF;
    }
    s_buzzerStartTimeMs = s_emsTimeMs;
    s_buzzerPattern = l_pattern;
    if (l_pattern == BUZZER_OFF)
    {
        PRINTER_PDL.SYS._BEEP_DIS();
    }
    else
    {
        PRINTER_PDL.SYS._BEEP_EN();
    }
    if (!l_mask)
    {
        __RESETPRIMASK();
    }
}

#if KEY_PRESS_DEBOUNCE_MS > 255U || KEY_RELEASE_DEBOUNCE_MS > 255U
#error "Key debounce must fit in one byte"
#endif

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Modification
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Count stable samples separately from elapsed milliseconds.
 * 2. Remember a qualified second press until release or hold.
 * 3. Preserve the original hold duration across contact bounce.
 */

/*
 * Function name    : Key_Driver_Update
 * Return Value     : None
 * Input Parameters : volatile Key_t *l_key, uint8_t l_pressed
 * Local Variables  : None
 * Global Variables : None
 * Description      : Classify one sample without overwriting an unread event.
 */
static void Key_Driver_Update(volatile Key_t *l_key, uint8_t l_pressed)
{
    switch (l_key->state)
    {
        case KEY_STATE_IDLE:
        case KEY_STATE_DEBOUNCE_PRESS:
        case KEY_STATE_WAIT_SECOND_TAP:
            l_key->debounceTimeMs = l_pressed ? l_key->debounceTimeMs + 1U : 0U;
            if (l_key->debounceTimeMs >= KEY_PRESS_DEBOUNCE_MS)
            {
                /* A stable second press at exactly 300 ms still qualifies. */
                l_key->secondTap = (l_key->state == KEY_STATE_WAIT_SECOND_TAP);
                l_key->timer = KEY_PRESS_DEBOUNCE_MS;
                l_key->debounceTimeMs = 0U;
                l_key->state = KEY_STATE_WAIT_RELEASE;
                return;
            }
            if (l_key->state == KEY_STATE_WAIT_SECOND_TAP)
            {
                if (++l_key->timer < KEY_DOUBLE_TAP_MS)
                {
                    return;
                }
                if (l_key->event == KEY_EVENT_NONE)
                {
                    l_key->event = KEY_EVENT_SINGLE_TAP;
                }
                l_key->timer = 0U;
            }
            /* Keep any partial press as the start of a new pair. */
            l_key->state = l_pressed ? KEY_STATE_DEBOUNCE_PRESS : KEY_STATE_IDLE;
            return;

        case KEY_STATE_WAIT_RELEASE:
        case KEY_STATE_DEBOUNCE_RELEASE:
        case KEY_STATE_HOLD:
            break;

        default:
            l_key->state = KEY_STATE_IDLE;
            l_key->timer = 0U;
            l_key->debounceTimeMs = 0U;
            l_key->secondTap = 0U;
            return;
    }

    if (!l_pressed)
    {
        if (l_key->state != KEY_STATE_HOLD)
        {
            l_key->state = KEY_STATE_DEBOUNCE_RELEASE;
        }
        if (++l_key->debounceTimeMs < KEY_RELEASE_DEBOUNCE_MS)
        {
            return;
        }
        if (l_key->secondTap && l_key->event == KEY_EVENT_NONE)
        {
            l_key->event = KEY_EVENT_DOUBLE_TAP;
        }
        l_key->state = (l_key->state == KEY_STATE_HOLD || l_key->secondTap) ?
                       KEY_STATE_IDLE : KEY_STATE_WAIT_SECOND_TAP;
        l_key->timer = 0U;
        l_key->debounceTimeMs = 0U;
        l_key->secondTap = 0U;
        return;
    }

    /* A brief opening belongs to the same hold. Count it only on reclosure. */
    l_key->timer += l_key->debounceTimeMs + 1U;
    l_key->debounceTimeMs = 0U;
    if (l_key->timer >= EMS_POWER_OFF_HOLD_MS)
    {
        l_key->timer = EMS_POWER_OFF_HOLD_MS;
    }
    if (l_key->timer < KEY_HOLD_MS)
    {
        l_key->state = KEY_STATE_WAIT_RELEASE;
    }
    else if (l_key->state != KEY_STATE_HOLD)
    {
        l_key->state = KEY_STATE_HOLD;
        l_key->secondTap = 0U;
        if (l_key->event == KEY_EVENT_NONE)
        {
            l_key->event = KEY_EVENT_HOLD;
        }
    }
}

/*
 * Function name    : EMS_Tick1ms
 * Return Value     : None
 * Input Parameters : None
 * Local Variables  : uint8_t l_k1, l_k2, l_pending, uint32_t l_elapsed
 * Global Variables : PRINTER_PDL, s_keyK1, s_keyK2, s_ems_enabled_flag, s_emsTimeMs,
 *                    s_buttonInputState, s_powerOffRequested_flag, s_currentTestState,
 *                    s_buttonTestStartTimeMs, s_buzzerPattern, s_buzzerStartTimeMs
 * Description      : Sample inputs and drive outputs once per enabled millisecond.
 */
void EMS_Tick1ms(void)
{
    uint8_t l_k1, l_k2, l_pending;
    uint32_t l_elapsed;

    if (!s_ems_enabled_flag)
    {
        return;         // mukesh - early return if ems was not Initiated yet
    }
    ++s_emsTimeMs;

    l_k1 = !PRINTER_PDL.SYS._GetKey_POW();  // POWER_KEY
    l_k2 = !PRINTER_PDL.SYS._GetKey_LF();   // FEED_KEY
    if (l_k1 && l_k2 && s_buttonInputState == EMS_INPUT_READY)
    {
        s_buttonInputState = EMS_WAIT_RELEASE;
    }
    l_pending = (s_currentTestState == EMS_TEST_K1) ?
                s_keyK1.event != KEY_EVENT_NONE : s_keyK2.event != KEY_EVENT_NONE;
    Key_Driver_Update(&s_keyK1, l_k1);
    Key_Driver_Update(&s_keyK2, l_k2);
    if (s_keyK1.state == KEY_STATE_HOLD && s_keyK1.timer == EMS_POWER_OFF_HOLD_MS)
    {
        s_powerOffRequested_flag = 1U;         // mukesh - pressed and hold for 3 sec to turn OFF
    }
    if (s_buttonInputState != EMS_INPUT_READY || s_powerOffRequested_flag)
    {
        s_keyK1.event = KEY_EVENT_NONE;
        s_keyK2.event = KEY_EVENT_NONE;
    }

    /* A pending timely answer remains valid if the foreground is delayed. */
    if (!l_pending && s_emsTimeMs - s_buttonTestStartTimeMs >
        EMS_RESPONSE_WINDOW_MS + KEY_DOUBLE_TAP_MS)
    {
        if (s_currentTestState == EMS_TEST_K1 && s_keyK1.event == KEY_EVENT_SINGLE_TAP)
        {
            s_keyK1.event = KEY_EVENT_NONE;
        }
        if (s_currentTestState == EMS_TEST_K2 && s_keyK2.event == KEY_EVENT_SINGLE_TAP)
        {
            s_keyK2.event = KEY_EVENT_NONE;
        }
    }

    if (s_buzzerPattern != BUZZER_OFF)
    {
        l_elapsed = s_emsTimeMs - s_buzzerStartTimeMs;
        if (s_buzzerPattern == BUZZER_LONG_BEEP)
        {
            if (l_elapsed >= EMS_LONG_ON_MS)
            {
                EMS_Set_BuzzerPattern(BUZZER_OFF);
            }
        }
        else if (l_elapsed >= 3U * EMS_SHORT_ON_MS + 2U * EMS_SHORT_GAP_MS)
        {
            EMS_Set_BuzzerPattern(BUZZER_OFF);
        }
        else if (l_elapsed % (EMS_SHORT_ON_MS + EMS_SHORT_GAP_MS) == 0U)
        {
            PRINTER_PDL.SYS._BEEP_EN();
        }
        else if (l_elapsed % (EMS_SHORT_ON_MS + EMS_SHORT_GAP_MS) == EMS_SHORT_ON_MS)
        {
            PRINTER_PDL.SYS._BEEP_DIS();
        }
    }
    if (s_faultState == EMS_FAULT_NONE && !s_shutdownLatched_flag && s_currentTestState == EMS_TEST_FAILED && s_emsTimeMs % EMS_BLINK_MS == 0U)
    {
        PRINTER_PDL.SYS._LED_Stauts_Trig();
    }
}

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Reset session data only after the previous printer job has stopped.
 * 2. Publish validated text as a single RAM job.
 * 3. Accept one answer per prompt and show the verdict after the last line.
 */

/*
 * Function name    : EMS_Init
 * Return Value     : None
 * Input Parameters : None
 * Local Variables  : uint32_t l_mask
 * Global Variables : Module session state, results, key drivers and outputs
 * Description      : Start a fresh session with input disabled until the first prompt.
 */
void EMS_Init(void)
{
    uint32_t l_mask = get_primask();

    __SETPRIMASK();
    s_ems_enabled_flag = 0U;
    s_buttonInputState = EMS_INPUT_OFF;
    s_powerOffRequested_flag = 0U;
    s_shutdownLatched_flag = 0U;
    s_faultState = EMS_FAULT_NONE;
    s_faultRecoveryStartMs = 0U;
    s_emsTimeMs = 0U;
    s_buttonTestStartTimeMs = 0U;
    s_currentTestState = EMS_TEST_INIT;
    s_keyK1 = (Key_t){0};
    s_keyK2 = (Key_t){0};
    if (!l_mask)
    {
        __RESETPRIMASK();
    }
    memset(s_testResults, EMS_NOT_TESTED, sizeof(s_testResults));
    EMS_SetALL_LEDS(0U);
    EMS_Set_BuzzerPattern(BUZZER_OFF);
    s_ems_enabled_flag = 1U;
}

/*
 * Function name    : EMS_PrintMessage
 * Return Value     : uint8_t | 1 if published, 0 if rejected
 * Input Parameters : const char *l_text
 * Local Variables  : uint16_t l_messageLength, uint8_t l_width, l_char, uint32_t l_mask
 * Global Variables : RAM printer job, s_buttonInputState, s_powerOffRequested_flag
 * Description      : Validate a literal or an in-place formatted job before publishing.
 */
static uint8_t EMS_PrintMessage(const char *l_text)
{
    uint16_t l_messageLength = 0U;
    uint8_t l_width = 0U, l_char;
    uint32_t l_mask;

    if (s_powerOffRequested_flag || !EMS_PRINTER_IDLE() || !l_text || !*l_text)
    {
        return 0U;
    }
    while (l_messageLength < BUFFERSIZE && l_text[l_messageLength])
    {
        l_char = (uint8_t)l_text[l_messageLength];
        if (l_char == '\r' || l_char == '\n')
        {
            l_width = 0U;
        }
        else if (l_char < 32U || l_char > 126U || ++l_width > EMS_LINE_WIDTH)
        {
            return 0U;
        }
        ++l_messageLength;
    }
    if (l_messageLength == BUFFERSIZE &&
        (l_text == (const char *)receive_bufer || l_text[l_messageLength]))
    {
        return 0U;
    }
    if (l_text != (const char *)receive_bufer)
    {
        memcpy(receive_bufer, l_text, l_messageLength);
    }

    l_mask = get_primask();
    __SETPRIMASK();
    if (s_powerOffRequested_flag || !EMS_PRINTER_IDLE())
    {
        l_messageLength = 0U;
    }
    else
    {
        s_buttonInputState = EMS_INPUT_OFF;
        g_Order_count = 0U;
        g_Receive_count = (l_messageLength == BUFFERSIZE) ? 0U : l_messageLength;
        Receive_count = l_messageLength;
    }
    if (!l_mask)
    {
        __RESETPRIMASK();
    }
    return l_messageLength != 0U;
}

/*
 * Function name    : EMS_PrintTestResults
 * Return Value     : uint8_t | 1 if all six results were published, 0 otherwise
 * Input Parameters : None
 * Local Variables  : uint16_t l_messageLength, char l_printLine[35], int l_length,
 *                    uint8_t l_passCount, l_failCount, l_index
 * Global Variables : s_testResults, s_testNames, chip_id, receive_bufer
 * Description      : Compose the complete report in idle RAM. Reject partial data.
 */
static uint8_t EMS_PrintTestResults(void)
{
    uint16_t l_messageLength = 0U;
    char l_printLine[35];
    int l_length;
    uint8_t l_passCount = 0U, l_failCount = 0U, l_index;

    if (s_powerOffRequested_flag || !EMS_PRINTER_IDLE())
    {
        return 0U;
    }
    l_length = snprintf((char *)receive_bufer, BUFFERSIZE,
                        EMS_BORDER "        EMS TEST REPORT\r\n" EMS_BORDER
                        "Model                      SR588\r\n"
                        "EMS Version                 " EMS_VERSION "\r\n"
                        "Chip ID        " EMS_ID_FORMAT "\r\n", EMS_ID_BYTES);
    if (l_length < 0 || (unsigned)l_length >= BUFFERSIZE)
    {
        return 0U;
    }
    l_messageLength = (uint16_t)l_length;
    for (l_index = 0U; l_index < EMS_TEST_COUNT; ++l_index)
    {
        if (s_testResults[l_index] == EMS_PASS)
        {
            ++l_passCount;
        }
        else if (s_testResults[l_index] == EMS_FAIL)
        {
            ++l_failCount;
        }
        else
        {
            return 0U;
        }
        l_length = snprintf(l_printLine, sizeof(l_printLine), "%s %.*s %s\r\n",
                            s_testNames[l_index], 24 - (int)strlen(s_testNames[l_index]),
                            "..................", s_testResults[l_index] == EMS_PASS ? "PASS" : "FAIL");
        if (l_length < 0 || (unsigned)l_length >= sizeof(l_printLine) ||
            (unsigned)l_length >= BUFFERSIZE - l_messageLength)
        {
            return 0U;
        }
        memcpy(receive_bufer + l_messageLength, l_printLine, (unsigned)l_length);
        l_messageLength += (uint16_t)l_length;
    }
    l_length = snprintf((char *)receive_bufer + l_messageLength, BUFFERSIZE - l_messageLength,
                        "\r\n" EMS_RULE "Tests Passed               %02u/06\r\n"
                        "Tests Failed               %02u/06\r\n" EMS_BORDER
                        "\r\n        RESULT : %s\r\n\r\n" EMS_BORDER
                        "       EMS TEST COMPLETE\r\n" EMS_BORDER,
                        (unsigned)l_passCount, (unsigned)l_failCount,
                        l_passCount == EMS_TEST_COUNT ? "PASSED" : "FAILED");
    return l_length >= 0 && (unsigned)l_length < BUFFERSIZE - l_messageLength &&
           EMS_PrintMessage((const char *)receive_bufer);
}

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 *
 * Logic Explanation:
 * 1. Detect paper loss and battery undervoltage before print completion handling.
 * 2. Stop hardware once, disarm input and silence outputs during cancellation.
 * 3. Require 20 ms of healthy power, paper and released keys before restart.
 */
/*
 * Function name    : EMS_HandleFaults
 * Return Value     : uint8_t | 1 while cancelling or holding, 0 when healthy
 * Input Parameters : None
 * Local Variables  : uint8_t l_paperFault, l_lowBattery, l_keysReleased,
 *                    l_fault
 * Global Variables : PRINTER_PDL, g_LPSStatus, g_PE_Standard, s_emsTimeMs,
 *                    module fault and shutdown state
 * Description      : Cancel unsafe jobs and restart only after stable recovery.
 */
static uint8_t EMS_HandleFaults(void)
{
    uint8_t l_paperFault = g_LPSStatus < g_PE_Standard;
    uint8_t l_lowBattery;
    uint8_t l_keysReleased = PRINTER_PDL.SYS._GetKey_POW() &&
                             PRINTER_PDL.SYS._GetKey_LF();
    uint8_t l_fault = l_paperFault && s_currentTestState != EMS_TEST_INIT;

    if (s_shutdownLatched_flag)
    {
        return 1U;
    }
    g_PowerVol = PRINTER_PDL.ADC._GetDriveVoltage();
    l_lowBattery = g_PowerVol <= BATTERY_POWER_00 && !PRINTER_PDL.USB._GetUSBDet();
    if (s_powerOffRequested_flag)
    {
        s_shutdownLatched_flag = 1U;
        s_buttonInputState = EMS_INPUT_OFF;
        EMS_Set_BuzzerPattern(BUZZER_OFF);
        EMS_SetALL_LEDS(0U);
        if (s_faultState == EMS_FAULT_NONE)
        {
            EMS_StopPrinter();
            s_faultState = EMS_FAULT_STOPPED;
        }
        (void)Power_off();
        return 1U;
    }
    if (l_fault || l_lowBattery)
    {
        s_buttonInputState = EMS_INPUT_OFF;
        s_keyK1.event = KEY_EVENT_NONE;
        s_keyK2.event = KEY_EVENT_NONE;
        EMS_Set_BuzzerPattern(BUZZER_OFF);
        EMS_SetALL_LEDS(0U);
        if (s_faultState == EMS_FAULT_NONE)
        {
            EMS_StopPrinter();
        }
        s_faultState = EMS_FAULT_STOPPED;
        return 1U;
    }
    if (s_faultState == EMS_FAULT_NONE)
    {
        return 0U;
    }
    if (!l_keysReleased || l_paperFault || l_lowBattery)
    {
        s_faultState = EMS_FAULT_STOPPED;
        return 1U;
    }
    if (s_faultState == EMS_FAULT_STOPPED)
    {
        s_faultRecoveryStartMs = s_emsTimeMs;
        s_faultState = EMS_FAULT_RECOVERING;
        return 1U;
    }
    if ((uint32_t)(s_emsTimeMs - s_faultRecoveryStartMs) < 20U || !EMS_PRINTER_IDLE())
    {
        return 1U;
    }
    EMS_Init();
    return 0U;
}

/*
 * Function name    : EMS_RunTestSequence
 * Return Value     : uint8_t | 1 on cancellation, 0 otherwise
 * Input Parameters : None
 * Local Variables  : uint32_t l_mask, l_elapsed, KeyEvent_t l_k1, l_k2,
 *                    uint8_t l_held, l_index, l_result, l_sent, int l_length,
 *                    const char *l_text, *l_label, EmsTestState_t l_next
 * Global Variables : EMS session, printer state, chip_id, receive_bufer, PRINTER_PDL
 * Description      : Service one foreground step. Never wait for paper, sound or keys.
 */
uint8_t EMS_RunTestSequence(void)
{
    uint32_t l_mask, l_elapsed;
    KeyEvent_t l_k1, l_k2;
    uint8_t l_held, l_index = 0U, l_result, l_sent;
    int l_length = 0;
    const char *l_text = NULL, *l_label = NULL;
    EmsTestState_t l_next = s_currentTestState;

    if (EMS_HandleFaults())
    {
        return 1U;
    }
    if (!s_ems_enabled_flag || !EMS_PRINTER_IDLE() || s_buzzerPattern != BUZZER_OFF ||
        s_currentTestState == EMS_TEST_PASSED || s_currentTestState == EMS_TEST_FAILED)
    {
        return 0U;
    }

    if (s_currentTestState == EMS_TEST_INIT &&
        (g_LPSStatus < g_PE_Standard || !PRINTER_PDL.SYS._GetKey_POW() ||
         !PRINTER_PDL.SYS._GetKey_LF()))
    {
        return 0U;
    }

    /* Snapshot and consume each event once. Do not restart a deadline after a chord. */
    l_mask = get_primask();
    __SETPRIMASK();
    l_k1 = s_keyK1.event;
    l_k2 = s_keyK2.event;
    s_keyK1.event = KEY_EVENT_NONE;
    s_keyK2.event = KEY_EVENT_NONE;
    l_held = (s_keyK1.state != KEY_STATE_IDLE && s_keyK1.state != KEY_STATE_WAIT_SECOND_TAP)
             || s_keyK1.debounceTimeMs;
    if (s_currentTestState != EMS_PRINT_RESULTS &&
        (s_buttonInputState == EMS_INPUT_OFF || s_buttonInputState == EMS_WAIT_RELEASE))
    {
        l_k1 = KEY_EVENT_NONE;
        l_k2 = KEY_EVENT_NONE;
        if (s_buttonInputState == EMS_INPUT_OFF &&
            (s_currentTestState == EMS_TEST_K1 || s_currentTestState == EMS_TEST_K2))
        {
            s_buttonTestStartTimeMs = s_emsTimeMs;
        }
        if (l_held || s_keyK2.debounceTimeMs ||
            (s_keyK2.state != KEY_STATE_IDLE && s_keyK2.state != KEY_STATE_WAIT_SECOND_TAP))
        {
            s_buttonInputState = EMS_WAIT_RELEASE;
        }
        else
        {
            s_keyK1 = (Key_t){0};
            s_keyK2 = (Key_t){0};
            s_buttonInputState = EMS_INPUT_READY;
        }
    }
    l_elapsed = s_emsTimeMs - s_buttonTestStartTimeMs;
    if (!l_mask)
    {
        __RESETPRIMASK();
    }
    if (s_powerOffRequested_flag)
    {
        return 1U;
    }
    l_result = l_k1 == KEY_EVENT_SINGLE_TAP ? EMS_PASS : EMS_FAIL;
    switch (s_currentTestState)
    {
        case EMS_TEST_INIT:
            if (s_buttonInputState != EMS_INPUT_READY)
            {
                return 0U;
            }
            l_length = snprintf((char *)receive_bufer, BUFFERSIZE,
                                EMS_BORDER "         SR588 EMS TEST\r\n" EMS_BORDER
                                "        EMS TEST STARTED\r\n" EMS_RULE
                                "EMS VERSION : " EMS_VERSION "\r\nCHIP ID : " EMS_ID_FORMAT
                                EMS_RULE "Hold K1 for 3s to abort and\r\npower off. Tap to respond.\r\n"
                                "\r\n1. BUTTON TEST\r\n" EMS_RULE "Press K1 within 3 seconds\r\n",
                                EMS_ID_BYTES);
            l_next = EMS_TEST_K1;
            break;

        case EMS_TEST_K1:
        case EMS_TEST_K2:
            l_index = s_currentTestState == EMS_TEST_K2;
            if ((l_index ? l_k2 : l_k1) == KEY_EVENT_SINGLE_TAP)
            {
                s_testResults[l_index] = EMS_PASS;
                l_text = l_index ?
                    "K2 detected .............. PASS\r\n\r\nButton Test .............. PASS\r\n"
                    "\r\n2. LED TEST\r\n" EMS_RULE "Press K1 to turn ON all LEDs\r\n" :
                    "K1 detected .............. PASS\r\n\r\nPress K2 within 3 seconds\r\n";
                l_next = l_index ? EMS_TEST_LED_ON : EMS_TEST_K2;
            }
            else if (l_elapsed >= EMS_BUTTON_TIMEOUT_MS && !l_held)
            {
                s_testResults[l_index] = EMS_FAIL;
                l_text = l_index ? "BUTTON TEST - K2 TIMEOUT\r\nRESULT : FAILED\r\n" :
                                   "BUTTON TEST - K1 TIMEOUT\r\nRESULT : FAILED\r\n";
                l_next = EMS_PRINT_RESULTS;
            }
            else
            {
                return 0U;
            }
            break;

        case EMS_TEST_LED_ON:
        case EMS_TEST_LED_OFF:
            if (s_currentTestState == EMS_TEST_LED_ON)
            {
                if (l_k1 != KEY_EVENT_SINGLE_TAP) return 0U;
                EMS_SetALL_LEDS(1U);
                l_text = "\r\nAre all LEDs ON?\r\n" EMS_ANSWER;
                l_next = EMS_CONFIRM_LED_ON;
            }
            else
            {
                if (l_k2 != KEY_EVENT_SINGLE_TAP) return 0U;
                EMS_SetALL_LEDS(0U);
                l_text = "\r\nAre all LEDs OFF?\r\n" EMS_ANSWER;
                l_next = EMS_CONFIRM_LED_OFF;
            }
            break;

        case EMS_TEST_SHORT_BEEP:
        case EMS_TEST_LONG_BEEP:
            if (s_currentTestState == EMS_TEST_SHORT_BEEP)
            {
                if (l_k1 != KEY_EVENT_SINGLE_TAP) return 0U;
                EMS_Set_BuzzerPattern(BUZZER_THREE_SHORT_BEEPS);
                s_currentTestState = EMS_CONFIRM_SHORT_BEEP;
            }
            else
            {
                if (l_k2 != KEY_EVENT_SINGLE_TAP) return 0U;
                EMS_Set_BuzzerPattern(BUZZER_LONG_BEEP);
                s_currentTestState = EMS_CONFIRM_LONG_BEEP;
            }
            s_buttonInputState = EMS_WAIT_SOUND;
            return 0U;

        case EMS_CONFIRM_LED_ON:
        case EMS_CONFIRM_LED_OFF:
        case EMS_CONFIRM_SHORT_BEEP:
        case EMS_CONFIRM_LONG_BEEP:
            if (s_buttonInputState == EMS_WAIT_SOUND)
            {
                l_text = s_currentTestState == EMS_CONFIRM_SHORT_BEEP ?
                         "\r\nDid you hear 3 short beeps?\r\n" EMS_ANSWER :
                         "\r\nDid you hear 1 long beep?\r\n" EMS_ANSWER;
                break;
            }
            if ((l_k1 == KEY_EVENT_SINGLE_TAP) == (l_k2 == KEY_EVENT_SINGLE_TAP))
            {
                return 0U;
            }
            if (s_currentTestState == EMS_CONFIRM_LED_ON)
            {
                l_index = 2U;
                l_label = "LED ON Test .............. ";
                l_text = "Press K2 to turn OFF all LEDs\r\n";
                l_next = EMS_TEST_LED_OFF;
            }
            else if (s_currentTestState == EMS_CONFIRM_LED_OFF)
            {
                l_index = 3U;
                l_label = "LED OFF Test ............. ";
                l_text = "3. BUZZER TEST\r\n" EMS_RULE "Press K1 for 3 short beeps\r\n";
                l_next = EMS_TEST_SHORT_BEEP;
            }
            else if (s_currentTestState == EMS_CONFIRM_SHORT_BEEP)
            {
                l_index = 4U;
                l_label = "Short Beep Test .......... ";
                l_text = "Press K2 for 1 long beep\r\n";
                l_next = EMS_TEST_LONG_BEEP;
            }
            else
            {
                l_index = 5U;
                l_label = "Long Beep Test ........... ";
                l_text = "4. PRINT SELF TEST\r\n" EMS_RULE
                         "Double press K2 to print\r\nthe self-test report.\r\n";
                l_next = EMS_WAIT_DOUBLE_TAP_K2;
            }
            s_testResults[l_index] = l_result;
            l_length = snprintf((char *)receive_bufer, BUFFERSIZE, "\r\n%s%s\r\n\r\n%s",
                                l_label, l_result == EMS_PASS ? "PASS" : "FAIL", l_text);
            l_text = NULL;
            break;

        case EMS_WAIT_DOUBLE_TAP_K2:
            if (l_k2 != KEY_EVENT_DOUBLE_TAP) return 0U;
            l_next = EMS_PRINT_RESULTS;
            break;

        case EMS_PRINT_RESULTS:
            s_buttonInputState = EMS_INPUT_OFF;
            for (l_index = 0U; l_index < EMS_TEST_COUNT; ++l_index)
            {
                if (s_testResults[l_index] != EMS_PASS)
                {
                    s_currentTestState = EMS_TEST_FAILED;
                    return 0U;
                }
            }
            PRINTER_PDL.SYS._LED_Stauts_ON();
            s_currentTestState = EMS_TEST_PASSED;
            return 0U;

        default:
            return 0U;
    }

    if (s_currentTestState == EMS_WAIT_DOUBLE_TAP_K2)
    {
        l_sent = EMS_PrintTestResults();
    }
    else if (l_text)
    {
        l_sent = EMS_PrintMessage(l_text);
    }
    else
    {
        l_sent = l_length > 0 && (unsigned)l_length < BUFFERSIZE &&
                 EMS_PrintMessage((const char *)receive_bufer);
    }
    if (!l_sent)
    {
        s_buttonInputState = EMS_INPUT_OFF;
        EMS_SetALL_LEDS(0U);
        s_currentTestState = EMS_TEST_FAILED;
        return 1U;
    }
    s_currentTestState = l_next;
    return 0U;
}
#endif
