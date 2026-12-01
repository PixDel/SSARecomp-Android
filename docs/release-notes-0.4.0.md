**Skylanders: Spyro's Adventure for Android** – an Android port of [SSARecomp](https://github.com/tsapZ/SSARecomp), developed by tsapZ. On PC, all six Skylanders games are in tsapZ's [Skylanders: Core of Light](https://github.com/tsapZ/SkylandersCoreOfLight).

This is a **beta**: playable, tested on the Ayn Thor (Snapdragon 8 Gen 2). Expect things that don't work yet.

### What's new in 0.4.0

- **Portal on the second screen** (Ayn Thor and other dual-screen devices): the figures by game and element on the lower screen, tap one to put it on the portal. A tap also works while the portal menu is open (it closes the menu first).
- **Game files on the microSD card**: the setup screen asks where to put them; on the card they go into `skylanders-android/Spyro's Adventure`.
- **Frame generation (experimental, hardly tested)**: Menu → Graphics → Frame generation. Lossless Scaling's frame generation computes a frame between every two real ones, so 30 FPS look like 60. It sets the frame rate to 30, which it needs, and now also works with the native renderer. Needs `Lossless.dll` from your own Lossless Scaling (Steam, a current version), imported on the setup screen. On the Ayn Thor with the native renderer: 30 real frames, 60 shown, evenly paced.
- **Native renderer**: many fixes and a faster path on Android (resolves, depth precision, fences). It now starts at the 3D picture size *Performance* (560x352) on a new install.
- **Smoother frame pacing**: the game's busy threads give the CPU back instead of spinning (Ayn Thor: same frame rate, less heat).

### Install

1. Download `SSARecomp-Android-0.4.0-beta.apk` below and install it (over 0.3.x is fine, your saves stay).
2. On a fresh install: open it and choose your own Xbox 360 ISO of Spyro's Adventure (USA/Europe). The game files (about 7.4 GB) are copied once, to the device or the microSD card; the ISO can be deleted afterwards.
3. Tap **Play**.

You need a Qualcomm Snapdragon device (Adreno GPU) with Android 11 or newer and about 8 GB of free storage. Nothing of the game comes with the app.

### Known problems

- Frame generation is new and has only been tried on the Ayn Thor.
- Cheats (Extras) don't seem to work yet.
- No real USB Portal of Power yet (the virtual portal menu works).
- GPUs other than Adreno aren't supported.

### Please help

Report problems as issues, and tell which frame rate your device reaches with which settings. See the [README](https://github.com/PixDel/SSARecomp-Android/blob/android/README.md) for details and credits.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
