/*
 * File Name    : ems_v1_test.c
 * Author       : Mukesh Jat
 * Version      : EMS V1.0
 * Date         : 30-12-2026
 * Description  : Host-only 1 ms tests using the guided firmware source.
 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Replace only the PDL pins and interrupt primitives on the host.
 * 2. Exercise both keys with identical millisecond traces.
 * 3. Check retained events, abort priority and timed outputs.
 */
static unsigned keys, leds, sound, mask;
#define BATTERY_POWER_00 3440U
static unsigned g_PowerVol, driveVoltage = 3900, usbDetected, stopCalls, powerOffCalls;
static unsigned int fakeDriveVoltage(void) { return driveVoltage; }
static unsigned short fakeUsbDetected(void) { return (unsigned short)usbDetected; }
static uint32_t get_primask(void) { return mask; }
static void __SETPRIMASK(void) { mask = 1; }
static void __RESETPRIMASK(void) { mask = 0; }
static unsigned power(void) { return !(keys & 1); }
static unsigned feed(void) { return !(keys & 2); }
static void beep(void) { sound = 1; }
static void quiet(void) { sound = 0; }
static void toggle(void) { leds ^= 32; }

#define LED(name, bit) static void name##_ON(void) { leds |= (bit); } \
                       static void name##_OFF(void) { leds &= ~(bit); }
LED(powerLed, 1U)
LED(charge1, 2U)
LED(charge2, 4U)
LED(charge3, 8U)
LED(bt, 16U)
LED(status, 32U)

static const struct {
    struct {
        unsigned (*_GetKey_POW)(void), (*_GetKey_LF)(void);
        void (*_BEEP_EN)(void), (*_BEEP_DIS)(void), (*_LED_Stauts_Trig)(void);
        void (*_LED_Power_ON)(void), (*_LED_Power_OFF)(void);
        void (*_Charge_LED1_ON)(void), (*_Charge_LED1_OFF)(void);
        void (*_Charge_LED2_ON)(void), (*_Charge_LED2_OFF)(void);
        void (*_Charge_LED3_ON)(void), (*_Charge_LED3_OFF)(void);
        void (*_LED_BT_Link_ON)(void), (*_LED_BT_Link_OFF)(void);
        void (*_LED_Stauts_ON)(void), (*_LED_Stauts_OFF)(void);
    } SYS;
    struct {
        unsigned int (*_GetDriveVoltage)(void);
    } ADC;
    struct {
        unsigned short (*_GetUSBDet)(void);
    } USB;
} PRINTER_PDL = {{power, feed, beep, quiet, toggle, powerLed_ON, powerLed_OFF,
    charge1_ON, charge1_OFF, charge2_ON, charge2_OFF, charge3_ON, charge3_OFF,
    bt_ON, bt_OFF, status_ON, status_OFF},
    {fakeDriveVoltage}, {fakeUsbDetected}};

#include <string.h>
#define ENABLE_VAR 0x55AA
#define DISABLE_VAR 0xAA55
#define FINISH_PROCESS 0x5555
#define PRASE_PROCESS 0xA515
static unsigned capacity = 16384;
#define BUFFERSIZE capacity
static unsigned char receive_bufer[16384];
static unsigned Receive_count, g_Order_count, g_Receive_count;
static unsigned short g_PrintStatusReg, g_LPSStatus, g_PE_Standard = 300;
static struct { unsigned char m_GetdataPos; } s_PrintOrderstr;
static struct { unsigned short m_PrintEnd, m_StopPrint, m_In_printing; } s_PrinterMOTOPar;
static uint8_t chip_id[6] = {2, 0xbb, 0x2b, 0x7d, 0x43, 0xf9};

static void EMS_StopPrinter(void)
{
    ++stopCalls;
    Receive_count = g_Order_count = g_Receive_count = 0;
    s_PrintOrderstr.m_GetdataPos = 0;
    s_PrinterMOTOPar.m_PrintEnd = s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;
}
static unsigned Power_off(void) { ++powerOffCalls; return 0; }

#include "../ems_test_code/ems_test_code.c"

