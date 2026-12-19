# MTX-8

A free VCV Rack 2 module by **NoiZee ToyZ**, part of **[SynTHBloK](https://github.com/NoiZeeToyZ/SynTHBloK)**.

> **To use it, install SynTHBloK.** This repo shows the module's code, pictures and history. The module itself ships
> in SynTHBloK 2.4.1, the one free plugin with all 31 NoiZee ToyZ modules, so it never shows up twice in your rack.
> In VCV Rack: **Library**, search **SynTHBloK**, **Add**. Or download it from the [SynTHBloK releases](https://github.com/NoiZeeToyZ/SynTHBloK/releases).

<img src="images/Matrix8.png" height="380" alt="MTX-8 in VCV Rack">

The groovebox that started the MTX series, now free. Eight built-in synth voices played from an 8x8 grid, with eight patterns of one to eight steps. Each voice has a morphing oscillator, resonant filter, envelope, drive and pan, with a dotted-eighth delay and space on the mix. RANDOM writes in-key grooves on all eight patterns, KEY and SCALE keep it in tune, and its own tempo means it plays with nothing patched. Play it from the screen or a Maschine JAM; stereo out and a trigger out per track.

## In this repo

Module: **MTX-8**. Code as in SynTHBloK 2.4.1:

- [`src/AnalogVoice.hpp`](src/AnalogVoice.hpp)
- [`src/BoldFont.hpp`](src/BoldFont.hpp)
- [`src/Echo_dsp.hpp`](src/Echo_dsp.hpp)
- [`src/FxEditScreen.hpp`](src/FxEditScreen.hpp)
- [`src/FxTypes.hpp`](src/FxTypes.hpp)
- [`src/GridController.hpp`](src/GridController.hpp)
- [`src/GridPort.hpp`](src/GridPort.hpp)
- [`src/GridProfiles.hpp`](src/GridProfiles.hpp)
- [`src/JackLed.hpp`](src/JackLed.hpp)
- [`src/JackRings.hpp`](src/JackRings.hpp)
- [`src/JamOwner.hpp`](src/JamOwner.hpp)
- [`src/KnobMemo.hpp`](src/KnobMemo.hpp)
- [`src/KnobTicks.hpp`](src/KnobTicks.hpp)
- [`src/Matrix8_dsp.hpp`](src/Matrix8_dsp.hpp)
- [`src/Matrix8_seq.hpp`](src/Matrix8_seq.hpp)
- [`src/Matrix8_ui.hpp`](src/Matrix8_ui.hpp)
- [`src/NztGrayKnob.hpp`](src/NztGrayKnob.hpp)
- [`src/NztTitleFont.hpp`](src/NztTitleFont.hpp)
- [`src/OledUi.hpp`](src/OledUi.hpp)
- [`src/PolishTheme.hpp`](src/PolishTheme.hpp)
- [`src/SharedSlot.hpp`](src/SharedSlot.hpp)
- [`src/SongLink.hpp`](src/SongLink.hpp)
- [`src/SongPlay.hpp`](src/SongPlay.hpp)
- [`src/SynTHBloKMatrix8.cpp`](src/SynTHBloKMatrix8.cpp)
- [`src/TempoLink.hpp`](src/TempoLink.hpp)
- [`src/UserHold.hpp`](src/UserHold.hpp)
- [`src/plugin.hpp`](src/plugin.hpp)

To build it, build the whole plugin: [NoiZeeToyZ/SynTHBloK](https://github.com/NoiZeeToyZ/SynTHBloK) (`make`, `make dist`, `make install`).

## History

- [This repo's history](https://github.com/NoiZeeToyZ/SynTHBloK-MTX8/commits): from when MTX-8 was its own plugin, then these updates from SynTHBloK
- [Every change to `src/SynTHBloKMatrix8.cpp` in SynTHBloK](https://github.com/NoiZeeToyZ/SynTHBloK/commits/master/src/SynTHBloKMatrix8.cpp)
- [All SynTHBloK releases](https://github.com/NoiZeeToyZ/SynTHBloK/releases)

## Licence

GPL-3.0-or-later (see `LICENSE.txt`). The SynTHBloK and NoiZee ToyZ names and logos are not covered by the licence.

[NoiZee ToyZ on GitHub](https://github.com/NoiZeeToyZ) · [noizeetoyz.liquidnick.com](https://noizeetoyz.liquidnick.com)
