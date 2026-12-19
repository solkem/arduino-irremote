# SolKem Robotics – IR Remote

An independent open-source educational robotics project that makes infrared remote control approachable for young makers using Arduino Uno-compatible DFRobot kits and mBlock 5.

**Project lead and maintainer:** Solomon Kembo ([@solkem](https://github.com/solkem))  
**Version on this branch:** 0.1.0 — developer preview.  
**Newer v0.2.0:** [automatic remote source and documentation](https://github.com/solkem/arduino-irremote/tree/v0.2.0-auto-remote) — tested in the desktop IR/LED demonstration; submitted to Makeblock for review December 19, 2026. Chromebook validation is pending.

> The seven-block guide below describes v0.2.0. The source and builder files on the main branch still implement v0.1.0, which requires the separate Check remote block inside forever. Use the linked v0.2.0 branch for the automatic version.

## Why this project exists

Learners should be able to express the behavior they want in readable word blocks without needing to understand numeric IR codes or implement the infrared protocol first.

## How the seven mBlock blocks work (v0.2.0)

The extension uses familiar word blocks rather than hexadecimal IR codes. Beginners only need the first two blocks; the other five help with troubleshooting and configuring different remotes.

| Block | What it does | When to use it |
| --- | --- | --- |
| **Connect remote receiver to pin [2]** | Starts listening to the IR receiver on Arduino digital pin 2 or 3. | Once at the start of your program. |
| **Remote button [1] pressed?** | Checks whether a new signal matches the selected remote button. Choose from 21 button labels, including 0–9. Returns true or false. | Inside an `if` block in a `forever` loop. |
| **Remote sent a signal?** | Returns true when a new, valid NEC infrared signal has arrived, even if the button is not in your mapping. | Test the receiver or start an action when any button is pressed. |
| **Received command number** | Reports the most recent valid signal's numeric command (0–255), or -1 when no recent signal is available. | Discover a button's actual code or use it in a comparison. |
| **Received remote address** | Reports the most recent valid signal's address (0–65535), or -1 when no recent signal is available. | Identify a remote's transmitted address. |
| **Listen only to remote address [0]** | Accepts only signals with the specified address. | Optional configuration after connecting the receiver. |
| **Set button [1] command to [16]** | Changes the code associated with a named button (0–255). | Optional configuration after connecting, if a compatible remote uses different codes. |

The first, sixth and seventh blocks are stack blocks (actions). The second and third are hexagonal conditions (true/false). The fourth and fifth are rounded numeric reporters (values). The 21 button choices belong to dropdown menus; they are not separate programming blocks.

### First project: switch an LED on and off

**Goal:** Press 1 to turn the LED on, and 0 to turn it off.

**Hardware:** Arduino Uno or a compatible DFRobot board, NEC-compatible 38 kHz IR remote and receiver, breadboard, LED, 220–330 Ω resistor and jumper wires.

- With the board unpowered, connect the receiver's signal to D2, ground to GND, and supply to the voltage specified for your receiver. Check its actual pinout; not all receivers have the same leg order.
- Connect D6 through a resistor to the LED's long leg (anode). Connect its short leg (cathode) to GND.
- In mBlock, select Arduino Uno, add SolKem – IR Remote v0.2.0, and choose **Upload** mode. Assemble these blocks (shown as text, not Arduino code):

```text
when Arduino Uno starts up
    Connect remote receiver to pin [2]
    set digital pin [6] output as [low]
    forever
        if <Remote button [1] pressed?> then
            set digital pin [6] output as [high]
        end
        if <Remote button [0] pressed?> then
            set digital pin [6] output as [low]
        end
    end
```

Connect the board, upload, point the remote toward the receiver, and press 1 and 0 separately. The LED stays in its last selected state. A forever loop is essential: without it, the if conditions run only once at startup.

**What's new in v0.2.0?** There is no separate `Check remote` block. The button condition checks automatically each time the program reaches it. A nonmatching button condition does not discard the signal, so the second if block can still recognize 0.

### Second project: does the remote work?

Use any button to make the LED flash once. This tests reception independently of the named button mapping.

```text
when Arduino Uno starts up
    Connect remote receiver to pin [2]
    set digital pin [6] output as [low]
    forever
        if <Remote sent a signal?> then
            set digital pin [6] output as [high]
            wait [0.1] seconds
            set digital pin [6] output as [low]
        end
    end
```

### Discover a remote's codes

Use mBlock's serial-port blocks (or the [Arduino diagnostics sketch](https://github.com/solkem/arduino-irremote/tree/v0.2.0-auto-remote/examples/Remote_Diagnostics)) to print the two reporter values. Set the serial monitor to the same baud rate as the program (for example, 9600).

```text
when Arduino Uno starts up
    Connect remote receiver to pin [2]
    configure serial port at [9600] baud
    forever
        if <Remote sent a signal?> then
            print (Received command number)
            print (Received remote address)
        end
    end
```

Serial block names above are illustrative; choose the equivalent blocks in your editor. Press buttons individually and note the values. For example, if your remote's button 1 actually sends command 69, insert `Set button [1] command to [69]` immediately after `Connect remote receiver to pin [2]`. This example number is not a measured code for your remote. The default mapping for button 1 is 16; button 0 is 12. Configure every mismatched button as needed. See the [full default button map](https://github.com/solkem/arduino-irremote/blob/v0.2.0-auto-remote/BUILDER_SETUP.md#4-key-dropdown-values-not-raw-remote-codes).

If your remote reports address 0 and you want to accept only address 0, add `Listen only to remote address [0]` after connecting. Do not filter until you know the address. Two remotes that transmit the same address cannot be distinguished by this block; an IR address is not a unique or secure device identity.

### Important behavior and troubleshooting

- The receiver accepts NEC-family signals, not every IR protocol. Verify remotes against the default map or remap measured command numbers.
- The two true/false blocks consume a matching fresh signal once. Do not put `Remote sent a signal?` before a named-button check for the same press; it will already have consumed that event. The numeric reporters can still read the recent frame after a condition consumes it.
- Short NEC hold-repeat frames are ignored; release and press again for another action. A remote that retransmits complete frames may behave differently.
- The implementation holds only the newest frame and expires it after about 300 ms. Keep the forever loop responsive; avoid long waits if you need to catch quick presses.
- Connecting again resets the mapping and address filter, so configure them after connecting and before the forever loop.
- If nothing responds, test the LED independently, verify the IR receiver wiring and pin, check the remote battery and try the any-signal test. If any-signal works but a named button does not, discover and remap its command.
- The desktop Arduino LED demonstration has been physically tested. Full button-by-button hardware coverage and Chromebook validation are still pending.

## Getting started (v0.1.0 source on main)

- [Specification](SPECIFICATION.md): scope, design and acceptance criteria.
- [Extension Builder setup](BUILDER_SETUP.md): the eight block definitions, input menus and C++ templates.
- [Builder configuration](builder_configuration.json): structured reference, **not** a native mBlock import file.
- [Arduino LED example](examples/LED_Remote/): turn an LED on or off with a remote.
- [Arduino diagnostics](examples/Remote_Diagnostics/): discover the actual remote key codes.
- [Preflight test plan](preflight/README.md): test coverage, hardware and Chromebook release gates.

The Arduino receiver and NEC decoder are in [src/SolKemIR.h](src/SolKemIR.h). Read the wiring guidance and verify the actual sensor pinout before powering the circuit.

## Run the tests

From the repository root on a system with a C++11 compiler, Bash and Python 3.9+:

```sh
bash run_tests.sh
bash preflight/run_preflight.sh
```

The host suite checks 16,777,216 valid NEC address/command combinations, invalid commands, timing, repeats, mocked receiver behavior, and 49 generated-code parameter combinations across eight block templates. The 49 combinations are test cases, not 49 separate blocks.

## Status

- Host decoder, mocked receiver, and block-template tests: passed.
- Arduino Uno target compilation: pending verified results.
- Physical remote mapping, timing and peripheral coexistence: pending.
- Native mBlock .mext export: complete; static package inspection passed ([verification record](preflight/NATIVE_EXPORT_VERIFICATION.md)).
- Desktop mBlock import and physical IR/LED demonstration: confirmed by the maintainer; managed Chromebook upload pending.
- Makeblock extension catalog: v0.2.0 submitted for review; public availability not yet confirmed.

This repository contains source, builder instructions and a verification record for the native export. The installable binary is not yet publicly distributed. The documented default remote mapping must be validated on actual hardware.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Bug reports, reproducible hardware test results and contributions are welcome.

## License

[MIT License](LICENSE). Use, modify and redistribute the software, including commercially, with the copyright and license notice retained. No affiliation with Arduino, DFRobot or Makeblock is implied.