static void ticks(unsigned buttons, unsigned ms)
{
    keys = buttons;
    while (ms--) EMS_Tick1ms();
}

static void reset(void)
{
    s_keyK1 = (Key_t){0};
    s_keyK2 = (Key_t){0};
    s_shutdownLatched_flag = 0;
    s_faultState = EMS_FAULT_NONE;
    s_ems_enabled_flag = s_buttonInputState = 1;
    s_powerOffRequested_flag = s_emsTimeMs = s_buttonTestStartTimeMs = 0;
    s_currentTestState = EMS_CONFIRM_LED_ON;
    s_buzzerPattern = BUZZER_OFF;
    mask = leds = sound = 0;
    driveVoltage = 3900;
    usbDetected = stopCalls = powerOffCalls = 0;
}

static void TestKeys(void)
{
    reset();
    s_ems_enabled_flag = 0;
    ticks(1, 3000);
    assert(!s_emsTimeMs && !s_powerOffRequested_flag);
    s_ems_enabled_flag = 1;
    s_buttonInputState = 0;
    ticks(1, 80);
    ticks(0, 330);
    assert(!s_keyK1.event);
    s_buttonInputState = 1;
    ticks(1, 19);
    ticks(0, 320);
    assert(!s_keyK1.event);
    ticks(1, 20);
    ticks(0, 19);
    ticks(1, 1);
    ticks(0, 20 + 299);
    assert(!s_keyK1.event);
    ticks(0, 1);
    ticks(1, 500);
    assert(s_keyK1.event == KEY_EVENT_SINGLE_TAP);
    reset();
    ticks(1, 40);
    ticks(3, 30);
    ticks(2, 40);
    ticks(0, 400);
    assert(!s_keyK1.event && !s_keyK2.event);
    for (unsigned release = 3000; release <= 3001; ++release) {
        reset();
        s_currentTestState = EMS_TEST_K1;
        ticks(0, release - 40);
        ticks(1, 20);
        ticks(0, 500);
        assert((s_keyK1.event == KEY_EVENT_SINGLE_TAP) == (release == 3000));
    }
    puts("TestKeys PASS");
}

static void TestAbort(void)
{
    for (unsigned k = 1; k <= 2; ++k) {
        reset();
        volatile Key_t *key = k == 1 ? &s_keyK1 : &s_keyK2;
        ticks(k, 499);
        assert(!key->event);
        ticks(k, 1);
        assert(key->event == KEY_EVENT_HOLD);
        key->event = KEY_EVENT_NONE;
        ticks(k, 2000);
        ticks(0, 5);
        assert(key->pressTimeMs == 2500 && key->debounceCount == 5);
        ticks(k, 494);
        assert(key->pressTimeMs == 2999 && !key->debounceCount);
        assert(!s_powerOffRequested_flag);
        ticks(k, 1);
        assert(s_powerOffRequested_flag == (k == 1));
        ticks(k, 66000);
        assert(key->pressTimeMs == 3000);
        ticks(0, 400);
        assert(!key->event);
    }
    reset();
    s_buttonInputState = 0;
    ticks(1, 2000);
    EMS_Set_BuzzerPattern(BUZZER_LONG_BEEP);
    ticks(3, 1000);
    assert(s_powerOffRequested_flag && !sound);
    reset();
    ticks(1, 2999);
    ticks(0, 20);
    assert(!s_powerOffRequested_flag);
    reset();
    s_currentTestState = EMS_TEST_K1;
    ticks(0, 500);
    ticks(1, 2500);
    s_buttonInputState = 0;
    s_currentTestState = EMS_TEST_FAILED;
    ticks(1, 500);
    assert(s_powerOffRequested_flag && !s_keyK1.event);
    reset();
    ticks(1, 490);
    ticks(0, 15);
    ticks(1, 1);
    assert(s_keyK1.event == KEY_EVENT_HOLD && s_keyK1.pressTimeMs == 506);
    puts("TestAbort PASS");
}

