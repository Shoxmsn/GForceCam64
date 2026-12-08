# GForceCam64

Bahasa: [English](../README.md) | [Português](README.pt-BR.md) | [Русский](README.ru.md) | **Bahasa Indonesia**

Efek gaya-G pada kamera untuk GTA San Andreas Android (64-bit): kamera orang pertama miring, berguling, dan bergeser saat akselerasi, pengereman, dan menikung. Dibuat untuk dipakai bersama ZyZ First Person.

## Persyaratan

- GTA San Andreas Android **64-bit** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- ZyZ First Person (recommended / recomendado / рекомендуется / disarankan)

## Instalasi

1. Unduh `libGForceCam64.so` dari halaman **Releases** (atau dari artifact Actions).
2. Salin ke folder `mods` game (mis. `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Jalankan game. File konfigurasi dibuat otomatis saat pertama kali dijalankan.

## Konfigurasi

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

Jika kemiringan terbalik, ubah `PitchSign` dan/atau `RollSign` menjadi `-1`.

## Kompilasi

Tidak perlu PC. Unggah repositori ke GitHub lalu jalankan workflow **Build** (tab Actions). Untuk merilis versi, buat tag seperti `v1.0`: file `.so` otomatis dilampirkan ke release. Lokal: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Kredit

Header AML (`mod/`): RusJJ. Antarmuka SAUtils (`include/isautils.h`): RusJJ. File pihak ketiga tetap memakai lisensinya masing-masing.

## Lisensi

MIT: siapa pun boleh menggunakan, mengubah, dan mendistribusikan ulang kode ini. Lihat [LICENSE](../LICENSE).
