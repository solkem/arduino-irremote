# SolKem Robotics – IR Remote
## Product and engineering specification | v0.2.0 candidate
**Project lead and maintainer:** Solomon Kembo  
**Development:** Independent educational technology project  
**Audience:** Upper elementary learners (grades 4–5) and educators  
**Target device:** DFRobot Arduino Uno-compatible ATmega328P board  
**Target environment:** mBlock 5 web (Chromebooks), Upload mode; Windows desktop for development/troubleshooting.

### 1. Purpose and teaching goals
Students should be able to connect a remote receiver, read a button and control their own circuit using ordinary language. The Arduino must run independently once uploaded. The goal is to learn inputs, outputs, events, conditional logic and hardware troubleshooting, not C++ or infrared protocol internals.

**Student story:** As a student, I can press 1 to switch on a green LED and 0 to turn it off. I can extend that idea to another light, an active buzzer, a servo, and eventually a properly designed LEGO signaling challenge.

**Teacher story:** As the instructor, I can verify a receiver, identify each button's numeric command, adjust mappings for kit revisions, and distribute one tested extension to managed Chromebooks.

### 2. Core block interface
| Block | Shape | Category | Meaning |
|---|---|---|---|
| Connect remote receiver to pin [2 ▾] | Stack | SolKem Remote | Start the receiver once, at program startup. D2 or D3 only. |
| Remote button [1 ▾] pressed? | Hexagonal Boolean | SolKem Remote | True once for a fresh matching press; unmatched conditions do not consume it. |

The automatic Boolean checks eliminate the manual Check remote block. A matching condition claims the newest fresh event exactly once. Nonmatching conditions leave it available for another condition. Use either a generic signal handler or named button handlers, not both for the same event. No manual resume, interrupts, numeric codes or protocol jargon in the core palette.

Optional **Remote Tools** category:
| Block | Shape | Purpose |
|---|---|---|
| Remote sent a signal? | Boolean | True once for any fresh unclaimed valid NEC frame. |
| Received command number | Number | Command byte 0–255; -1 when no fresh frame (can read after a condition claims it). |
| Received remote address | Number | Standard/extended address 0–65535; -1 when no fresh frame (can read after a condition claims it). |
| Set button [1 ▾] command to [16] | Stack | Teacher calibration, after Connect and before forever. |
| Listen only to remote address [0] | Stack | Optional address filter, after Connect. It cannot distinguish remotes sharing an address. |

Button dropdown: 0–9, Power, VOL+, FUNC/STOP, Previous, Play/Pause, Next, Down, VOL-, Up, EQ, ST/REPT. The menu stores stable button IDs, not wire values. Default mapping is the DFRobot DFR0107 published command table (see builder guide). The exact remote in the classroom is unmeasured. Different revisions may require mapping overrides. If two menu items share a command after calibration, the first matching predicate claims the event: teacher should ensure keys used in the lesson have unique commands.

### 3. Student example: wireless LED
With USB unplugged: connect verified IR receiver OUT/SIG to D2, VCC to the voltage in its datasheet (typically 5 V for this kit if confirmed), and GND to Arduino GND. Do not guess bare receiver pinout by package shape. Connect Arduino D6 through a 220 Ω resistor to the long leg of the LED; short leg to GND. The resistor may be on either side of the LED in series. Keep LED legs in distinct breadboard strips. Reconnect USB.

```text
when Arduino Uno starts up
  Connect remote receiver to pin (2)
  set digital pin (6) output as LOW
  forever
    if <Remote button (1) pressed?> then
      set digital pin (6) output as HIGH
    if <Remote button (0) pressed?> then
      set digital pin (6) output as LOW
```

This is schematic block text, not an importable .mblock project. Add standard Events, Control and Pin blocks in mBlock and the two core custom blocks. Upload mode; green flag not required. Tap buttons independently. Make no hardware changes from the previously working circuit.