static void TestDoubleTap(void)
{
    for (unsigned k = 1; k <= 2; ++k) {
        volatile Key_t *key = k == 1 ? &s_keyK1 : &s_keyK2;
        for (unsigned gap = 299; gap <= 301; ++gap) {
            reset();
            ticks(k, 20);
            ticks(0, gap);
            ticks(k, 20);
            if (gap == 301) {
                assert(key->event == KEY_EVENT_SINGLE_TAP);
                key->event = KEY_EVENT_NONE;
            }
            ticks(0, 19);
            assert(!key->event);
            ticks(0, 1);
            if (gap == 301) ticks(0, 300);
            assert(key->event == (gap == 301 ? KEY_EVENT_SINGLE_TAP : KEY_EVENT_DOUBLE_TAP));
            key->event = KEY_EVENT_NONE;
            ticks(0, 400);
            assert(!key->event);
        }
        reset();
        ticks(k, 20);
        ticks(0, 100);
        ticks(k, 20);
        ticks(0, 19);
        assert(key->tapPending && key->debounceCount == 19);
        ticks(k, 1);
        assert(key->tapPending && !key->debounceCount);
        ticks(0, 20);
        assert(key->event == KEY_EVENT_DOUBLE_TAP);
        assert(!key->tapPending && !key->debounceCount);
        reset();
        ticks(k, 20);
        ticks(0, 100);
        ticks(k, 500);
        assert(key->event == KEY_EVENT_HOLD && !key->tapPending);
        key->event = KEY_EVENT_NONE;
        ticks(0, 400);
        assert(!key->event && !key->stablePressed && !key->tapPending && !key->debounceCount);
        reset();
        ticks(k, 20);
        ticks(0, 100);
        ticks(k, 19);
        ticks(0, 201);
        assert(key->event == KEY_EVENT_SINGLE_TAP);
    }
    puts("TestDoubleTap PASS");
}

static void TestTiming(void)
{
    reset();
    EMS_SetALL_LEDS(1);
    ticks(0, 1000);
    assert(leds == 63);
    EMS_SetALL_LEDS(0);
    assert(!leds);
    s_currentTestState = EMS_TEST_FAILED;
    ticks(0, 499);
    assert(!leds);
    ticks(0, 1);
    assert(leds == 32);
    ticks(0, 500);
    assert(!leds);
    for (unsigned initial = 0; initial <= 1; ++initial) {
        mask = initial;
        s_emsTimeMs = UINT32_MAX - 250;
        EMS_Set_BuzzerPattern(BUZZER_THREE_SHORT_BEEPS);
        assert(mask == initial && !s_buttonInputState);
        for (unsigned ms = 0; ms < 500; ++ms) {
            assert(sound == (ms % 200 < 100));
            ticks(0, 1);
        }
        assert(!sound && s_buzzerPattern == BUZZER_OFF);
        EMS_Set_BuzzerPattern(BUZZER_LONG_BEEP);
        assert(sound && mask == initial);
        ticks(0, 999);
        assert(sound);
        ticks(0, 1);
        assert(!sound && s_buzzerPattern == BUZZER_OFF && !s_buttonInputState);
    }
    puts("TestTiming PASS");
}

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Compare the actual RAM jobs with the approved receipt examples.
 * 2. Drive all answer combinations using debounced key samples.
 * 3. Exercise delayed foreground service, cancellation and short buffers.
 */
