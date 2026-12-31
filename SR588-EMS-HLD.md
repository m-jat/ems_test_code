# SR588 guided EMS V1.0 — High-level design

**Objective** — Guide a factory operator through six checks using printed instructions and two keys. Print a traceable board verdict with the chip ID. Only six passes earn **PASSED**. The operator judges light and sound. The firmware detects key events, drives outputs, records answers and prints the result.

**Baseline** — Local branch `simplifying_implementation`, HEAD `86b6495`, including the working changes in [EMS](ems_test_code/ems_test_code.c) and [host tests](tests/ems_v1_test.c). This describes the current source. The [original objective](SR588-EMS-Flow.md#12-proposed-guided-test) and [implementation plan](docs/superpowers/plans/2026-12-29-sr588-ems-v1.md) establish intent. Section 10 lists differences.

[Flow](#1-session-flow) · [Scope](#2-build-and-scope) · [Boot](#3-boot-and-ownership) · [Timeout](#4-button-deadlines) · [Observations](#5-led-and-buzzer-checks) · [Report](#6-report-and-verdict) · [Printing](#7-print-contract) · [Recovery](#8-interruptions-and-recovery) · [Shutdown](#9-power-off) · [Verification](#10-design-review)

## 1. Session flow

**K1 is Power. K2 is Feed.** Read the next printed instruction before pressing either key. A missed button deadline ends testing. A NO during an observation records one failure and continues. Holding K1 for 3 seconds after EMS starts cancels the session.

```mermaid
flowchart TD
    B([Power on and release K1]) --> I["Initialize EMS<br/>Wait for paper, idle printer and released keys"]
    I --> W["Print welcome and K1 prompt<br/>Include version and chip ID"]
    W --> K1{"1 · K1 single tap<br/>within 3 s?"}
    K1 -->|Yes| P["Record K1 PASS<br/>Print K2 instruction"]
    P --> K2{"2 · K2 single tap<br/>within a fresh 3 s?"}
    K1 -->|Timeout| T["Print failed key and FAILED<br/>Skip remaining checks and full report"]
    K2 -->|Timeout| T
    K2 -->|Yes| L["Record K2 PASS<br/>3 · LEDs ON<br/>4 · LEDs OFF"]
    L --> S["5 · Three short beeps<br/>6 · One long beep"]
    S --> R["Wait for a fresh K2 double tap<br/>Print six results and totals"]
    R --> V{"Report finished<br/>and all six PASS?"}
    V -->|Yes| G(["PASSED · Status steady"])
    V -->|Any FAIL| F(["FAILED · Status blinks"])
    T -->|Slip finished| F
    G --> H["Monitor faults while powered<br/>Hold K1 for 3 s to shut down"]
    F --> H
    classDef fail fill:#fff1eb,stroke:#b94820,color:#792609
    classDef pass fill:#dbf6e9,stroke:#147451,color:#084b35
    class T,F fail
    class G pass
```

The diagram assumes successful printing. **Sections 7–9 apply throughout**, including during a report and after a verdict. Printed stage numbers group the six results into button, LED and buzzer tests. Printed stage 4 requests the report and adds no result.

| Situation | What the operator sees | What gets skipped |
|---|---|---|
| No valid K1 tap | `BUTTON TEST - K1 TIMEOUT` and `RESULT : FAILED` | K2, both LED checks, both sound checks and the full report |
| K1 passed, no valid K2 tap | `BUTTON TEST - K2 TIMEOUT` and `RESULT : FAILED` | Both LED checks, both sound checks and the full report |
| NO on any observation | That check prints FAIL and the next prompt follows | No remaining checks are skipped. No retry or second confirmation |
| Silence after the two button checks | Current prompt stays in effect indefinitely | No automatic answer, timeout failure or automatic report |
| K1 held for 3 s | Outputs stop and firmware requests power off | All unfinished work, including pending printing. No new verdict |
| Paper lost mid-session or low battery without USB | Outputs stop. Recovery starts a new welcome | Interrupted job and prior session results are discarded |

## 2. Build and scope

```mermaid
flowchart TD
    A{"EMS_TEST_CODE_ENABLE?"}
    A -->|0| L{"EMS_VENDOR_CODE?"}
    L -->|0| P["Ordinary printer build<br/>Normal feed per Actual_Code"]
    L -->|1| V["Legacy vendor path<br/>Startup stimulus and test points"]
    A -->|1| B{"EMS_VENDOR_CODE?"}
    B -->|1| E["Compile error<br/>Conflicting EMS modes"]
    B -->|0 · current| C["PSF20_EMS_TEST_CODE_V1_0<br/>VALIDATION_CODE = 0"]
    C --> G["Guided EMS<br/>Only internal prompt and report jobs"]
    classDef selected fill:#dcf3ff,stroke:#23659c,color:#103f65
    class C,G selected
```

[Build switches](Code/macros.h#L7) currently select guided EMS. `ACTUAL_Implementation` remains 1, but the guided RAM service replaces normal idle handling. Legacy builds set `VALIDATION_CODE` to 1.

| Area | Keep in guided V1.0 | Skip in guided V1.0 |
|---|---|---|
| Power and sensors | Supply and charge detection, voltage, paper, temperature sampling and watchdog | Production key shutdown timing, charge animations and warning tones |
| Operator I/O | K1, K2, power LED, charge LEDs 1–3, BT LED, status LED and buzzer | Startup beeps, vendor stimulus, ordinary feed, boot dump and legacy self-test shortcuts |
| Connectivity | USB power detection, BT indicator GPIO and six-byte chip ID | BT stack startup, USB data service, serial print callbacks, external jobs, RFID startup and connectivity tests |
| Printer | RAM queue, internal text, font, motor, thermal head, timing and drive circuitry | External command dispatch, barcode, QR, standalone print-quality score |
| Measurements and records | Six volatile results, physical receipt and status indication | TP1/TP2 prompts, dedicated test-point drive, measurement verdicts and persistent session log |

## 3. Boot and ownership

```mermaid
flowchart TD
    M["main · Set clock and callbacks<br/>System and GPIO init, read chip ID"] --> A["Enable interrupts, print timers and service<br/>Start 1 ms tick, motor and SPI"]
    A --> B["ADC setup enables GPIO32<br/>Then initialize print-head SPI"]
    B --> K{"Handler_main<br/>K1 still down?"}
    K -->|No| O["Call Power_off"]
    O -->|Supply removed| X([Off])
    O -->|Still executing| Q
    K -->|Yes| Q["Silence buzzer and sample voltage<br/>Feed watchdog until K1 release"]
    Q --> P["Set running power flag<br/>Prepare printer, sensors and RAM"]
    P --> I["EMS_Init · Reset keys, timers and faults<br/>Six NOT_TESTED results, outputs OFF"]
    I --> W{"Paper present, both keys clear<br/>and printer idle?"}
    W -->|No| D["Service sensors and watchdog<br/>No response timer"] --> W
    W -->|Yes| Y["Queue welcome and K1 prompt"]
    Y --> Z([Wait for print completion])
```

The startup press is consumed before `EMS_Init()`. Holding it during the boot loop only prolongs that wait. After initialization, the K1 abort works even while waiting for the first paper. A low battery without USB can interrupt this wait.

```mermaid
flowchart LR
    T["Timer 0 · 1 ms<br/>SysTickProFun"] --> K["EMS_Tick1ms<br/>Sample keys and time sound<br/>Toggle failure LED"]
    K -->|Events and abort flag| F["EMS_RunTestSequence<br/>Faults first, then state transitions"]
    S["Foreground service<br/>RAM idle, wake and line waits"] --> F
    F -->|Commands| IO["Six LEDs and buzzer"]
    F -->|Validated text| R["Shared receive_bufer"]
    R --> P["RAM reader and parser<br/>Motor, line and strobe service"]
    P -->|Idle flags| F
    F -->|Cancel job| X["EMS_StopPrinter"]
```

The tick records events. The foreground consumes them under an interrupt mask and owns result changes. The existing print engine drives the hardware. Timer 1 processes motor lines, Timer 2 sends line data and the service interrupt controls strobes. The watchdog and sensor checks continue during printer waits.

Sources — [main](Source/main.c#L56), [chip ID](BSP/RD_V2_DeviceBSP.c#L89), [GPIO32](BSP/RD_V2_DeviceBSP.c#L797), [tick](Code/PrintCore.C#L1213), [power key](Code/PrintCore.C#L2195), [EMS initialization](Code/PrintCore.C#L2702).

## 4. Button deadlines

**The operator has 3 seconds to complete a debounced release.** The decision takes longer because the driver distinguishes single and double taps. Use the same logic twice, first for K1 and then for K2.

```mermaid
flowchart TD
    P["Prompt finished and printer idle<br/>Set start time once for this key"] --> E{"K1 abort requested?"}
    E -->|Yes| A([Cancel and request power off])
    E -->|No| V{"Valid single tap<br/>of expected key pending?"}
    V -->|Yes| Y["Store PASS<br/>Print next prompt"]
    V -->|No| D{"Elapsed at least 3500 ms?"}
    D -->|No| W["Keep servicing keys<br/>Do not restart timer"] --> E
    D -->|Yes| H{"K1 debouncing, pressed<br/>or tap pending?"}
    H -->|Yes| W
    H -->|No| N["Store FAIL for expected key<br/>Leave remaining slots NOT_TESTED"]
    N --> S["Print key-specific timeout and FAILED<br/>Wait for print completion"]
    S --> F([Blink status · No retry])
    classDef fail fill:#fff1eb,stroke:#b94820,color:#792609
    class N,S,F fail
```

| Elapsed from first idle service after the prompt | Firmware decision |
|---|---|
| 0 ms | Start once, even if a prior key is still clearing. Waiting for release consumes time. |
| Through 3,000 ms inclusive | Complete the expected debounced release. A raw press alone cannot pass. |
| Through 3,300 ms inclusive | Allow 300 ms for single-tap classification. Discard a newly generated expected single tap after 3,300 ms. |
| 3,500 ms or later | With no accepted tap, fail at the first eligible foreground check unless K1 is still resolving. A held K2 alone cannot delay failure. |

**Boundary examples** — A release debounced at 3,000 ms produces a single at 3,300 ms. At 3,001 ms it is late. With no input, the timeout slip is queued at about 3,500 ms plus service latency. If K1 goes down at 1,000 ms and stays down, timeout is deferred at 3,500 ms and abort wins at 4,000 ms. The hold clock runs from the press, independently of the prompt clock.

### Key recognition

```mermaid
flowchart TD
    R["Sample active-low K1 and K2 every 1 ms"] --> P{"Pressed for 20 ms?"}
    P -->|No| R
    P -->|Yes| H{"Still down at 500 ms?"}
    H -->|Yes| K{"K1 reaches 3000 ms?"}
    K -->|Yes| A([Set power-off request])
    K -->|No, released or K2| X["Ignore hold as an answer<br/>Wait for release"]
    H -->|Released earlier| D["Debounce release for 20 ms"]
    D --> T{"Second debounced press<br/>within 300 ms of release?"}
    T -->|No| S["Single tap"]
    T -->|Yes| B{"Second press also short<br/>and released stably?"}
    B -->|Yes| U["Double tap"]
    B -->|Held| K
    S --> G{"Input ready and event<br/>valid for this prompt?"}
    U --> G
    G -->|Yes| C["Consume event once"]
    G -->|No| I["Discard ordinary event"]
```

Both keys down together while ready force a release wait. Clear both keys, including pending taps and debounce activity, before rearming. Wrong keys, double taps in single-tap states and ordinary holds cannot advance the prompt. A K1 shutdown hold is monitored independently of answer acceptance.

Sources — [timings](ems_test_code/ems_test_code.c#L71), [key driver](ems_test_code/ems_test_code.c#L251), [event filtering](ems_test_code/ems_test_code.c#L315), [foreground gates](ems_test_code/ems_test_code.c#L681), [timeout tests](tests/ems_v1_test.c#L563).

## 5. LED and buzzer checks

Each row requires **two separate inputs**. The first commands the output. After the question prints, a fresh K1 means YES and a fresh K2 means NO. Neither wait has a deadline.

| Result slot | Action | Output and question |
|---|---|---|
| 3 · LED ON | Tap K1 | Turn all six LEDs on. Are all LEDs ON? |
| 4 · LED OFF | Tap K2 | Turn all six LEDs off. Are all LEDs OFF? |
| 5 · 3 Short Beeps | Tap K1 | Play three 100 ms pulses with two 100 ms gaps. Did you hear 3 short beeps? |
| 6 · Long Beep | Tap K2 | Sound continuously for 1,000 ms. Did you hear 1 long beep? |

```mermaid
flowchart TD
    A["Print action instruction once<br/>Wait for printer idle and fresh input"] --> B{"Expected single tap?"}
    B -->|No| B
    B -->|Yes| C{"Which output?"}
    C -->|LED| D["Set all six ON or OFF<br/>Keep that state until changed"]
    C -->|Buzzer| E["Disable answers during playback<br/>Tick stops sound at 500 or 1000 ms"]
    D --> Q["Print observation question<br/>Wait for idle and clear prior input"]
    E --> Q
    Q --> R{"Exactly one fresh single tap?"}
    R -->|Neither or both| R
    R -->|K1 · YES| P["Store PASS"]
    R -->|K2 · NO| F["Store FAIL"]
    P --> N["Print result and next instruction"]
    F --> N
    N --> M{"Long beep answered?"}
    M -->|No| J["Wait for next action after printing"] --> B
    M -->|Yes| Z([Wait for fresh K2 double tap])
    classDef fail fill:#fff1eb,stroke:#b94820,color:#792609
    class F fail
```

A NO on LED ON leaves the commanded LEDs on until the K2 OFF action. A NO on the long beep completes the last observation. That K2 tap cannot start the report gesture. Sound timing comes from the 1 ms tick, so foreground printing waits for silence.

Sources — [output control](ems_test_code/ems_test_code.c#L175), [buzzer timing](ems_test_code/ems_test_code.c#L359), [actions and answers](ems_test_code/ems_test_code.c#L782).

## 6. Report and verdict

```mermaid
flowchart TD
    A["Final instruction printed<br/>Clear previous inputs"] --> B["Wait indefinitely for fresh K2 taps"]
    B --> C{"Second K2 press debounced<br/>within 300 ms of first release?"}
    C -->|No or wrong event| B
    C -->|Yes| D{"Second short tap released?"}
    D -->|Hold or invalid pair| B
    D -->|Yes| E{"All six results PASS or FAIL<br/>and report accepted by queue?"}
    E -->|No| X["Disable input, clear LEDs<br/>Enter FAILED without a valid report"]
    E -->|Yes| R["Print each result, totals, verdict<br/>and EMS TEST COMPLETE"]
    R --> W["EMS_PRINT_RESULTS<br/>Wait until printer idle"]
    T["Early button timeout slip"] --> W
    W --> V{"Every slot PASS?"}
    V -->|Yes| P["EMS_TEST_PASSED<br/>Status steady ON"]
    V -->|No| F["EMS_TEST_FAILED<br/>Toggle status every 500 ms"]
    X --> F
    F --> H["Ignore ordinary taps<br/>No reprint or automatic power off"]
    P --> H
    classDef fail fill:#fff1eb,stroke:#b94820,color:#792609
    class F,X fail
    classDef pass fill:#dbf6e9,stroke:#147451,color:#084b35
    class P pass
```

- **Pair timing** starts at the first debounced release and includes a second debounced press exactly 300 ms later. Printing requires its release. An expired first tap leaves the same prompt active.
- **Identity** appears on the welcome and full report as SR588, V1.0 and the six chip ID bytes in uppercase hex, byte 5 first. The ID does not contribute to the score.
- **Score** uses K1 Button, K2 Button, LED ON, LED OFF, 3 Short Beeps and Long Beep. The full report prints passed and failed totals out of 06. Five passes and one NO still yield FAILED.
- **Evidence** requires the full report to end in `EMS TEST COMPLETE`. A timeout slip documents early failure only. A torn or interrupted report cannot establish a pass.
- **Result indication** begins after normal print completion. Failure toggles on the global 500 ms tick boundaries, giving a 1 s blink cycle. A formatting or enqueue failure can enter FAILED immediately without a printed explanation.

Sources — [report builder](ems_test_code/ems_test_code.c#L532), [verdict](ems_test_code/ems_test_code.c#L849), [blink](ems_test_code/ems_test_code.c#L395), [receipt tests](tests/ems_v1_test.c#L621).

## 7. Print contract

**An empty RAM queue alone does not prove the prompt has finished printing.** The same completion test protects each button timer, every answer and the final indication.

```mermaid
flowchart TD
    A["Foreground checks faults first"] --> B{"EMS enabled, printer idle,<br/>sound finished and state active?"}
    B -->|No| W["Return to printer service<br/>Keep monitoring faults"]
    B -->|Yes| C["Process one state<br/>Prepare pending prompt, slip or report"]
    C -->|No text due| W
    C -->|Text due| D{"Text valid and fits RAM?"}
    D -->|No| F["Reject job<br/>Clear LEDs and enter FAILED"]
    D -->|Yes| E{"Recheck idle and no abort<br/>under interrupt mask"}
    E -->|Rejected| F
    E -->|Accepted| G["Disarm answers, publish buffer counts<br/>Advance to next logical state"]
    G --> H["Wake print hardware if needed<br/>Read bytes, render lines and feed paper"]
    H --> I{"Queue, parser and motor<br/>all idle?"}
    I -->|No| J["Service watchdog and sensors<br/>Check for cancellation"] --> H
    I -->|Yes| K["Next foreground check may arm input,<br/>start a deadline or show verdict"]
```

| Interface | Contract |
|---|---|
| `EMS_PRINTER_IDLE()` | `Receive_count == 0`, parser position zero, status zero or `PRASE_PROCESS`, print end and stop asserted, in-printing clear |
| `EMS_PrintMessage()` | Accept nonempty printable ASCII plus CR/LF, at most 32 characters per line. Reuse the shared 16 KiB RAM buffer. Protect final publication from interrupts. |
| `PrinterCore_RAM()` | Refresh sensors and feed the watchdog. On wake, temperature level below 4 adds a 2,000 ms delay. Enable print power and allow 500 ms settling. Poll for cancellation during both waits. |
| `EMS_ReadPrintByte()` | Return success separately from the byte. A cancelled read returns zero status and the parser abandons that path. |
| `EMS_RunTestSequence()` | Zero allows ordinary printer service, including simple waits. A nonzero return tells the caller to break out of the current printer work or restart at the parser boundary. |

The firmware uses printer flags as its proxy for readability. It has no optical confirmation of the printed characters. A stuck busy flag can hold progress indefinitely. The normal response window has yet to start if the prompt never drains.

Sources — [queue and idle check](ems_test_code/ems_test_code.c#L471), [RAM service](Code/ReceiveBufferPro.c#L855), [wake delays](Code/ReceiveBufferPro.c#L1144), [byte reader](Code/ReceiveBufferPro.c#L1328), [parser waits](Code/PrintCore.C#L3154).

## 8. Interruptions and recovery

Fault handling runs **before** the busy, sound and terminal-state checks. This explains why removing paper after a verdict can start another session when paper returns.

```mermaid
flowchart TD
    A["Foreground EMS service"] --> L{"Shutdown already latched?"}
    L -->|Yes| X([Remain stopped])
    L -->|No| K{"K1 shutdown requested?"}
    K -->|Yes| O([Latch shutdown · Section 9])
    K -->|No| B{"Voltage at or below 3440<br/>and USB absent?"}
    B -->|Yes| S
    B -->|No| P{"Paper below threshold?"}
    P -->|Yes| I{"Still in INIT?"}
    I -->|Yes| W["Wait for paper<br/>No welcome or timer yet"]
    I -->|No| S["Block answers, silence buzzer<br/>Turn all LEDs off and cancel job once"]
    P -->|No| Q{"Previous fault?"}
    Q -->|No| G([Continue current state])
    Q -->|Stopped| T
    Q -->|Recovering| D
    S --> T["STOPPED · Discard session<br/>Continue checking K1 and supply"]
    T --> R{"Paper present, supply acceptable<br/>and both keys up?"}
    R -->|No| T
    R -->|Yes| C["RECOVERING · Start 20 ms interval"]
    C --> D{"Conditions still clear?"}
    D -->|No| T
    D -->|Yes| H{"20 ms elapsed<br/>and printer idle?"}
    H -->|No| D
    H -->|Yes| N["EMS_Init · Clear results and timers<br/>Start again at welcome"]
    classDef fault fill:#fff1eb,stroke:#b94820,color:#792609
    class S,T fault
```

- **Paper** is absent when `g_LPSStatus < g_PE_Standard`. During INIT alone, missing paper is a wait. After the welcome is queued, paper loss cancels even a partly printed report. Never resume its last line.
- **Cancellation** disables print interrupts and timer 3, clears pending timer interrupts and strobes, disables the motor and drive power, then resets print flags, RAM counts and parser position. The old scores become unusable. `EMS_Init()` clears them on restart.
- **Recovery** requires acceptable power, paper and released keys at foreground samples for at least 20 ms, plus printer idle before restart. A renewed fault or key press restarts the interval. The printer stop runs once per fault episode.
- **Power loss** destroys the volatile session. The next boot begins from initialization. Paper already printed remains on the roll.

Sources — [fault handler](ems_test_code/ems_test_code.c#L605), [printer stop](Code/PrintCore.C#L2161), [battery threshold](Code/LED_Status.h#L13), [recovery tests](tests/ems_v1_test.c#L739).

## 9. Power off

**A button timeout leaves the board powered.** A continuous K1 hold requests shutdown. Low battery also has a separate shutdown path in the system tick.

```mermaid
flowchart TD
    K["K1 continuously held for 3000 ms<br/>after EMS initialization"] --> U["Tick sets abort flag<br/>Suppress ordinary events"]
    U --> F["Next foreground fault check<br/>Latch shutdown, disarm input, silence outputs"]
    F --> S["Stop printer unless already stopped<br/>Call Power_off once"]
    S --> C{"Charger wake bit set<br/>in SYSCTRL_STATUS?"}
    C -->|Yes| D["Driver skips power-control write"]
    C -->|No| P["Driver requests power removal"]
    P -->|Supply removed| X([Off · Next boot starts fresh])
    P -->|Still executing| L
    D --> L["Stay latched and inactive<br/>No retry or session restart"]
    B["Low voltage with USB absent"] --> A["Foreground cancels session"]
    A --> R["If supply recovers, follow section 8"]
    B --> T["Independent 1 ms tick<br/>Increment low-voltage count"]
    T --> E{"Count reaches 11000?"}
    E -->|Yes| O["Silence outputs and call Power_off<br/>Then soft_reset if executing"]
    E -->|No| M["Continue monitoring supply"]
    O --> Z([Power loss or reset])
    classDef stop fill:#fff1eb,stroke:#b94820,color:#792609
    class L,O stop
```

The manual abort takes priority over the button timeout, including a hold that reaches 3 seconds exactly at the response boundary. The foreground performs cancellation at the next service opportunity. Releasing K1 after latching cannot restart EMS. A supply that stays on may require a reset or power cycle to start over.

The battery counter reaches 11,000 after about 11 s of continuous low samples from zero. The guided tick suppresses the production warning beep. A healthy sample without USB resets the counter. The USB-present branch bypasses counting without explicitly clearing `g_BatteryCount`. The power driver checks a charger wake bit separately from the USB detection used by EMS.

Sources — [abort request](ems_test_code/ems_test_code.c#L315), [latch](ems_test_code/ems_test_code.c#L605), [battery tick](Code/PrintCore.C#L1264), [power driver](Librarier/sdk/yc_power.c#L31).

## 10. Design review

| Original objective | Current working tree | Review decision |
|---|---|---|
| Guided mode defaults off and startup validates the image | Guided mode is enabled. Guided `VALIDATION_CODE` is 0, so the checksum comparison and mismatch blink loop are bypassed. | Confirm intended build settings before release. The [older release evidence](docs/superpowers/sr588-ems-v1-release.md) describes a different image. |
| Discard an overheated session and restart after safe recovery | Print wake includes a temperature delay and the print engine adjusts heating. `EMS_HandleFaults()` has no dedicated overtemperature cancellation condition. | Define and verify the required thermal response on the target. The 2 s delay alone does not establish recovery. |
| K1 hold powers the unit off | Software latches shutdown and requests power removal. Charger state affects the driver write. | Check actual power removal and restart behavior with USB connected and disconnected. |
| Report is readable before accepting input | Idle flags gate input and timing. The host simulates these flags. | Check final paper movement, legibility and tap timing on a board. |

### Verification coverage

All ten groups in the [host harness](tests/ems_v1_test.c#L870) passed against the reviewed working files using GCC C99 with `-Wall -Wextra -Werror`. The harness supplies fake hardware and time.

| Host groups | Evidence |
|---|---|
| `TestKeys`, `TestAbort`, `TestDoubleTap`, `TestTiming` | Debounce, holds, abort priority, double-tap boundaries and timed outputs |
| `TestSession`, `TestReceipt` | All 16 observation combinations, printed text, totals, verdict and no duplicate report |
| `TestTimeout`, `TestPrintDrain` | Both keys, 3,000 versus 3,001 ms releases, no qualifying input, held keys, timer wrap and incomplete printing |
| `TestRestart`, `TestPowerOff` | Paper interruption, charging-aware battery handling, stable recovery and one-shot shutdown requests |

**Target checks still open** — Test cold boot, absent paper, both timeout slips, all six LEDs, both audible patterns, report interruption, the actual shutdown circuit, low-battery reset and absence of external print jobs. This review did not run a Keil target build or exercise an SR588 board.
