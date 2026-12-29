# Four LFOs · Multi LFO 016

Experimental build-time extension for OP-XY OS 1.2.1. Each track with
a stock LFO page has four slots, including its original LFO. This covers the
eight instrument tracks and all eight Aux positions, including FX I and FX II.
Aux machines that own M4 retain their page unless they opt into the shared LFO.

## Controls and projects

- Open the M4 LFO page. Hold Shift and turn encoder 1 to choose
  LFO 1–4. The popup shows the selected number. Use M4 to toggle that LFO.
- On the stock LFO page, the dots at left are slots 1 through 4 from top
  to bottom. The outer ring marks the selected slot, even when off.
  Hollow dots are off. A filled dot pulses with the reported waveform.
  Amount sets peak brightness. Value dots have extra contrast near the
  waveform midpoint. Random follows the waveform even when
  short notes reduce the destination gain. A zero depth stays dim. Slots without
  live feedback show their configured depth. Tremolo uses the larger of
  the pitch and volume settings. Quick changes can fall between frames.
  The GUI keeps the latest complete set of background readings for the
  whole frame, using the same data as knob animation.
- A fresh slot copies the previous settings and starts off. Enabled slots
  keep running in the background. All enabled slots can animate knobs on
  the selected track. Offsets on the same knob add together and can cancel.
  The display samples the last reported voice and can miss fast changes.
- Aux slots use the stock Aux oscillator and destinations. A send effect
  still offers its first four effect controls. Switching slots does not add
  destinations or change a machine's routing.
- Each pattern keeps all four LFOs and the selected number. Sound link
  uses the linked sound and applies the scene's locks by LFO number.
  A new pattern inherits the scene pattern's settings even when another
  pattern supplies the linked sound.
  Full pattern copy and paste carries all four within the instrument group
  or within the Aux group. Cross-group paste keeps the destination sound.
- Hold a step and turn a control on the selected LFO. Changing slots moves
  its locks into the companion and brings the next slot's locks into the editor.
  The project holds up to 8,192 hidden control values across all tracks.
  A page change or full pattern paste that would exceed the limit leaves
  the destination unchanged.
- Synth presets and sound-only copy carry the settings for all four LFOs and
  the selected number. They keep the destination sequence and its locks.
  Loading a plain synth preset selects LFO 1 and clears the other sounds.
  If the saved selection would exceed the lock limit, the imported front
  sound goes on the current page. The two imported slots trade places
  while the destination locks keep their original LFO numbers.
  Full pattern copy includes the hidden locks.
- When a scene checkpoint controller is enabled, store, recall and one
  undo include the background slots and their locks. A checkpoint lives in RAM.
- Pattern changes send each changed track together. Each track consumes
  the row at its next audio block. Different tracks can update on different blocks.
- Keep the companion .oxy beside its .xy project. Stock stores the selected
  oscillator and its locks. The companion stores the selection, other slots
  and hidden locks. New or randomized projects clear the extra slots.

016 reads previous saves. Projects without hidden locks use the 013 format.
Hidden locks need version 5. Keep a backup of both files before downgrading.
Older firmware can ignore the whole companion if it exceeds its size limit.

## Add to a build

Use the **matching Multi LFO 016 SDK**. The manifest requests the
`multi_lfo` capability. The SDK supplies its page, audio and project hooks.
The SDK version range alone cannot guarantee those hooks are present.
This extension is built into firmware and cannot be loaded as a standalone
`.xymod` or installed through the published browser kit.

Keep this repository next to the matching SDK. From the SDK root, run

```sh
python sdk.py test --extension ../open-xy-core-machines/extensions/multi_lfo
```

Add `--extension ../open-xy-core-machines/extensions/multi_lfo` to your
native build. To include the optional CPU optimizations, add
`--extension extensions/cpu`. The matching SDK also includes a test
collection in `docs/multi-lfo-hardware.json`, which already lists Four LFOs.
Follow the matching SDK's `docs/build.md` for the pinned tools and private
stock OS. Keep stock and output outside the source folders. Use a fresh output
directory. Back up projects and samples and check recovery before installation.

## Performance and limits

The SDK saves the selected controls once per pass for all matching
background LFOs. Track-only copies leave per-note processing to stock.
When the first voice pass completes modulation, the renderer skips the
second pass unless an LFO needs the audio buffer. The renderer reads live
controls for each note. Hidden locks update the background settings on the sequencer pass.

Idle Aux tracks check for pending edits before skipping background work.
The renderer reuses table addresses and saves one original value for
consecutive writes to the same parameter within a pass. Before running
a late filter pass, it checks the current engine and filter again.

With CPU enabled, the instrument renderer uses 576 bytes of L1 for parameter
restores. The audio processor can reserve 24 KiB of the shared L2 data pool, leaving 488 KiB for
effects even with the extra slots muted. If the reservation fails, the extra
states stay in DDR. Wide L2 alone does not allocate that data. The machine
code budget is unchanged.

The audio processor saves each background reading and sends at most one
extra display packet every 32 ms. The GUI calculates the offsets. Animation
uses ordinary memory and does not reserve additional L1 or L2 space.

High polyphony with several LFOs per track
can exceed the block budget and trigger voice cuts. Check CPU margin before
adding more tracks. Verify startup, project reloads, background Duck and Element
behavior and both sends on a disposable project at low volume.

## Audible checks

1. On track 1 choose a sustained, bright stock synth patch. Hold a note or loop
   a long chord. Open M4. Set a slow, shallow pulse on an audible destination.
2. Hold Shift and turn encoder 1 clockwise. Check for **LFO 2**. A fresh slot
   copies the preceding settings and starts off. Listen for LFO 1 while 2 is
   still off. Enable 2 with M4, choose a different destination and rate.
3. Repeat for 3 and 4. For example, try filter cutoff, pitch at low depth,
   a timbre control and pan where available. Use four different rates. Cycle
   both directions, including 4 to 1. Listen for all four together. Watch the destination
   knobs with another slot selected, then toggle each slot individually.
   Only its contribution should drop and return.
4. Switch pages and immediately enable and edit the newly shown LFO. Repeat
   quickly. Note any missing modulation, doubling, clicks or loss of phase.
5. Test on tracks 2–8, including a different patch on two tracks. Change track
   selection during playback. On each Aux LFO page, test with the shown slot off and
   the other three enabled. Check FX I and FX II separately and together,
   including a stock effect and a custom effect. Check the CV shared page
   and a controller that owns M4. Confirm other pages retain their controls.
   Repeat on each instrument in the table. Start with moderate polyphony.
   Record glitches and the number of voices and tracks.
6. Make two patterns on one track. Give each a different selected slot,
   rate, destination and mute combination. Switch by hand and through scenes,
   then test sound link. Copy the whole pattern and edit the original.
   Check the copy still plays independently. Repeat on both sends.
7. Save with LFO 3 showing, reload, then restart and reload. Check the sound
   and all four slots on both patterns. Load a project saved without the
   extension and check for stale copies. Keep the .oxy file beside the song.

| Instrument | Four audible | Individual mute | Track switch | Reload | Notes |
| --- | --- | --- | --- | --- | --- |
| Stock synth | | | | | |
| Stock sampler | | | | | |
| Stock drum | | | | | |
| 2op FM | | | | | |
| Karplus | | | | | |
| Macro Osc | | | | | |
| Timestretch | | | | | |
| Aux 9-14 | | | | | |
| FX I | | | | | |
| FX II | | | | | |