static const char expectedSession[] =
    "================================\r\n"
    "         SR588 EMS TEST\r\n"
    "================================\r\n"
    "        EMS TEST STARTED\r\n"
    "--------------------------------\r\n"
    "EMS VERSION : V1.0\r\n"
    "CHIP ID : F9 43 7D 2B BB 02\r\n"
    "--------------------------------\r\n"
    "Hold K1 for 3s to abort and\r\n"
    "power off. Tap to respond.\r\n"
    "\r\n"
    "1. BUTTON TEST\r\n"
    "--------------------------------\r\n"
    "Press K1 within 3 seconds\r\n"
    "K1 detected .............. PASS\r\n"
    "\r\n"
    "Press K2 within 3 seconds\r\n"
    "K2 detected .............. PASS\r\n"
    "\r\n"
    "Button Test .............. PASS\r\n"
    "\r\n"
    "2. LED TEST\r\n"
    "--------------------------------\r\n"
    "Press K1 to turn ON all LEDs\r\n"
    "\r\n"
    "Are all LEDs ON?\r\n"
    "K1 = YES          K2 = NO\r\n"
    "\r\n"
    "LED ON Test .............. PASS\r\n"
    "\r\n"
    "Press K2 to turn OFF all LEDs\r\n"
    "\r\n"
    "Are all LEDs OFF?\r\n"
    "K1 = YES          K2 = NO\r\n"
    "\r\n"
    "LED OFF Test ............. PASS\r\n"
    "\r\n"
    "3. BUZZER TEST\r\n"
    "--------------------------------\r\n"
    "Press K1 for 3 short beeps\r\n"
    "\r\n"
    "Did you hear 3 short beeps?\r\n"
    "K1 = YES          K2 = NO\r\n"
    "\r\n"
    "Short Beep Test .......... PASS\r\n"
    "\r\n"
    "Press K2 for 1 long beep\r\n"
    "\r\n"
    "Did you hear 1 long beep?\r\n"
    "K1 = YES          K2 = NO\r\n"
    "\r\n"
    "Long Beep Test ........... PASS\r\n"
    "\r\n"
    "4. PRINT SELF TEST\r\n"
    "--------------------------------\r\n"
    "Double press K2 to print\r\n"
    "the self-test report.\r\n";
static const char expectedReport[] =
    "================================\r\n"
    "        EMS TEST REPORT\r\n"
    "================================\r\n"
    "Model                      SR588\r\n"
    "EMS Version                 V1.0\r\n"
    "Chip ID        F9 43 7D 2B BB 02\r\n"
    "\r\n"
    "K1 Button ............... PASS\r\n"
    "K2 Button ............... PASS\r\n"
    "LED ON .................. PASS\r\n"
    "LED OFF ................. PASS\r\n"
    "3 Short Beeps ........... PASS\r\n"
    "Long Beep ............... PASS\r\n"
    "\r\n"
    "--------------------------------\r\n"
    "Tests Passed               06/06\r\n"
    "Tests Failed               00/06\r\n"
    "================================\r\n"
    "\r\n"
    "        RESULT : PASSED\r\n"
    "\r\n"
    "================================\r\n"
    "       EMS TEST COMPLETE\r\n"
    "================================\r\n";

static char transcript[4096];
static void service(void)
{
    unsigned saved = mask;
    assert(EMS_RunTestSequence() == 0);
    assert(mask == saved);
}

static void drain(void)
{
    size_t offset = strlen(transcript);
    assert(Receive_count && g_Order_count == 0 && g_Receive_count == Receive_count % capacity);
    assert(offset + Receive_count < sizeof transcript);
    unsigned width = 0;
    for (unsigned i = 0; i < Receive_count; ++i) {
        unsigned ch = receive_bufer[i];
        if (ch == '\r' || ch == '\n') width = 0;
        else assert(ch >= 32 && ch <= 126 && ++width <= 32);
    }
    memcpy(transcript + offset, receive_bufer, Receive_count);
    transcript[offset + Receive_count] = 0;
    g_Order_count = g_Receive_count;
    Receive_count = 0;
    service();
}

static void start(void)
{
    keys = Receive_count = g_PrintStatusReg = s_PrintOrderstr.m_GetdataPos = 0;
    g_LPSStatus = 500;
    s_PrinterMOTOPar.m_PrintEnd = s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;
    transcript[0] = 0;
    unsigned saved = mask;
    EMS_Init();
    assert(mask == saved && !leds && !sound && !s_powerOffRequested_flag);
    for (int i = 0; i < 6; ++i) assert(s_testResults[i] == EMS_NOT_TESTED);
    service();
    assert(Receive_count && !s_buttonInputState);
    drain();
    assert(s_buttonInputState && s_currentTestState == EMS_TEST_K1);
}

static void tap(unsigned key)
{
    ticks(key, 20);
    ticks(0, 320);
    service();
}

