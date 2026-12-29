# TimberMan

A small desktop chopping arcade demo for LevyeKit v0.6.1 (Game API v17). Chop the tree from either side, avoid branches, and keep the timer alive. The game module can be rebuilt while the desktop host runs; compatible state is preserved by LevyeKit.

## Build and run

Requirements: LevyeKit v0.6.1, a C++20 compiler, CMake, and its normal desktop dependencies. The project enables Dear ImGui for the debug panel; Animation, Physics and Serialization are not required.

Clone the stable framework and examples as siblings:

```bash
git clone --branch v0.6.1 https://github.com/Levye-Studio/LevyeKit.git
git clone https://github.com/Levye-Studio/LevyeKit-Examples.git
cd LevyeKit-Examples/Demos/TimberMan
cmake -S . -B Build/Debug -DCMAKE_BUILD_TYPE=Debug
cmake --build Build/Debug --parallel
./Targets/Debug/bin/TimberMan
```

The default framework path is the sibling checkout. Override it with `-DLEVYE_ROOT=/path/to/LevyeKit` if needed. On Windows use the appropriate CMake generator and run the generated desktop executable. The sanitized example has been validated on macOS; the framework itself was previously tested on Windows and Linux.

## Controls

- A or Left Arrow: chop left.
- D or Right Arrow: chop right.
- After game over, press either chop key to reset.

The default build uses raylib's built-in font and runs without audio. Optional local media is deliberately not bundled. If you have the rights to use the original or compatible files, supply them locally under `Assets/Fonts` (`KOMIKAP_.ttf`), `Assets/Music` (`background.ogg`) and `Assets/Sounds` (`chop.wav`, `death.wav`, `out_of_time.wav`) and configure with `-DTIMBERMAN_LOCAL_MEDIA=ON`. M pauses/resumes music and N mutes/unmutes it when music is loaded.

## Attribution

The Timber texture assets are attributed to GameDevHQ (2017), as described by the included [MIT license](Assets/Textures/Timber/LICENSE). The LevyeKit framework and its dependencies are separate from this demo.