### 4. Engineering requirements and design
- Decode demodulated active-low NEC/extended NEC IR. Target 38 kHz-compatible receiver; do not connect a raw photodiode or IR LED.
- Use the Uno external interrupts on D2/D3 (one receiver at a time). The Arduino core's micros() supplies timing; no separate timer, IRremote dependency, serial initialization, delay, dynamic allocation or busy polling in the library. Timer0 is still required for micros(); don't reconfigure it. Other code may not take over the receiver's external interrupt.
- Validate leader mark and space, data marks and spaces, 32 bits LSB-first, trailing mark, command/complement integrity. A complemented address byte is treated as standard NEC; otherwise it is an extended address. No claim to decode every remote protocol. A valid-looking unrelated NEC remote can be accepted unless filtered.
- ISR captures one latest-valid-command mailbox; auto predicates atomically inspect the mailbox; a matching predicate claims the frame, while nonmatching predicates preserve it. Numeric reporters return the newest fresh frame even after it is claimed. Legacy manual methods remain available to older Arduino sketches. No short repeat events when a button is held. Remotes that retransmit full frames when held can produce multiple events; not a universal debouncer.
- Discard events over 300 ms old when checked. If multiple frames arrive between checks, newest wins. Long waits can miss commands; core demo uses no waits. A stop button is not a safety-rated emergency stop.
- Timestamps use unsigned subtraction to tolerate micros() rollover. On invalid pins, detach/disarm receiver. Calls before initialization return no button. Begin clears event/filter and restores defaults; configure mapping after Begin. Invalid remapping inputs ignored.
- No autonomous action or network connection in the extension. Only student-controlled Pin/servo blocks actuate things. mBlock cloud compilation still relies on the vendor's service.
- One IR signal cannot identify which physical remote sent it if the addresses and command match. In a classroom, aim remotes close to receiver and use separation/physical shielding as appropriate.
- Servo and tone support are design objectives, not validated. This decoder avoids reserving Timer1/Timer2, but Servo/tone ISR latency and actual mBlock code compatibility must be tested. Use a separately suitable regulated servo supply if needed, common Arduino ground, and never power a motor directly from an I/O pin. Do not directly connect Arduino 5 V output to SPIKE hub ports. A later optical signaling exercise (LED toward SPIKE color sensor) uses no conductive interconnection and needs independent calibration.

### 5. Functional acceptance test matrix
| Test | Expected result | Status |
|---|---|---|
| Decode all 256 command bytes with valid complements | Correct numeric commands | Host pass |
| Extended address | Correct 16-bit address | Host pass |
| Short hold-repeat | No second event | Host pass |
| Bad complement and malformed mark | Rejected; next good frame decoded | Host pass |
| Timing jitter & timestamp wrap | Correct valid frame | Host pass |
| Begin/automatic multiple if predicates | Latest matching event claimed once; nonmatching preserves | Mock pass |
| Latest wins, stale expiry, remap/filter | Deterministic behavior | Mock pass |
| Compile Arduino Uno using AVR toolchain | No errors, reports memory usage | Pending |
| Builder transpilation and .mext generation | Correct include/parameter replacements | Pending |
| Chromebook web test environment upload | Device connects, compiles and executes | Pending |
| Press 1,0 alternately ten times | Correct LED state each time | Pending |
| Other number buttons; no input for 60 s | No unintended LED change | Pending |
| Hold 1; press 0 after release | Stable state and correct off | Pending |
| Distances 15 cm, 1 m, 2 m | Record observed successes | Pending |
| Test 3 different starter kits | Record address/command for each | Pending |
| LED + active buzzer, then Servo, then tone | Inputs still work; record any misses | Pending |
| Reopen saved project after sign-out | Project + extension available | Pending |
| Test two different student accounts on 2 Chromebooks | Approved extension accessible; upload works | Pending |

For a demonstration, only claim the verified LED test and whichever additional outputs pass on physical hardware. Student release gate: all relevant tests above plus approval of the participating institution (where applicable) and Makeblock availability. For motor/servo mechanisms, keep motion low-risk and supervised.

### 6. Rollout & maintenance
Teacher preview 0.1.0 → pilot version 0.1.1 if mappings/transcode change → stable 1.0.0 after approval and successful classroom testing. Keep stable ID and opcode values after publication. Export native extension and save versioned source, spec, test record and sample student projects together. Use a personal developer account controlled by the project maintainer; no student names or institutional branding in metadata. Select and document licensing before publication. Obtain applicable authorization for classroom pilots separately. Public extensions can be discoverable by other users. Confirm audience/visibility in Builder before submission. Test browser with a separate eligible test account, and then normal student accounts after approval. No assumption that .mext desktop drag/drop works in Chromebook web editor; documented web testing requires vendor test environment. Follow managed Chromebook USB configuration already proven locally; avoid changing security settings globally for the extension.

### 7. Out of scope
Live mode, non-NEC protocols, IR sending, multiple receivers, mBot hardware, direct LEGO electrical interface, unrestricted motor remote control, mobile app support, school-wide admin policy changes, automatic publication. Student-ready native packaging and actual classroom compatibility remain pending.

### 8. Technical references
- Makeblock, Default Arduino Template: https://support.makeblock.com/hc/en-us/articles/15235393507223-Example-Arduino-Create-an-LED-Extension-Using-the-Default-Arduino-Template
- Makeblock, adding source file: https://support.makeblock.com/hc/en-us/articles/15264543414935-Example-Arduino-Add-a-Third-party-Library-for-an-Arduino-Extension
- Makeblock, web/PC debugging: https://support.makeblock.com/hc/en-us/articles/15233003023383-Debugging
- Makeblock, publishing: https://support.makeblock.com/hc/en-us/articles/15235073496599-Publishing
- DFRobot IR command reference: https://wiki.dfrobot.com/dfr0107
- DFRobot starter kit IR example (different code representation): https://wiki.dfrobot.com/dfr0100/docs/21604

Project lead and maintainer: Solomon Kembo. SolKem Robotics is the proposed independent project identity for reusable educational technology. Institutional deployment, if any, is separate from project maintenance. Source code is released under the MIT License (see LICENSE).