static void pair(unsigned key)
{
    ticks(key, 20);
    ticks(0, 60);
    ticks(key, 20);
    service();
    assert(!Receive_count);
    ticks(0, 20);
    service();
}

static void TestSession(void)
{
    for (unsigned answers = 0; answers < 16; ++answers) {
        mask = answers & 1;
        start();
        tap(1);
        drain();
        tap(2);
        drain();
        unsigned passes = 2;
        for (unsigned step = 0; step < 4; ++step) {
            unsigned action = step % 2 + 1;
            tap(3 - action);
            assert(!Receive_count && !sound);
            tap(action);
            if (step >= 2) {
                assert(sound && !Receive_count);
                ticks(0, step == 2 ? 499 : 999);
                service();
                assert(!Receive_count);
                ticks(0, 1);
                service();
                assert(!sound);
            }
            assert(!s_buttonInputState);
            drain();
            ticks(0, 4000);
            service();
            assert(!Receive_count && leds == (step == 0 ? 63U : 0U));
            unsigned yes = (answers >> step) & 1;
            passes += yes;
            tap(yes ? 1 : 2);
            assert(s_testResults[step + 2] == (yes ? EMS_PASS : EMS_FAIL));
            if (step == 3 && !yes) {
                ticks(2, 20);
                ticks(0, 40);
                service();
                assert(Receive_count && !s_buttonInputState);
            }
            drain();
        }
        if (answers == 15) assert(!strcmp(transcript, expectedSession));
        assert(s_currentTestState == EMS_WAIT_DOUBLE_TAP_K2);
        transcript[0] = 0;
        tap(2);
        assert(!Receive_count && s_currentTestState == EMS_WAIT_DOUBLE_TAP_K2);
        pair(1);
        assert(!Receive_count);
        pair(2);
        assert(Receive_count && !leds && s_currentTestState == EMS_PRINT_RESULTS);
        service();
        drain();
        char totals[80];
        snprintf(totals, sizeof totals, "Tests Passed               %02u/06\r\nTests Failed               %02u/06", passes, 6 - passes);
        assert(strstr(transcript, totals));
        /* Only individual verdicts, totals and the final verdict may differ. */
        char expected[sizeof expectedReport];
        strcpy(expected, expectedReport);
        char *row = strstr(expected, "LED ON ");
        for (unsigned i = 0; i < 4; ++i) {
            row = strstr(row, "PASS");
            assert(row);
            if (!(answers & (1U << i))) memcpy(row, "FAIL", 4);
            row += 4;
        }
        memcpy(strstr(expected, "Tests Passed"), totals, strlen(totals));
        if (passes != 6) memcpy(strstr(expected, "PASSED"), "FAILED", 6);
        assert(!strcmp(transcript, expected));
        if (answers == 15) {
            assert(leds == 32 && s_currentTestState == EMS_TEST_PASSED);
        } else {
            assert(strstr(transcript, "RESULT : FAILED"));
            assert(s_currentTestState == EMS_TEST_FAILED);
            unsigned prior = leds;
            ticks(0, 500);
            assert((prior ^ leds) == 32);
        }
        assert(strstr(transcript, "EMS TEST COMPLETE"));
        pair(2);
        service();
        assert(!Receive_count);
    }
    mask = 0;
    /* Keep all keys disarmed while waiting for paper or the first print. */
    g_LPSStatus = 0;
    EMS_Init();
    service();
    assert(!Receive_count && !s_buttonInputState);
    g_LPSStatus = 500;
    service();
    assert(Receive_count);
    ticks(1, 25);
    ticks(0, 40);
    Receive_count = 0;
    s_PrinterMOTOPar.m_StopPrint = DISABLE_VAR;
    ticks(0, 3600);
    service();
    assert(!Receive_count && !s_buttonInputState);
    s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrintOrderstr.m_GetdataPos = 1;
    service();
    assert(!s_buttonInputState);
    s_PrintOrderstr.m_GetdataPos = 0;
    service();
    assert(s_buttonTestStartTimeMs == s_emsTimeMs && !s_keyK1.event);
    ticks(0, 500);
    service();
    assert(!Receive_count);
    tap(1);
    assert(Receive_count && !s_keyK1.event);
    ticks(2, 20);
    ticks(0, 80);
    drain();
    ticks(0, 300);
    service();
    assert(!Receive_count && s_testResults[1] == EMS_NOT_TESTED);
    puts("TestSession PASS");
}

