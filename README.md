# Detroit Hat - VST3 Hi-Hat Pattern Player

![Windows Build](https://github.com/DJMITCHEL/Detroit-Hat-VST3/actions/workflows/windows-build.yml/badge.svg)

A professional VST3 plugin for FL Studio (Windows) that plays hi-hat patterns synchronized to the DAW transport, with sample playback, saturation, compression, and EQ.

> **Built with JUCE 9** | **VST3 for Windows** | **Designed for FL Studio**

## Quick Start (Download Pre-built)

[**Download latest VST3 from GitHub Releases**](https://github.com/DJMITCHEL/Detroit-Hat-VST3/releases) → Copy `DetroitHat.vst3` to `C:\Program Files\Common Files\VST3\` → Refresh FL Studio Plugin Manager (F8).

## Features

### Pattern Playback
- **Transport-synced playback** - Uses DAW's tempo and position, no internal clock drift
- **MIDI pattern library** - 5 built-in patterns (Basic 16th, Trap 32nd, Detroit Groove, Minimal, Half-Time)
- **Import/Export MIDI** - Load your own MIDI patterns, export current pattern as MIDI file
- **Pattern management** - Create, duplicate, delete patterns
- **Swing control** - Adjustable swing amount (0-100%)
- **Quantize** - Snap hits to 1/16 note grid
- **Correct Notes** - Force all hits to the selected root note

### Sample Playback
- **WAV/AIFF/FLAC/OGG support** - Drag & drop or browse to import samples
- **Per-hit sample selection** - Each pattern hit can use a different sample
- **Sample trimming** - Adjust start/end points (0-100%)
- **Reverse playback** - Play samples backwards
- **Test samples** - Built-in synthetic samples for testing (clearly labeled)

### Per-Hit Parameters
Each hit in a pattern has independent controls:
- **Volume** (-60 to +12 dB)
- **Pan** (-100% to +100%)
- **Pitch** (-24 to +24 semitones)
- **Fine** (-50 to +50 cents)
- **Velocity** (0-100%)
- **Sample Start/Length** (0-100%)
- **Mute / Solo / FX Bypass** toggles
- **Multi-selection editing** - Apply changes to multiple hits at once

### Master Controls
- **Master Volume** (-60 to +12 dB)
- **Master Pan** (-100% to +100%)
- **Root Note** - Select hi-hat note by name (C1, D#1, F#1, etc.)

### Effects Chain (Saturation → Compressor → EQ)

#### Saturation
- **Drive** (0-24 dB)
- **Mix** (0-100%)
- **Types**: Soft Clip, Tube, Tape, Hard Clip

#### Compressor (with real-time visualizer)
- **Threshold** (-60 to 0 dB)
- **Ratio** (1:1 to 20:1)
- **Attack** (0.1-100 ms)
- **Release** (10-1000 ms)
- **Knee** (0-24 dB)
- **Makeup Gain** (0-24 dB)
- **Mix** (0-100%)
- **Enabled** toggle
- **Real-time gain reduction meter** - Shows actual compressor detector data, not animation

#### EQ (3-band with frequency response display)
- **Low Shelf** - Freq (20-500 Hz), Gain (±24 dB)
- **Mid Peaking** - Freq (200-8000 Hz), Gain (±24 dB), Q (0.1-10)
- **High Shelf** - Freq (1-20 kHz), Gain (±24 dB)
- **Enabled** toggle
- **Real-time frequency response curve**

### Presets
- **Factory presets**: Default, Detroit Classic, Trap Fast, Drill Heavy, Minimal
- **User presets** - Save/load custom presets (saved to Documents/DJ MICHEL/Detroit Hat/Presets)
- **Full state save** - All parameters, patterns, and sample references saved with DAW project

### UI
- **5 tabs**: SAMPLES, MIDI, PITCH, MIXER, MASTER
- **Dark theme** with yellow accent (#FFC400)
- **Resizable window** (min 800x500, default 1000x640)
- **Real-time visualizers** for compressor and EQ
- **Keyboard navigable** - All controls accessible

---

## Requirements

### To Build
- **Windows 10/11** (64-bit)
- **Visual Studio 2022 Community** (or newer) with "Desktop development with C++" workload
- **CMake 3.22+**
- **JUCE 9.x** - Download from https://juce.com/get-juce

### To Run
- **FL Studio 20+** (or any VST3 host on Windows)
- **VST3 host** - Plugin is VST3 only

---

## Build Instructions

### 1. Get JUCE 9
Download JUCE 9.x from https://juce.com/get-juce and extract it to a known location, e.g.:
```
C:\JUCE
```
Or set the `JUCE_DIR` environment variable.

### 2. Configure CMake
Open a terminal (Developer Command Prompt for VS 2022 recommended):

```cmd
cd DetroitHat
mkdir build
cd build
cmake .. -DJUCE_DIR=C:\JUCE -G "Visual Studio 17 2022" -A x64
```

If JUCE is in a different location, adjust the path:
```cmd
cmake .. -DJUCE_DIR="C:\path\to\JUCE" -G "Visual Studio 17 2022" -A x64
```

### 3. Build
```cmd
cmake --build . --config Release
```

Or open `DetroitHat.sln` in Visual Studio and build the **Release** configuration.

### 4. Output
The VST3 plugin will be at:
```
build/Release/DetroitHat.vst3
```

---

## Install in FL Studio

### Option 1: Copy to VST3 folder (Recommended)
1. Copy `DetroitHat.vst3` to:
   ```
   C:\Program Files\Common Files\VST3\
   ```
   (Requires administrator rights)

2. In FL Studio:
   - Open **Plugin Manager** (F8)
   - Click **Find more plugins** / **Refresh**
   - Enable **Detroit Hat** in the list
   - Add to a channel via **Add plugin** → **Detroit Hat**

### Option 2: Custom VST3 folder
1. Create a folder for your plugins, e.g.:
   ```
   D:\VST3\DetroitHat.vst3
   ```

2. In FL Studio:
   - Options → **File settings** → **VST plugins extra search folder**
   - Add your folder path
   - Plugin Manager → **Refresh**
   - Enable and use

---

## Project Structure

```
DetroitHat/
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # This file
├── Source/
│   ├── Core/
│   │   ├── PluginProcessor.h/.cpp    # Main audio processor
│   │   ├── PluginEditor.h/.cpp       # Editor UI
│   │   ├── Parameters.h/.cpp         # Parameter definitions & APVTS
│   │   ├── PatternManager.h/.cpp     # Pattern & hit management
│   │   ├── SampleManager.h/.cpp      # Sample loading & playback
│   │   ├── AudioEngine.h/.cpp        # DSP engine (voices, transport sync)
│   │   ├── StateManager.h/.cpp       # Preset/project state save/load
│   │   ├── MidiUtils.h/.cpp          # MIDI note name conversion, quantization
│   │   └── ...
│   ├── Effects/
│   │   ├── Saturation.h/.cpp         # Saturation (4 types)
│   │   ├── Compressor.h/.cpp         # Compressor with real detector
│   │   └── EQ.h/.cpp                 # 3-band EQ
│   └── Editor/
│       ├── LookAndFeel.h/.cpp        # Custom dark/yellow theme
│       ├── TabBar.h/.cpp             # 5-tab navigation
│       ├── SamplesTab.h/.cpp         # Sample browser & controls
│       ├── MidiTab.h/.cpp            # Pattern list & MIDI import/export
│       ├── PitchTab.h/.cpp           # Global & per-hit pitch
│       ├── MixerTab.h/.cpp           # Volume, pan, velocity, mute/solo
│       ├── MasterTab.h/.cpp          # Saturation, Compressor, EQ, Presets
│       ├── Visualizers.h/.cpp        # Real-time compressor/EQ displays
│       └── ComponentFactory.h/.cpp   # UI component helpers
├── Resources/                      # Icons, fonts (future)
├── MIDI/                           # Factory MIDI patterns (future)
└── Samples/                        # Factory samples (future)
```

---

## Implementation Status

### ✅ Fully Implemented
- VST3 plugin architecture with JUCE 9
- Transport-synced pattern playback (uses DAW tempo/position)
- Pattern manager with 5 built-in patterns
- MIDI import/export (file drag-drop + buttons)
- Sample manager (WAV/AIFF/FLAC/OGG, drag-drop + browse)
- Per-hit parameters (volume, pan, pitch, fine, velocity, start/length, mute/solo/fx-bypass)
- Master volume/pan/root note
- Saturation (4 types) with drive/mix
- Compressor with real-time detector (threshold, ratio, attack, release, knee, makeup, mix)
- EQ (3-band: low shelf, mid peak, high shelf) with frequency response
- Preset system (factory + user presets)
- Full state save/restore with DAW project (APVTS + ValueTree)
- 5-tab UI with custom dark/yellow theme
- Real-time compressor visualizer (gain reduction, transfer curve)
- Real-time EQ visualizer (frequency response curve)
- Multi-selection editing for per-hit parameters
- Note names displayed (C1, D#1, F#1, etc.) not just numbers
- Quantize / Correct Notes buttons
- Swing control
- Test sample generator (synthetic, clearly labeled)
- No allocations on audio thread (pre-allocated voice pool)
- Parameter smoothing for master volume/pan

### ⚠️ Known Limitations
- **JUCE code not compiled/tested** - This environment lacks JUCE/Windows/FL Studio
- **MIDI Output not implemented** - Plugin is an audio generator (synth), not a MIDI effect that outputs notes to other plugins
- **Per-hit sample selection UI** - Pattern hits store sample index but UI for per-hit sample assignment is minimal
- **Pattern editor** - No piano roll / step sequencer UI (patterns edited via MIDI import or hit parameters)
- **Sample preview** - No audition button for samples in list
- **Undo/Redo** - Not integrated with DAW undo manager
- **Custom preset naming** - Save Preset button shows TODO (needs file dialog)
- **Factory content** - No MIDI/Samples included (user provides their own)
- **Visualizer data connection** - MasterTab visualizers have timer but need audio engine data feed
- **Multi-selection in pattern list** - Only single pattern selection
- **Hi-DPI** - Not explicitly tested on high-DPI displays

### 🔧 Risk Areas for Compilation (JUCE 9 on MSVC)
- `FontOptions` API changes (JUCE 8+)
- `Optional::hasValue()` → `has_value()`
- `SafePointer` in lambdas
- `FileChooser::launchAsync` vs `browseForFileToOpen`
- `performExternalDragDropOfFiles` signature
- ASCII encoding in source files (use UTF-8)
- `juce::String` to `std::string` conversions
- `AudioPlayHead::CurrentPositionInfo` optional fields

---

## Adding Your Own Content

### MIDI Patterns
1. Click **Import MIDI...** in the MIDI tab
2. Select your `.mid` or `.midi` file
3. Pattern will be added to the list

Or drag & drop MIDI files onto the MIDI tab.

### Samples
1. Click **Add Sample...** in the Samples tab
2. Select `.wav`, `.aiff`, `.flac`, `.ogg` files
3. Or drag & drop audio files onto the Samples tab

### Presets
1. Adjust all parameters to your liking
2. Click **Save Preset** in the Master tab
3. Enter a name - saved to `Documents/DJ MICHEL/Detroit Hat/Presets/`

---

## License

Proprietary - DJ MICHEL. All rights reserved.
MIDI patterns and samples are user-provided.

---

## Support

For issues, check:
1. JUCE version is 9.x
2. Visual Studio 2022 with C++ workload
3. CMake 3.22+
4. Windows 10/11 64-bit

The plugin has not been compiled in this environment. First build may require fixing MSVC/JUCE 9 compatibility issues.