# SR588 guided EMS firmware architecture

**Design proposal for review** | Scope limited to guided EMS V1.0 | Firmware unchanged

Keep the existing 1 ms tick and one foreground test sequence. Make each test readable in order by keeping its action, accepted key, prompt and next step together. Keep power handling independent so a long K1 hold still works during printing, sound and fault recovery.

## 1. Where each decision belongs


```mermaid
flowchart TD
    A[Power key and startup] --> B[EMS_Init]
    B --> C[EMS_RunTestSequence]
    C --> D{Shutdown or fault?}
    D -->|Yes| E[Stop outputs and handle power or recovery]
    D -->|No| F{Ready for a test step?}
    F -->|No| G[Return to printer loop]
    F -->|Yes| H[Consume events and execute one case]
    H --> I[Apply output or submit print job]
    I --> G
    E --> G
    G --> C
    T[1 ms tick] --> K[Update keys, buzzer and failure LED]
    K -. Events and shutdown request .-> C
```

| Source | Responsibility |
|---|---|
| [PrintCore.C](../Code/PrintCore.C) | Check the power key at startup, wait for release, initialize EMS and service it while printing. |
| [ems_test_code.c](../ems_test_code/ems_test_code.c) | Sample keys, control timed outputs, handle shutdown and faults, run the six tests and prepare print jobs. |
| [ReceiveBufferPro.c](../Code/ReceiveBufferPro.c) | Keep the existing printer path responsive to EMS cancellation. |
| [ems_test_code.h](../ems_test_code/ems_test_code.h) | Keep the existing public interface. |

## 2. What changes in the proposed design

| Current review difficulty | Proposed change |
|---|---|
| The foreground function reads raw debounce fields for both keys. | Use one private predicate, `EMS_IsKeyBusy()`, for debounce in progress, stable press or pending tap. Call it inside the existing protected section. Keep the K1-only timeout guard separate from the both-keys release check. |
| A reader must follow a label pointer to discover whether a step expects YES or NO. | Group the four existing confirmation cases in one switch section. Handle the sound prompt first, accept exactly one tap, then record and print one answer. Keep the four prompt choices explicit. |
| The report request is recognized again after the switch. | Call `EMS_PrintTestResults()` directly in the K2 double-tap case. Use the same print-success and failure handling as every other prompt. |
| Test completion and report printing are easy to confuse. | Rename the private `EMS_PRINT_RESULTS` state to `EMS_WAIT_FINAL_PRINT`. That step waits for the printer to finish before showing the verdict. Update test references at the same time. |

Keep the existing 15 states. An action and the operator's answer occur at different times. Combining them would require another way to remember which input is expected. Add no new states, global flags, timers, task loops or dispatch tables. The single proposed predicate owns no state.

## 3. One foreground pass

1. **Handle shutdown and faults first.** Run this check even if the printer is busy, the buzzer is active or the test has ended.
2. **Check readiness.** Return while disabled, printing, sounding or finished. The welcome prompt also requires paper and both keys released.
3. **Read inputs once.** Save the interrupt mask, capture and clear both events, update release gating and copy elapsed time. Restore the previous mask before formatting text or operating hardware. Recheck shutdown before acting.
4. **Run one case.** Accept only the expected event. If it is missing, return to the printer loop. Starting a beep immediately enters its existing confirmation state with input blocked until sound ends.
5. **Publish the prompt.** Advance a print-dependent step only after the printer accepts the job. On rejection, disable input, switch LEDs off, mark failure and return cancellation.

The caller uses `1U` to stop or skip current printer work and `0U` to continue normal servicing. Test PASS and FAIL are recorded separately.

## 4. Operator sequence

| Step | Operator action | Firmware response |
|---|---|---|
| Start | Release both keys with paper present | Print the welcome and K1 prompt. |
| 1. K1 | Tap K1 within 3 seconds | Record PASS and request K2. |
| 2. K2 | Tap K2 within 3 seconds | Record PASS and request the LED test. |
| 3. LEDs on | Tap K1, then answer the printed question | Switch all LEDs on and record the answer. |
| 4. LEDs off | Tap K2, then answer | Switch all LEDs off and record the answer. |
| 5. Short beeps | Tap K1, listen, then answer | Play three short beeps and print the question after sound ends. |
| 6. Long beep | Tap K2, listen, then answer | Play one long beep and print the question after sound ends. |
| Report | Double-tap K2 | Print all six results. After printing finishes, show steady status for PASS or toggle status every 500 ms for FAIL. |

**Confirmation rule.** K1 means YES and K2 means NO. A NO records failure and continues. Simultaneous presses require release before another answer. A K1 or K2 test timeout prints the timeout message and ends in failure without requesting a full report.

**Timing rule.** Keep the 3,000 ms response window, 300 ms double-tap decision time and 3,500 ms timeout distinct. Preserve timely events when foreground processing is delayed. Waiting for release after a simultaneous press must never restart the deadline.

## 5. Power and fault behavior

**Power ON.** Keep startup in `Handler_main()`. It checks K1 and waits for release before EMS begins. The observed startup delay has no confirmed 3-second timer in this path. The 3-second constant below applies to shutdown. Startup feedback remains an open product decision. This proposal adds no beep or LED sequence.

**Power OFF.** Continue sampling K1 even while normal answers are blocked. At 3,000 ms the tick sets `s_powerOffRequested_flag`. The foreground latches shutdown, blocks answers, silences the buzzer, turns off LEDs, stops the printer if needed and calls `Power_off()` once. Keep the request and latch separate because the foreground can run again if the power call returns.

**Recoverable faults.** Missing paper at initial startup delays the welcome. Paper removal during a session or low battery without USB stops the session. Keep outputs off and discard stale answers. Restart only after the fault clears, both keys stay released for 20 ms and the printer is idle. A shutdown request takes priority throughout recovery.

## 6. Verification before flashing

1. Run the existing [host tests](../tests/ems_v1_test.c) before and after each change. Compare the printed text and timing boundaries.
2. Build the guided SR588 target in Keil. Check warnings and confirm the tick and foreground calls in the linker map.
3. On the board, complete a passing session, a NO answer and a button timeout. Verify the final indication waits for the last print.
4. Check K1 shutdown during printing and sound. Check paper removal and recovery with a key held. Confirm startup behavior matches the working firmware.