static void TestTimeout(void)
{
    const unsigned releases[] = {2900, 3000, 3001, 0};
    for (unsigned key = 1; key <= 2; ++key) {
        for (unsigned i = 0; i < 4; ++i) {
            start();
            if (key == 2) { tap(1); drain(); }
            transcript[0] = 0;
            if (releases[i]) {
                ticks(0, releases[i] - 40);
                ticks(key, 20);
                ticks(0, 20 + 3500 - releases[i]);
            } else {
                tap(3 - key);
                ticks(0, 3159);
                service();
                assert(!Receive_count);
                ticks(0, 1);
            }
            service();
            assert(!leds);
            drain();
            if (i < 2) assert(s_testResults[key - 1] == EMS_PASS);
            else {
                assert(strstr(transcript, key == 1 ? "K1 TIMEOUT" : "K2 TIMEOUT"));
                assert(strstr(transcript, "FAILED") && s_currentTestState == EMS_TEST_FAILED);
                service();
                assert(!Receive_count);
            }
        }
    }
    start();
    ticks(0, 1000);
    ticks(1, 2500);
    service();
    assert(!Receive_count);
    ticks(1, 500);
    assert(EMS_RunTestSequence() && !Receive_count);
    start();
    ticks(2, 3500);
    service();
    assert(Receive_count);
    start();
    ticks(0, 2000);
    ticks(3, 40);
    ticks(0, 20);
    service();
    ticks(0, 1440);
    service();
    assert(Receive_count && s_testResults[0] == EMS_FAIL);
    start();
    s_buttonTestStartTimeMs = s_emsTimeMs = UINT32_MAX - 1000;
    ticks(0, 2960);
    tap(1);
    assert(s_testResults[0] == EMS_PASS);
    puts("TestTimeout PASS");
}

static void TestReceipt(void)
{
    start();
    assert(!EMS_PrintMessage("bad\x1b") && !Receive_count);
    assert(!EMS_PrintMessage("123456789012345678901234567890123") && !Receive_count);
    assert(!EMS_PrintTestResults() && !Receive_count);
    memset(s_testResults, EMS_PASS, 6);
    capacity = 250;
    assert(!EMS_PrintTestResults() && !Receive_count);
    capacity = 16384;
    g_PrintStatusReg = FINISH_PROCESS;
    assert(!EMS_PrintMessage("busy") && !Receive_count);
    g_PrintStatusReg = PRASE_PROCESS;
    assert(EMS_PrintMessage("ok\r\n") && Receive_count == 4);
    assert(!EMS_PrintMessage("duplicate") && Receive_count == 4);
    assert(!memcmp(receive_bufer, "ok\r\n", 4));
    Receive_count = 0;
    chip_id[5] = 1;
    start();
    assert(strstr(transcript, "CHIP ID : 01 43 7D 2B BB 02"));
    chip_id[5] = 0xf9;
    capacity = 4;
    assert(EMS_PrintMessage("OK\r\n") && Receive_count == 4 && !g_Receive_count);
    Receive_count = 0;
    assert(!EMS_PrintMessage("too long") && !Receive_count);
    capacity = 16384;
    start();
    memset(s_testResults, EMS_PASS, 6);
    s_currentTestState = EMS_WAIT_DOUBLE_TAP_K2;
    s_keyK2.event = KEY_EVENT_DOUBLE_TAP;
    capacity = sizeof(expectedReport) - 1;
    assert(EMS_RunTestSequence() == 1 && !Receive_count);
    assert(s_currentTestState == EMS_TEST_FAILED && !leds);
    capacity = 16384;
    puts("TestReceipt PASS");
}

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Hold the consumed prompt busy and verify its response clock starts at idle.
 * 2. Hold the final report busy and verify the verdict waits for motor stop.
 * 3. Check all six passing results before the final status LED is set.
 */
