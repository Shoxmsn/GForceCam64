# GForceCam64

Idiomas: [English](../README.md) | **Português** | [Русский](README.ru.md) | [Bahasa Indonesia](README.id.md)

Efeito de força G na câmera para GTA San Andreas Android (64 bits): a câmera em primeira pessoa inclina, rola e se desloca com aceleração, frenagem e curvas. Feito para funcionar junto com o ZyZ First Person.

## Requisitos

- GTA San Andreas Android **64 bits** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- ZyZ First Person (recommended / recomendado / рекомендуется / disarankan)

## Instalação

1. Baixe o `libGForceCam64.so` na página **Releases** (ou no artifact do Actions).
2. Copie para a pasta `mods` do jogo (ex.: `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Abra o jogo. O arquivo de configuração é criado automaticamente na primeira execução.

## Configuração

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

Se a inclinação ficar invertida, coloque `PitchSign` e/ou `RollSign` em `-1`.

## Compilação

Não precisa de PC. Suba o repositório no GitHub e rode o workflow **Build** (aba Actions). Para publicar uma versão, crie uma tag como `v1.0`: o `.so` é anexado à release automaticamente. Localmente: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Créditos

Headers do AML (`mod/`): RusJJ. Interface do SAUtils (`include/isautils.h`): RusJJ. Arquivos de terceiros mantêm as próprias licenças.

## Licença

MIT: qualquer pessoa pode usar, modificar e redistribuir este código. Veja o [LICENSE](../LICENSE).
