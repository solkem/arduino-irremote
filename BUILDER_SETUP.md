# Extension Builder implementation guide
**Project lead and maintainer:** Solomon Kembo.

## Upgrade the working 0.1.0 native extension
Back up the existing .mext and save student projects separately. In the existing Builder project, replace its embedded header with the new src/SolKemIR.h, change the version to 0.2.0, delete the Check remote block, and update the four existing reporter templates below (keep their existing native IDs). Save and export another .mext. Projects containing Check remote must remove that block before upgrading. Do not mix old and new block templates. Test desktop before publishing.

## 1. Establish a native project
1. Open https://ext.mblock.cc/ and sign into your personal adult developer mBlock account.
2. My Plugin → My Extension → Add extension → Default Arduino template. If template settings are hidden, use its Advanced configuration; Universal template with Arduino C is a fallback.
3. Name: SolKem Robotics - IR Remote. ID (if editable): solkem_robotics_ir. Version: 0.2.0 or the displayed equivalent. Device: arduino_uno (Arduino Uno), supported platform: PC and Web, Upload mode only; do not advertise Live. English.
4. In Add source file (default template) or Transcode settings / Source file, upload the supplied SolKemIR.h. The documented builder typically exposes it as src/SolKemIR.h. Verify that exact displayed path.
5. Add category SolKem Remote (green #348A62); then an optional Remote Tools category (#537A82).
6. Clear the auto-generated placeholder block or repurpose it as the Connect block. Do not add a device replacement.

## 2. Core block configurations
Add each block with its exact opcode, content and shape. For parameter slots type space + @ in Builder, set the named parameter, and choose dropdown/number as listed. Square brackets below denote slots; do not type brackets as literal text. For every block, use Upload transcode and add the header in the include field as the quoted path `"src/SolKemIR.h"`. If the version exposes only a full preprocessor/library field rather than an include filename entry, use `#include "src/SolKemIR.h"` there. Check the generated code panel to confirm a valid include. No additional declaration, setup, _loop, onRun or library source required. The command block itself must execute initialization, not hidden setup. 
Transcode code snippets below use the documented default-template parameter substitution pattern with exact case. If Universal template asks for JS expressions, its equivalent is `/*{{this.PIN}}*/` (similarly KEY/COMMAND/ADDRESS). Check generated C++ before uploading; neither form can be validated in this environment.

### Block 1
- Opcode: solkem_begin
- Shape: Stack/command
- Content: Connect remote receiver to pin [PIN]
- PIN: dropdown, default 2, options display and stored value 2 and 3.
- Code:
```cpp
solkem::Receiver::begin(/*{PIN}*/);
```

### Block 2
- Opcode: solkem_pressed
- Shape: Boolean (hexagonal)
- Content: Remote button [KEY] pressed?
- KEY: dropdown, default value 1, menu below.
- Code is an expression, not a statement; **no semicolon**:
```cpp
solkem::Receiver::autoPressed(/*{KEY}*/)
```

## 3. Optional teacher blocks
For all use same include/source path and Upload support. These can wait until the two core blocks compile.
| Opcode | Content | Shape | Parameters | Upload code |
|---|---|---|---|---|
| solkem_received | Remote sent a signal? | Boolean | none | solkem::Receiver::autoReceived() |
| solkem_command | Received command number | Numeric reporter | none | solkem::Receiver::autoCommand() |
| solkem_address | Received remote address | Numeric reporter | none | solkem::Receiver::autoAddress() |
| solkem_remap | Set button [KEY] command to [COMMAND] | Stack | KEY menu; COMMAND numeric default 16 | solkem::Receiver::mapButton(/*{KEY}*/, /*{COMMAND}*/); |
| solkem_filter | Listen only to remote address [ADDRESS] | Stack | ADDRESS numeric default 0 | solkem::Receiver::filterAddress(/*{ADDRESS}*/); |

## 4. KEY dropdown values (not raw remote codes)
The third column is the library's initial mapping from DFRobot's published DFR0107 table. Do not put the third column in the dropdown values. Use column 1 labels and column 2 IDs. Verify physical kit codes before classroom deployment.

| Display | Stored ID | Default command |
|---|---:|---:|
| 0 | 0 | 12 |
| 1 | 1 | 16 |
| 2 | 2 | 17 |
| 3 | 3 | 18 |
| 4 | 4 | 20 |
| 5 | 5 | 21 |
| 6 | 6 | 22 |
| 7 | 7 | 24 |
| 8 | 8 | 25 |
| 9 | 9 | 26 |
| Power | 10 | 0 |
| VOL+ | 11 | 1 |
| FUNC/STOP | 12 | 2 |
| Previous | 13 | 4 |
| Play/Pause | 14 | 5 |
| Next | 15 | 6 |
| Down | 16 | 8 |
| VOL- | 17 | 9 |
| Up | 18 | 10 |
| EQ | 19 | 13 |
| ST/REPT | 20 | 14 |

## 5. Testing in the actual editor
Save configuration. Preview. Export/download the native .mext from Builder (save it as the versioned package); try desktop mBlock on Windows by dragging the .mext into the app and restarting per Makeblock docs. Add Arduino Uno and extension, remove previous competing IR extensions from the test project. Create the LED example from SPECIFICATION.md in Upload mode. Inspect generated Arduino code before uploading: header resolves, receiver begin(2) appears once, no manual check is present, autoPressed(1) and autoPressed(0) appear in the respective if tests. Upload and test. If compilation fails, scroll to first compiler error; record full message rather than only generic command failure. Do not change USB/wiring for a compile error.

For the Chromebook, Makeblock documents testing through its web test environment after publishing a test extension and signing in with the associated test account. Follow the current Builder preview/test/publish workflow; verify visibility before submitting. Local .mext drag/drop is documented for desktop, not normal web. Public availability requires vendor approval. If the test environment is not available to participating accounts, ask Makeblock support about preview/private sharing. Institutional device policies and permissions are separate deployment matters.

## 6. Calibrate the actual kit if LED test doesn't work
First test any valid signal: add optional Remote sent a signal? and pulse LED if true. If that works but named keys fail, add Received command number and use serial-port printing blocks available in Upload mode; configure the serial baud to match the monitor (e.g. 9600). Or use the included independent Remote_Diagnostics sketch on Windows Arduino IDE with SolKemIR.h copied beside it. Press each button separately and record the command and address. If needed, use teacher Set button command to blocks after Connect, before forever. For instance, if your measured button 1 is command 69, set button 1 command to 69; this is an illustrative value, not a measured result. Save template, verify no duplicate command for active lesson keys, and repeat the LED test. If no full frame is recognized, confirm the working extension still detects signals, inspect the protocol/timings or raw code and return them for decoder investigation.

## 7. Deployment
After passing hardware pilot, submit the extension in Publish Service → Extension Management → Publish new extension (review user-visible visibility, metadata, maintainer approval and license choice). Following approval, ask a test student to open https://ide.mblock.cc/, add Arduino Uno, + Extension, search exact name, add, upload. Save as .mblock and confirm it can reopen under another authorized student account with the extension available. Keep project file plus exported native .mext under version control or personal project storage or approved repository. No student text programming.
