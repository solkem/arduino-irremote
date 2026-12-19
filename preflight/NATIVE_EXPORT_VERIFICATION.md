# Native mBlock export verification — v0.1.0

Maintainer: Solomon Kembo (@solkem)

The first complete native package was exported by Makeblock Extension Builder and inspected on 2026-12-19.

## Package identity

- Extension ID: `ext_c2a47d16`
- Display name: SolKem - IR Remote
- Version: 0.1.0
- Target: Arduino Uno (`arduino_uno`) only
- Platforms declared: mBlock PC and Web; intended for Upload mode only
- Native file: `ext_c2a47d16 (1).mext`
- SHA-256: `b8286cd820f25ada3675e603ab747192a92afb7b0d0716017dd8fe7ca90972f1`
- Embedded `src/SolKemIR.h` SHA-256: `3bc4128cc4f569789a21085938c57d32298a5e03bc68f88f159a3709dd6077da`

## Static inspection

| Check | Result |
| --- | --- |
| ZIP container integrity | Pass |
| Eight intended block definitions, labels, block shapes, argument defaults, menus and Arduino templates | Pass |
| Arduino source embedded in actual runtime bundle equals repository header | Pass |
| All eight code templates present in compiled JavaScript bundle | Pass |
| JavaScript bundle syntax (`node --check`) | Pass |
| Uno-only target, version and repository link | Pass |
| Desktop import and block rendering | Pending |
| Actual mBlock code generation, AVR compilation and upload | Pending |
| DFRobot remote and LED on physical board | Pending |
| Managed Chromebook browser compatibility | Pending |

The native export uses one combined category and namespaced builder-generated block identifiers; these are presentation differences from the two categories in the source reference. The dropdown contains all 21 intended remote buttons. The header is embedded in the runtime bundle, not a separate ZIP member. Live mode handlers are not implemented.

The original package is retained by the maintainer. This repository records its identity and checks without republishing the vendor-generated runtime, icon, or builder backup account metadata. Publish a redistributable package after confirming successful import, physical testing and the applicable redistribution terms.

## First desktop smoke test

1. Start mBlock 5 desktop and drag the native .mext file into the app.
2. Add Arduino Uno, choose Upload mode and add SolKem - IR Remote in the extension center.
3. Confirm all eight blocks are visible.
4. Use an already-tested LED circuit on D6 (with a series resistor) and a correctly identified IR receiver on D2.
5. Under the Arduino startup event: connect receiver to pin 2, set digital pin 6 LOW.
6. In forever: Check remote; if Remote button 1 pressed?, set D6 HIGH; if Remote button 0 pressed?, set D6 LOW.
7. Upload and test both buttons separately. If no response, try the Remote sent a signal? block to isolate reception from mapping, then inspect numeric commands.
8. Record actual import, generated code, upload log and physical result separately.

This static review is not evidence that mBlock or the DFRobot hardware has executed the package.
