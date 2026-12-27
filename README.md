<div align="center">

<img src=".github/images/android/banner.png" alt="Skylanders: Spyro's Adventure for Android" width="100%">

<p>
<a href="https://github.com/PixDel/SkylandersCoreOfLight-Android/releases"><img src=".github/images/android/get-col.png" alt="Get Core of Light for Android" width="320"></a>
</p>

<p>
<sub><a href="#getting-started">Getting started</a> · <a href="#how-it-plays">How it plays</a> · <a href="#graphics-drivers">Drivers</a> · <a href="https://github.com/PixDel/SkylandersCoreOfLight-Android">Core of Light for Android</a> · <a href="https://github.com/PixDel/SSARecomp-Android/issues">Report a problem</a></sub>
</p>

</div>

> [!NOTE]
> **Based on [SSARecomp](https://github.com/tsapZ/SSARecomp) by tsapZ**, the native recompilation of Skylanders:
> Spyro's Adventure for **Windows and Linux**. Playing on a PC? Get it there, or all six games at once with his
> [Skylanders: Core of Light](https://github.com/tsapZ/SkylandersCoreOfLight). This repository is only its
> Android version, by PixDel; the recompilation, the portal and the menus are tsapZ's work and that of the
> projects it builds on ([Credits](#credits)). Problems of the Android version belong here, not in his repository.

# Spyro's Adventure for Android

**Skylanders: Spyro's Adventure** (Xbox 360, 2011) on Android, natively: no emulator, the game's code recompiled
for ARM64. This port adds what Android needs: an ARM64 build, a Vulkan driver that draws the game right on Adreno
GPUs, touch controls, a settings menu made for handhelds and tablets, and tuning for their GPUs.

The game is played **through [Core of Light for Android](https://github.com/PixDel/SkylandersCoreOfLight-Android)**,
the launcher for Spyro's Adventure, Giants, Swap Force and Trap Team. There is no APK of the game itself any more:
this repository's [releases](../../releases) hold its package (`SSARecomp-<version>-android-arm64.zip`, the
recompiled program and its libraries), and Core of Light downloads it by itself and keeps your Skylanders across
all four games.

Nothing of the game comes with this project. You bring your own disc.

> Unofficial fan project. Not affiliated with or endorsed by Activision or Toys for Bob.

## How far it is: playable, not thoroughly tested

This port was made to **run**, and a lot of the work went into getting a steady frame rate on
**two devices**. It has **not been tested in depth**: not every level, not other devices, not
every setting. Expect things that don't work yet. All tests and measurements were made on these:

| | Test device |
|---|---|
| Device | **Ayn Thor** (handheld); earlier versions on the **Honor MagicPad 2** (tablet) |
| Chip | Snapdragon 8 Gen 2 (Thor), Snapdragon 8s Gen 3 (MagicPad 2) |
| GPU | Adreno 740 (Thor), Adreno 735 (MagicPad 2) |
| Screen | 1920x1080 and a second screen (Thor), 3000x1920 (MagicPad 2) |
| System | Android 13 (Thor), Android 16 (MagicPad 2) |
| Graphics driver | Mesa Turnip T30 (Mr. Purple) |

Weaker devices will need a smaller 3D picture or won't reach 30 FPS; stronger ones may manage a
larger one.

**Please help:**

- Anything that doesn't work as it should: open a "Problem" issue, see
  [Reporting a problem](#reporting-a-problem). Every report helps, even a short one.
- **Tell me what your device reaches:** device and chip, the settings you used (3D picture size,
  driver, frame rate limit) and the FPS you get (Menu → Game → Frame rate display shows them). Use the
  "Performance report" issue form. That is how this table grows past one device.

## Reporting a problem

Open **[New issue](../../issues/new/choose)** and pick the form that fits:

- **Problem**: a crash, a freeze, wrong graphics, sound, touch, a controller, the portal, saves.
- **Performance report**: the frame rate your device reaches with which settings.

The form asks for your device, Android version, graphics driver and app version. A **log** helps
a lot: it is the newest file in `Skylanders/Spyro's Adventure/logs` in Core of Light's install
folder. Drag it into the issue or paste its end.

Problems of the **Windows version** belong to [tsapZ/SSARecomp](https://github.com/tsapZ/SSARecomp/issues).

## Getting started

1. Install the **Core of Light** APK from
   [its releases](https://github.com/PixDel/SkylandersCoreOfLight-Android/releases) and choose its
   install folder (the microSD card usually has the most room).
2. Tap **Spyro's Adventure** and choose your own **Xbox 360 disc** (ISO or unpacked folder; the
   region-free USA/Europe disc, [which one](https://github.com/tsapZ/SSARecomp#which-disc)).
3. Core of Light downloads this game's package (`SSARecomp-<version>-android-arm64.zip` from the
   [Releases](../../releases): the recompiled game for ARM64, no game data), installs it and copies
   the disc's files (about 7.4 GB) into the install folder; then you can delete the ISO.
4. Tap the game to play. Removing it later keeps your Skylanders, and the saves if you like.

The releases up to 0.3.2 were stand-alone APKs; from 0.4.0 on there is only the package for Core of
Light. For developers, `tools/android/build.ps1 -Apk` still builds the stand-alone APK.

## What you need

- An Android device with a **Qualcomm Snapdragon (Adreno GPU)** and Android 10 or newer. Other GPUs
  (Mali, Xclipse, PowerVR) aren't supported yet.
- About 8 GB of free storage (the disc's files), plus the ISO itself while installing.
- Tested on the **Ayn Thor** and the **Honor MagicPad 2**. Core of Light starts the game with the best picture
  (the original 1120x704, the NativeX renderer, 30 FPS); on the MagicPad 2 the emulated renderer reached a steady
  30 FPS only at 560x352, so lower the 3D picture size if your device can't keep up.
  On the Thor it plays well at the best picture, at 30 FPS, and depending on the scene even faster with the
  limit raised (with NativeX and a 60 FPS limit, 30 to 60 FPS at the original size in the first level).

## How it plays

- **Touch controls** on the screen, hidden while a controller is connected (Menu → Controls →
  On-screen controls: always, only the menu buttons, or off; opacity and size). The eye button
  hides them for a moment. The menus (settings, portal, player) work by touch too: tap a row, a
  tab, a figure, or a button hint at the bottom.
- **Controllers** work as on PC (the first one is player 1, a second one player 2).
- **Settings menu**: the touch Menu button, or Back+RB on a controller.

### The settings menu on Android

The menu is the PC version's, made for a handheld or tablet:

- **Graphics**: no presets or internal resolution multiples (1x is what a phone GPU manages).
  Instead: **Frame rate** (30 or 60), **3D picture size** (the knob for the frame rate, see below),
  **Renderer** (Standard, New Vulkan, NativeX), **Frame generation**, **Graphics driver**, sharpening, texture filtering,
  glow, and **Menu size**.
- **Menu size** (Normal, Large, Very large): how big the menus and their text are. *Large* is the
  default, for a 6" screen at 1080p.
- Left out because they don't exist on Android: window size and fullscreen, monitor, VSync, render
  path, graphics card, graphics interface, HD textures, FXAA, Discord, keyboard and mouse, *All
  settings*.
- **Portal**: the virtual portal menu or none (no USB portal on Android yet).
- **Controls**: the on-screen controls (shown, menu buttons only, or off; opacity and size).
- **Game**: *Quit the game* closes the app, *Restart the game* starts it again (for the settings
  marked with a dot). Both ask first, with *No* chosen.

Frame rates measured on the Honor MagicPad 2 (Snapdragon 8s Gen 3, Adreno 735, Turnip T30, frame
rate limit 30, frame generation off), in the hub and the first chapter:

| 3D picture size (Menu → Graphics → 3D picture size) | Honor MagicPad 2 |
|---|---|
| Performance, 560x352 | 30 FPS steady |
| Balanced, 700x440 | about 28 FPS |
| Sharp, 840x528 | about 25 FPS |
| Original, 1120x704 (Xbox 360; Core of Light's first setting, with NativeX) | about 20 FPS |

Other devices: please send yours ([Performance report](../../issues/new/choose)).

## Graphics drivers

Qualcomm's own Vulkan driver draws the 3D scene wrong (one flat colour), so the game draws with a
**Mesa Turnip** driver: **T30 by Mr. Purple** (PurpleVK, Mesa 26.3), the only one that draws
everything right in our tests. [Core of Light](https://github.com/PixDel/SkylandersCoreOfLight-Android)
downloads it from Mr. Purple's GitHub by itself, and its **Launcher settings → Graphics driver** takes
another of his builds or one from a file. Menu → Graphics → **Graphics driver** in the game picks
*Core of Light's* (the default) or the system's. If the driver doesn't load, the game says so when it
starts.

What we tried on the Snapdragon 8s Gen 3:

| Driver | Result |
|---|---|
| Turnip T30 (Mr. Purple, PurpleVK 26.3) | right, 30 FPS at 560x352: **recommended** |
| Qualcomm (system) | 3D scene one flat colour (4x MSAA depth reads as 0) |
| Turnip K11MCH1 v26 R8 | black 3D scene |
| Turnip Banner v27 | about every third frame wrong (flicker); right only with `flushall`, then slower than T30 |

If you try others, please say which device and driver in an issue.

## Frame generation (very experimental)

Menu → Graphics → **Frame generation** puts a computed frame between every two real ones (Lossless
Scaling's frame generation through [lsfg-vk](https://github.com/PancakeTAS/lsfg-vk)). It needs
`Lossless.dll` from your own copy of [Lossless Scaling](https://store.steampowered.com/app/993090/)
(Steam), imported on the old stand-alone APK's setup screen; Core of Light can't import it yet. It
is barely tested: on displays fixed at 120 Hz the extra frames aren't evenly spaced. Off by default.

## The renderer NativeX (experimental)

Menu → Graphics → **Renderer** → *NativeX* draws the game's Direct3D calls natively with
[NativeXRenderer](https://github.com/Panchovix/NativeXRenderer) instead of emulating the Xbox 360's GPU. On the Ayn
Thor it reaches about 40 instead of 25 FPS with New Vulkan at the original 1120x704 scene (the first level's start, 60 FPS
limit). It is experimental: some scenes may still look wrong. Building it needs a NativeXRenderer checkout
(`-DSSA_NATIVE_X_RENDERER_DIR`); without one the app builds without the option. What was fixed for this game and the
measurements are in [docs/native-x-renderer-ssa.md](docs/native-x-renderer-ssa.md).

## Not there yet

- **Cheats** (Menu → Extras) don't seem to work yet on Android.
- A real USB Portal of Power (the virtual portal menu works).
- GPUs other than Adreno.
- Online play.

## Building

See [docs/android.md](docs/android.md): Windows host tools, NDK r30, the native build, packaging
and signing. The Windows version is documented in
[tsapZ's README](https://github.com/tsapZ/SSARecomp#readme).

## How it was made

Like SSARecomp itself, almost all of the code was written with Claude (Anthropic), tested on the
device above.

## Credits

- **[SSARecomp](https://github.com/tsapZ/SSARecomp)** by **tsapZ**: the game's recompilation and
  everything that makes it a native game; this repository is a fork of it. Also by tsapZ:
  [Core of Light](https://github.com/tsapZ/SkylandersCoreOfLight) and the other Skylanders
  recompilations ([Giants](https://github.com/tsapZ/GiantsRecomp),
  [Swap Force](https://github.com/tsapZ/SwapForceRecomp), ...).
- **[GiantsRecomp](https://github.com/TheBiemGamer/GiantsRecomp)** and
  **[skylanders-portal](https://github.com/TheBiemGamer/skylanders-portal)** by TheBiemGamer: the
  template these projects started from, and the portal.
- **[ReXGlue](https://github.com/rexglue/rexglue-sdk)**, the static recompilation SDK, rooted in
  [Xenia](https://github.com/xenia-project).
- **Mesa Turnip** ([Mesa](https://mesa3d.org), MIT), the T30 build by **Mr_Purple_666**, loaded
  with **[libadrenotools](https://github.com/bylaws/libadrenotools)** by bylaws.
- **[lsfg-vk](https://github.com/PancakeTAS/lsfg-vk)** by PancakeTAS (in
  [GameNative's Android build](https://github.com/GameNative/lsfg-vk-android)) for frame
  generation; Lossless Scaling by THS is not included.
- **[SDL](https://libsdl.org)**, AMD **FidelityFX** FSR 1 / CAS, DXVK's DXBC translator,
  [pe-parse](https://github.com/trailofbits/pe-parse).
- **[extract-xiso](https://github.com/XboxDev/extract-xiso)**, whose disc layout the setup
  screen's ISO reader follows.

Skylanders is a trademark of Activision. This project is not affiliated with or endorsed by
Activision.

## License

The code and documentation in this repository are released under the [MIT license](LICENSE). That
doesn't cover the game or its data, which you need to own and supply yourself, or the third-party
components in `thirdparty/` and the bundled driver, which keep their own licenses; the app lists
them on its setup screen ([THIRD_PARTY_NOTICES.md](android/app/src/main/assets/THIRD_PARTY_NOTICES.md)).
