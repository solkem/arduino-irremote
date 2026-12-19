# SolKem – IR Remote 0.2.0 candidate

Maintainer: Solomon Kembo (@solkem).

## Why
The 0.1.0 native desktop extension was installed and uploaded successfully. The maintainer confirmed that adding the missing Check remote block resolved the physical test, then confirmed operation. Version 0.2.0 removes this easily forgotten step. Preserve the working 0.1.0 package before upgrading.

## New behavior
- Two core blocks: Connect receiver and Remote button pressed?; seven total.
- Each matching full frame triggers one true condition, even in a fast forever loop. A nonmatching button does not consume it. Any-signal consumes any fresh frame; do not combine generic and named checks when both must react to the same frame.
- Numeric reporters read the most recent fresh frame for up to 300 ms, including after a condition claims it. They are non-consuming and should be used inside a signal handler. A newer frame can replace that snapshot.
- Latest frame wins; short repeat frames are ignored; remotes sending full repeats can retrigger. No queue; long waits may lose presses.
- The legacy manual API remains in the header for standalone 0.1 sketches; remove the old Check block from mBlock projects before switching.
- Existing builder block IDs should be retained for the seven remaining blocks.

## Native builder edits
1. Back up the 0.1.0 export. Set version 0.2.0 and replace the header with the candidate src/SolKemIR.h.
2. Remove Check remote.
3. Change only the four templates below; retain includes and menus.
   - Remote button pressed?: `solkem::Receiver::autoPressed(/*{KEY}*/)`
   - Remote sent a signal?: `solkem::Receiver::autoReceived()`
   - Received command number: `solkem::Receiver::autoCommand()`
   - Received remote address: `solkem::Receiver::autoAddress()`
4. Save/export and import desktop, restart; create a fresh test program with no Check remote. Use the existing D2 receiver and D6 LED.
5. Test 1 on, 0 off, ten alternating taps, other buttons no effect, hold/release, any-signal test, and one action per tap. Then test Chromebook before any public catalog submission.

## Automated test record
Passed: original decoder and adapter tests; 16,777,216 valid address/command frames; 65,536 complement combinations; timing/jitter/short repeat tests; 48 generated-code combinations across seven templates; all 21 automatic button IDs, nonmatching preservation, single consumption, same-button consecutive presses, remap, address filter, diagnostic reporters, stale expiry and timestamp wrap.

Pending: actual 0.2.0 native export, mBlock-generated code, real AVR compile/upload, physical regression, Chromebook.