static void TestPrintDrain(void)
{
    keys = Receive_count = g_PrintStatusReg = s_PrintOrderstr.m_GetdataPos = 0;
    g_Order_count = g_Receive_count = 0;
    g_LPSStatus = 500;
    s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;
    EMS_Init();
    service();
    assert(Receive_count && s_currentTestState == EMS_TEST_K1);

    g_Order_count = g_Receive_count;
    Receive_count = 0;
    s_PrinterMOTOPar.m_StopPrint = DISABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = DISABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = ENABLE_VAR;
    ticks(0, 4000);
    service();
    assert(!Receive_count && !s_buttonInputState);
    assert(s_currentTestState == EMS_TEST_K1 && s_testResults[0] == EMS_NOT_TESTED);

    s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;
    service();
    assert(!Receive_count && s_buttonInputState);
    assert(s_buttonTestStartTimeMs == s_emsTimeMs);

    memset(s_testResults, EMS_PASS, 6);
    s_currentTestState = EMS_WAIT_DOUBLE_TAP_K2;
    s_keyK2.event = KEY_EVENT_DOUBLE_TAP;
    s_buttonInputState = 1;
    s_PrinterMOTOPar.m_StopPrint = DISABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = DISABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = ENABLE_VAR;
    service();
    assert(!Receive_count && !leds && s_currentTestState == EMS_WAIT_DOUBLE_TAP_K2);

    s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;
    service();
    assert(Receive_count && !leds && s_currentTestState == EMS_PRINT_RESULTS);

    g_Order_count = g_Receive_count;
    Receive_count = 0;
    s_PrinterMOTOPar.m_StopPrint = DISABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = DISABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = ENABLE_VAR;
    service();
    assert(!leds && s_currentTestState == EMS_PRINT_RESULTS);

    s_PrinterMOTOPar.m_StopPrint = ENABLE_VAR;
    s_PrinterMOTOPar.m_PrintEnd = ENABLE_VAR;
    s_PrinterMOTOPar.m_In_printing = DISABLE_VAR;
    service();
    assert(leds == 32 && s_currentTestState == EMS_TEST_PASSED);
    puts("TestPrintDrain PASS");
}

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Inject paper and battery faults at every printed prompt and footer phase.
 * 2. Verify cancellation clears pending RAM jobs and recovery starts a fresh welcome.
 * 3. Confirm USB charging exempts low voltage from battery shutdown.
 */
