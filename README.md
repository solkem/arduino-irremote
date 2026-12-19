# SolKem Robotics – IR Remote

An independent open-source educational robotics project that makes infrared remote control approachable for young makers using Arduino Uno-compatible DFRobot kits and mBlock 5.

**Project lead and maintainer:** Solomon Kembo ([@solkem](https://github.com/solkem))  
**Version:** 0.2.0 — automatic remote candidate (native export pending).

## Why this project exists

Learners should be able to express the behavior they want in readable word blocks without needing to understand numeric IR codes or implement the infrared protocol first.

## Getting started

- [Specification](SPECIFICATION.md): scope, design and acceptance criteria.
- [Extension Builder setup](BUILDER_SETUP.md): the seven block definitions, input menus and C++ templates.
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

The host suite checks 16,777,216 valid NEC address/command combinations, invalid commands, timing, repeats, mocked receiver behavior, and 48 generated-code parameter combinations across seven block templates.

## Status

The maintainer confirmed the v0.1.0 desktop IR/LED demonstration works. This branch eliminates the manual Check remote block; see [upgrade and testing instructions](UPGRADE_V020.md). The new native package and hardware regression are pending.

- Host decoder, mocked receiver, and block-template tests: passed.
- Arduino Uno target compilation: pending verified results.
- Physical remote mapping, timing and peripheral coexistence: pending.
- v0.1.0 native mBlock .mext export: complete; static package inspection passed ([verification record](preflight/NATIVE_EXPORT_VERIFICATION.md)).
- Desktop import, actual mBlock code generation, and managed Chromebook upload: pending.
- Makeblock extension catalog: not published.

This repository contains source, builder instructions and a verification record for the native export. The installable binary is not yet publicly distributed. The documented default remote mapping must be validated on actual hardware.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Bug reports, reproducible hardware test results and contributions are welcome.

## License

[MIT License](LICENSE). Use, modify and redistribute the software, including commercially, with the copyright and license notice retained. No affiliation with Arduino, DFRobot or Makeblock is implied.
