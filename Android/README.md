# Android build

This directory contains the Android Studio project and native CMake build. The
shared game code remains in `../src`, headers in `../include`, and assets in
`../assets`.

## Requirements

- Android Studio (recommended for installing and managing the SDK and NDK)
- Android SDK Platform 36
- Android NDK (Side by side)
- CMake 3.22.1
- JDK 17 (bundled with Android Studio)

Android Studio is not required to generate the project files. It is required
only if you want to use its IDE; command-line builds need the SDK, NDK, CMake,
JDK, and Gradle wrapper.

## raylib source dependency

The repository currently has raylib headers and Windows/macOS binaries, but no
Android binary or raylib source tree. Put the official raylib source checkout
in `third_party/raylib` (the checkout must contain `src/CMakeLists.txt`). The
native CMake project builds raylib for Android from that source.

## Build

Open this directory in Android Studio and let it install any missing SDK
components. Because the Gradle wrapper files are not checked in yet, create a
wrapper from this directory after installing Gradle (`gradle wrapper`) or add
the wrapper from Android Studio. Then build the `app` configuration. For
command-line builds, run:

```powershell
.\gradlew.bat assembleDebug
```

The APK is written under `app/build/outputs/apk/debug/`.

## Current porting boundary

Android uses the shared `main.cpp` entry point and the Unix ENet implementation.
No Android-specific Java activity is required by raylib's native loader. The
game's current asset and save paths are relative to the process working
directory; verify those paths on a device before treating saves as persistent.
