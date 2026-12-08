# GForceCam64

Языки: [English](../README.md) | [Português](README.pt-BR.md) | **Русский** | [Bahasa Indonesia](README.id.md)

Эффект перегрузки (G-force) камеры для GTA San Andreas Android (64-bit): камера от первого лица наклоняется, кренится и смещается при разгоне, торможении и поворотах. Рассчитан на работу вместе с ZyZ First Person.

## Требования

- GTA San Andreas для Android **64-bit** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- ZyZ First Person (recommended / recomendado / рекомендуется / disarankan)

## Установка

1. Скачайте `libGForceCam64.so` на странице **Releases** (или из артефакта Actions).
2. Скопируйте файл в папку `mods` игры (например, `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Запустите игру. Файл настроек создаётся автоматически при первом запуске.

## Настройка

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

Если наклон инвертирован, задайте `PitchSign` и/или `RollSign` равными `-1`.

## Сборка

ПК не нужен. Загрузите репозиторий на GitHub и запустите workflow **Build** (вкладка Actions). Чтобы выпустить релиз, создайте тег, например `v1.0`: файл `.so` автоматически прикрепится к релизу. Локально: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Авторы

Заголовки AML (`mod/`): RusJJ. Интерфейс SAUtils (`include/isautils.h`): RusJJ. Сторонние файлы сохраняют свои лицензии.

## Лицензия

MIT: любой может использовать, изменять и распространять этот код. См. [LICENSE](../LICENSE).
