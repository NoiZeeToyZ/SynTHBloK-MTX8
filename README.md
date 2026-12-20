# MTX-8

A free VCV Rack 2 module by **NoiZee ToyZ**, part of **[SynTHBloK](https://github.com/NoiZeeToyZ/SynTHBloK)**.

> **To use it, install SynTHBloK.** This repo shows the module's code, pictures and history. The module itself ships
> in SynTHBloK 2.4.1, the one free plugin with all 31 NoiZee ToyZ modules, so it never shows up twice in your rack.
> In VCV Rack: **Library**, search **SynTHBloK**, **Add**. Or download it from the [SynTHBloK releases](https://github.com/NoiZeeToyZ/SynTHBloK/releases).

<img src="images/Matrix8.png" height="380" alt="MTX-8 in VCV Rack">

A groovebox with eight synth voices and a step sequencer. You can play it from a Maschine JAM or another grid, or only with the mouse.

## First patch

1. Patch **L** and **R** to your mixer.
2. Press **RUN**, then click some pads. Each row is a voice, and each column is a step.
3. Press **RAND** for new patterns and sounds in key. Press it again until you like it.

## Left side

| Control | What it does |
|---|---|
| **1** to **8** | Pick one of eight patterns |
| **RAND** | Makes new patterns in all 8 slots and new sounds. It replaces what is there. |
| Pads | Steps on and off |
| **A** to **H** | Choose what the eight strips change |
| Strips | One per voice |
| **LOOP** arrows | Make the pattern shorter or longer, 1 to 8 steps. You can also click the bar. |

| Bank | The strips set |
|---|---|
| **A** | Pitch |
| **B** | Cutoff |
| **C** | Resonance |
| **D** | Decay |
| **E** | Wave |
| **F** | Level |
| **G** | Pan |
| **H** | Drive |

## The screen

Click or scroll on the **BPM**, **KEY** or **SCALE** to change it. The voices stay in that key. Click the MIDI IN and MIDI OUT names to choose your controller's ports.

## Knobs

| Knob | What it does |
|---|---|
| **CUTOFF**, **RES** | A second filter for all the voices |
| **ENV** | How far the envelope moves it |
| **MODE** | Low-pass, band-pass, high-pass |
| **ATK**, **DEC**, **SUS**, **REL** | The envelope |
| **DELAY** | Ping-pong delay, dotted 1/8 |
| **SPACE** | Reverb |
| **MASTER** | Volume |

## Keys

| Key | What it does |
|---|---|
| **RUN**, **RESET** | Start and stop, and back to step 1 |
| **CLEAR** | Empties the current pattern |
| **±5V** | The strip jacks send -5 to +5 V, in place of 0 to 10 V |
| **LEARN** | Finds which page your JAM is on. Press it, then press the JAM's top-left pad. |

## Jacks

| Jack | What it does |
|---|---|
| Right of the pads | A trigger for each voice |
| Under the pads | The eight strips as CV |
| **RUN** | A trigger starts or stops |
| **RST** | Back to step 1 |
| **CLK** | 1/16 clock. With no cable, it uses its own tempo. |
| **KNOB** | The MASTER knob as CV |
| **L**, **R** | Audio out |

## Maschine JAM

| On the JAM | What it does |
|---|---|
| Pads, strips, buttons 1 to 8 and A to H | The same as on the panel |
| Knob | Volume, delay or reverb, depending on the knob's page |
| PLAY, CLEAR, REC | RUN, CLEAR, LEARN |
| SONG | RAND |
| DUPLICATE | Copies the pattern to the next slot and goes there |
| TEMPO | RESET |
| GRID | ±5V |
| Arrow keys | Up and down: length. Left and right: strip bank. |
| Hold MUTE or SOLO, then a pad | Mutes or solos that voice |

Right-click, **Controller**, to pick another grid.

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
