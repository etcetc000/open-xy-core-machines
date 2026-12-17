# Patterns on MIDI CC

A MIDI control change selects a pattern on a track, so any controller that can
send a CC can call any pattern that exists.

| Message | Result |
| --- | --- |
| CC 108, value 5 | Pattern 5 on track 1 |
| CC 123, value 1 | Pattern 1 on track 16 |
| CC 110, value 9 on a track with 3 patterns | Ignored: pattern 9 does not exist |

The channel does not matter. Value 0 does nothing. A pattern that is already
playing is not re-triggered. The XY does nothing else with CC 108 to 123, so a
launch changes no other setting.

The feature is a build capability in the SDK (`sdk/platform/opxy-1.2.1/pattern_cc.cpp`).
This folder only opts a build into it, as `aux_brain` does.

A launch writes the current scene's pattern choice, the same thing changing a
scene's patterns on the XY does.
