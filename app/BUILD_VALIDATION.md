# Android build validation

The canonical CI workflow is `.github/workflows/android-build.yml` at the repository root. It validates the NDK, Git LFS game data, APK alignment and APK signature. Release tags publish the APK and the separately checksummed game-data archive only after all build steps succeed.

Do not treat a workflow artifact as a tested device build. A successful CI build proves compilation and packaging only; runtime testing on Android 10 and Android 12 remains a separate release gate.
