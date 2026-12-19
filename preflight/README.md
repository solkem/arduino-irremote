# SolKem Robotics – IR Remote: pre-submission verification kit
Version under test: 0.1.0. Project lead and maintainer: Solomon Kembo.

## Result of local testing
The verification exercises the current source and builder-entry reference; it is **not** a native mBlock test or physical certification. No Makeblock submission was performed. The test source does not modify the main extension.

| Layer | Requirement | Current result |
|---|---|---|
| NEC frame decoding | 65,536 raw address pairs × 256 commands | 16,777,216 accepted, normalized address and exact command checked |
| Command inverse check | All 256 × 256 possibilities | 256 valid accepted; 65,280 invalid rejected |
| Timing acceptance boundaries | 64 combinations of lower/upper configured thresholds for leader, gap, mark, zero, one, stop | Pass |
| Per-edge timing variation | 100,000 seeded randomized timing frames | Pass |
| Fault recovery | Invalid/truncated mark at each of 32 bit positions, then good frame | Pass |
| Held-button short repeat | 100,000 repeats | Pass |
| Receiver state | Check, filter, map, invalid pin, stale event, timestamp wrap | Pass against mock Arduino API |
| Builder reference | All eight templates, 49 parameter combinations | Host compile pass; actual mBlock transpiler untested |
| DFRobot documented default commands | 21 keys, 441 predicate comparisons | Mock pass; actual remote revision unverified |
| Real Uno target | AVR compile, flash/SRAM, toolchain compatibility | Pending; AVR toolchain not installed here |
| Real firmware timing | Edge interrupt behavior, timer coexistence | Pending |
| Native mBlock package | Actual block palette, code generation, import, upload | Pending; source-only ZIP is not .mext |
| Managed Chromebook | Web test environment and independent upload/reopen | Pending |

The NEC standard-address encoding is normalized when the first two bytes are complements; extended addresses with the same byte pattern cannot be distinguished by this decoder. The library ignores NEC short-repeat frames, but a handset that repeats full frames can yield multiple events. A 300 ms stale-event rule discards old presses and the newest pending event replaces earlier ones.

## Reproduce
From the repository root. On Mac/Linux or a suitable C++ environment with g++ and Python 3.9+:
```sh
bash preflight/run_preflight.sh
```
Run the suite after every code or block change. Checksums in source-sha256.txt identify tested inputs. The generated-code harness approximates the documented template substitution, NOT the actual vendor transpiler.

## Release gates – no support ticket required
1. **Arduino IDE on Windows**: Open each independent LED_Remote and Remote_Diagnostics example (the header is already beside the sketch), select Arduino Uno, click Verify. Save compiler output incl. program/ RAM usage. The CLI equivalent with installed AVR board core: `arduino-cli compile -b arduino:avr:uno examples/LED_Remote`. Repeat for Remote_Diagnostics. Do not conflate host mock compilation with AVR compilation.
2. **Optional simulation**: Use a Wokwi Uno project, add IR receiver and LED with 220Ω series resistor; connect DAT D2, GND GND, VCC 5V (for Wokwi simulated receiver), LED D6 through resistor. Paste LED_Remote.ino into sketch.ino and add the included SolKemIR.h as a separate header tab. Click simulated receiver during run, send standard NEC address 0, command 16 (on), command 12 (off); send arbitrary values and extended addresses. Wokwi allows arbitrary NEC address/command inputs, unlike relying on its simulated remote's label mapping. Not executed in this report.
3. **Physical bench**: Verify receiver pinout before power, keep existing working wiring. Use Arduino IDE diagnostic sketch, serial monitor 9600 baud, record actual command/address for all 21 keys. Test 3 separate remotes if available. Compare against default map, use teacher map overrides or update profile if mismatched. Then upload LED example and do 50 alternating 1/0 presses, 20 other presses, hold both keys, idle 5 min, power-cycle 5 times. Test D2 and D3 with matching wiring, at 15cm, 1m and 2m, indirect angles, typical classroom lighting. Record pass/fail and any missed/unexpected events; measure timing empirically. Do not expect simultaneous same-address remotes to be distinguishable. Test a single state change per individual press; short-repeat expected suppressed. Do not attach an unverified receiver or motors directly to Uno I/O.
4. **Peripheral regression**: Add one output at a time (active buzzer then passive tone, servo using suitable power and common ground), check compile and button response while each is running. Watch for timer conflicts and missed events. No direct Uno electrical connection to LEGO hub; use independent safe optical signaling later.
5. **Native builder**: Sign into your personal account at https://ext.mblock.cc/, create Default Arduino template, download blank .mext so its exact format can be inspected, or manually enter supplied builder configuration using setup instructions. Export native .mext, drag into desktop mBlock Windows client, restart. Use Upload mode; confirm all eight blocks appear, dropdowns correct, generated C++ header and arguments resolve. Verify sample logic incl. two independent if blocks in one loop. Save/reopen test project.
6. **Chromebook staging**: Makeblock documents a web test environment for testing an extension after its test publication. Use the Builder's preview/test workflow and associated test account, without requesting production catalog approval until ready. Confirm current visibility before any submission. A standard desktop .mext import is not documented for ordinary mBlock web. Check genuine upload on two managed Chromebooks, USB recognized, no share-to-Android conflict, project save/reopen. Do not change organization-wide policies merely for this test.
7. **Release gate**: No known compile/runtime failures; documented results for hardware and web test; clear supported pins and protocol, mapping validated, no unexpected activations during defined bench tests, limitations documented, personal account and MIT license recorded. Only then submit to catalog for Makeblock review; approval is a vendor decision.

## References
- Arduino CLI compile: https://docs.arduino.cc/arduino-cli/commands-reference/arduino-cli_compile
- Wokwi NEC simulated receiver: https://docs.wokwi.com/parts/wokwi-ir-receiver
- Makeblock extension debugging: https://support.makeblock.com/hc/en-us/articles/15233003023383-Debugging
- DFRobot remote reference: https://wiki.dfrobot.com/dfr0107
