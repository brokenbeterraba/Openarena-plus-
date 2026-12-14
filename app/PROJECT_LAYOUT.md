# OpenArena Plus — Android application source

This directory contains the Android port source imported from
[PlayFDroid/openarena-android](https://github.com/PlayFDroid/openarena-android).

Keep Android Java/C/C++, Gradle files, SDL integration, native engine,
build scripts, and Android-specific bundled resources here.

The separately distributed OpenArena 0.8.8 game-data packages are kept
in the repository-level `game-data/baseoa/` directory. The AndroidData
resources tracked by the upstream build remain inside this source tree
because the upstream `copyAssets.sh` build step consumes them directly.
Do not move those embedded build resources without updating and testing
the packaging scripts.
