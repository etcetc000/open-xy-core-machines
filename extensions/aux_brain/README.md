# Brain on aux tracks

A settings extension: only `extension.json`, declaring the SDK's `aux_brain`
capability. It links no code of its own.

With it, the Brain transposes and snaps notes on the MIDI and CV aux tracks the
way it does on instrument tracks 1-8: sequenced steps, the keys and MIDI in, at
each note's start. A note keeps its pitch while held when the chord changes, as
stock's MIDI instrument does on tracks 1-8, and its release always matches the
pitch it started with. Step-edit auditions on those tracks follow the Brain too.

Select it in the builder's Extensions step, or build it into firmware beside your
machines:

```sh
python ../open-xy/sdk.py build --machine <folder> ... --extension extensions/aux_brain --stock-os <stock os.ldr> --out <dir>
```

`aux_brain` is a build capability, so `sdk.py settings apply` can't add it to an
existing image.

Needs the SDK's `aux_brain` capability.