static void TestRestart(void)
{
    static const EmsTestState_t phases[] = {
        EMS_TEST_K1, EMS_TEST_K2, EMS_TEST_LED_ON,
        EMS_CONFIRM_LED_ON, EMS_TEST_LED_OFF, EMS_CONFIRM_LED_OFF,
        EMS_TEST_SHORT_BEEP, EMS_CONFIRM_SHORT_BEEP, EMS_TEST_LONG_BEEP,
        EMS_CONFIRM_LONG_BEEP, EMS_WAIT_DOUBLE_TAP_K2, EMS_PRINT_RESULTS
    };
    size_t i;

    reset();
    g_LPSStatus = 0;
    EMS_Init();
    service();
    assert(!Receive_count && !s_buttonInputState);
    g_LPSStatus = 500;
    ticks(0, 20);
    service();
    assert(Receive_count && strstr((char *)receive_bufer, "SR588 EMS TEST"));

    for (i = 0; i < sizeof(phases) / sizeof(phases[0]); ++i) {
        reset();
        g_LPSStatus = 500;
        EMS_Init();
        keys = 0;
        s_currentTestState = phases[i];
        if (phases[i] == EMS_PRINT_RESULTS) {
            Receive_count = 7;
            g_Receive_count = 7;
        }
        g_LPSStatus = 0;
        assert(EMS_RunTestSequence() == 1);
        assert(stopCalls == 1 && !Receive_count && !g_Order_count && !g_Receive_count);
        assert(!sound && !s_buttonInputState);

        g_LPSStatus = 500;
        (void)EMS_RunTestSequence();
        ticks(0, 20);
        service();
        assert(Receive_count && strstr((char *)receive_bufer, "SR588 EMS TEST"));
    }

    reset();
    g_LPSStatus = 500;
    EMS_Init();
    driveVoltage = BATTERY_POWER_00 - 1U;
    usbDetected = 1;
    assert(EMS_RunTestSequence() == 0 && !stopCalls && !powerOffCalls);
    usbDetected = 0;
    assert(EMS_RunTestSequence() == 1 && stopCalls == 1);
    assert(!powerOffCalls);
    driveVoltage = 3900;
    ticks(2, 40);
    assert(EMS_RunTestSequence() == 1 && !Receive_count);
    ticks(0, 30);
    assert(EMS_RunTestSequence() == 1);
    ticks(0, 19);
    assert(EMS_RunTestSequence() == 1 && !Receive_count);
    ticks(0, 1);
    service();
    assert(Receive_count && strstr((char *)receive_bufer, "EMS TEST STARTED"));
    /* Paper loss during recovery restarts the full wait without another stop. */
    reset();
    EMS_Init();
    s_currentTestState = EMS_TEST_K1;
    g_LPSStatus = 0;
    assert(EMS_RunTestSequence() == 1 && stopCalls == 1);
    g_LPSStatus = 500;
    assert(EMS_RunTestSequence() == 1);
    ticks(0, 19);
    g_LPSStatus = 0;
    assert(EMS_RunTestSequence() == 1 && stopCalls == 1);
    g_LPSStatus = 500;
    assert(EMS_RunTestSequence() == 1);
    ticks(0, 19);
    assert(EMS_RunTestSequence() == 1 && !Receive_count && stopCalls == 1);
    ticks(0, 1);
    service();
    assert(Receive_count && strstr((char *)receive_bufer, "EMS TEST STARTED"));
    puts("TestRestart PASS");
}

/*
 * Change Annotation
 * Author       : Mukesh Jat
 * Change Type  : Addition
 * Date         : 30-12-2026
 * Logic Explanation:
 * 1. Hold K1 through sound, active printing and result indication phases.
 * 2. Require one printer stop and one power-off request without reboot.
 * 3. Verify next valid boot initializes a clean session.
 */
static void TestPowerOff(void)
{
    static const EmsTestState_t phases[] = {
        EMS_CONFIRM_SHORT_BEEP, EMS_PRINT_RESULTS, EMS_TEST_PASSED
    };
    size_t i;

    for (i = 0; i < sizeof(phases) / sizeof(phases[0]); ++i) {
        reset();
        g_LPSStatus = 500;
        EMS_Init();
        keys = 0;
        s_currentTestState = phases[i];
        if (phases[i] == EMS_CONFIRM_SHORT_BEEP) {
            EMS_Set_BuzzerPattern(BUZZER_LONG_BEEP);
        } else if (phases[i] == EMS_PRINT_RESULTS) {
            Receive_count = 12;
            g_Receive_count = 12;
            s_PrinterMOTOPar.m_StopPrint = DISABLE_VAR;
            s_PrinterMOTOPar.m_In_printing = ENABLE_VAR;
        } else {
            leds = 32;
        }
        ticks(1, 3000);
        assert(EMS_RunTestSequence() == 1);
        assert(stopCalls == 1 && powerOffCalls == 1);
        assert(!sound && !Receive_count && !s_keyK1.event);
        assert(EMS_RunTestSequence() == 1 && stopCalls == 1 && powerOffCalls == 1);
        ticks(0, 100);
        assert(EMS_RunTestSequence() == 1 && !Receive_count);
    }

    reset();
    g_LPSStatus = 500;
    EMS_Init();
    assert(EMS_RunTestSequence() == 0 && Receive_count);
    puts("TestPowerOff PASS");
}

int main(void)
{
    TestKeys();
    TestAbort();
    TestDoubleTap();
    TestTiming();
    TestSession();
    TestTimeout();
    TestReceipt();
    TestPrintDrain();
    TestRestart();
    TestPowerOff();
    return 0;
}
