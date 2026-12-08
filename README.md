# GForceCam64

Languages: **English** | [Português](docs/README.pt-BR.md) | [Русский](docs/README.ru.md) | [Bahasa Indonesia](docs/README.id.md)

G-force camera effect for GTA San Andreas Android (64-bit): the first-person camera pitches, rolls and shifts with acceleration, braking and cornering. Made to sit on top of ZyZ First Person.

## Requirements

- GTA San Andreas Android **64-bit** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- ZyZ First Person (recommended / recomendado / рекомендуется / disarankan)

## Installation

1. Download `libGForceCam64.so` from the **Releases** page (or from the Actions artifact).
2. Copy it to the game's `mods` folder (e.g. `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Start the game. The config file is created automatically on first run.

## Configuration

`<AML config>/gForceCam/gForceCam.ini`

| Key | Default | |
|---|---|---|
| `Enabled` | 1 | 1 on / 0 off |
| `PitchPerAccel` | 0.35 | °/(m/s²) |
| `RollPerAccel` | 0.45 | °/(m/s²) |
| `ShiftLonPerAccel` | 0.012 | m/(m/s²) |
| `ShiftLatPerAccel` | 0.012 | m/(m/s²) |
| `MaxPitch` | 4 | ° |
| `MaxRoll` | 5 | ° |
| `MaxShift` | 0.12 | m |
| `Smooth` | 6 |  |
| `AccelFilter` | 8 |  |
| `PitchSign` | 1 | -1 = invert |
| `RollSign` | 1 | -1 = invert |
| `OnlyNearDist` | 3 | m |

If the tilt feels inverted, set `PitchSign` and/or `RollSign` to `-1`.

## Building

No PC needed. Push the repository to GitHub and run the **Build** workflow (Actions tab). To publish a release, create a tag such as `v1.0`: the `.so` is attached to the release automatically. Locally: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Credits

AML headers (`mod/`): RusJJ. SAUtils interface (`include/isautils.h`): RusJJ. Third-party files keep their own licenses.

## License

MIT: anyone can use, modify and redistribute this code. See [LICENSE](LICENSE).
