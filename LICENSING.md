# SANJO-1의 기반과 출처 · AMB-1 licensing

v0.8.9의 펌웨어 변경 소스는 [릴리스 태그](https://github.com/youlsaion/SANJO-1/tree/v0.8.9)에 있습니다. 빌드에는 해당 태그에 고정된 fm1-base와 felucca-bsp 하위 모듈이 필요합니다. 릴리스의 WAV는 SANJO-1 합성 엔진으로 생성했으며 참고 MP3는 배포하지 않습니다. 표지는 프로젝트에 제공된 그림을 기기용으로 변환했습니다.

**EN** · The [v0.8.9 source](https://github.com/youlsaion/SANJO-1/tree/v0.8.9) pins fm1-base and felucca-bsp as submodules. Release audio comes from the SANJO-1 synthesizer. The reference MP3 is excluded. The title uses artwork supplied to the project.

**한국어** · 이 문서는 SANJO-1이 계승한 AMB-1 코드와 외부 자료의 출처를 정리합니다. [MPL 2.0 원문](LICENSE)은 파일 단위로 적용됩니다. 해당 파일을 바꾸어 배포할 때에는 수정한 파일의 소스도 MPL로 제공합니다. 원작 AMB-1 0.9 이하에는 기존 GPL이 적용됩니다.

AMB-1 is free software under the **Mozilla Public License 2.0** (`MPL-2.0`, full text in `LICENSE`), file by file.
If you change one of its files and share the result, share that file's source under the MPL. It is built on
[fm1-base](https://github.com/charlesvestal/fm1-base) and [felucca-bsp](https://github.com/hugelton/felucca-bsp)
(`base/`, a git submodule), both MPL-2.0.

Until 0.9, AMB-1 was GPL-3.0-only, built on Felucca's platform layer. That code is gone from this tree: the platform
is fm1-base's now, and AMB-1's own code (the engine, the UI, the pieces) is relicensed by its author. AMB-1 0.9 and
earlier stay under the GPL.

## 코드 출처 · Where the code comes from

**한국어** · 플랫폼은 `fm1-base`와 `felucca-bsp`에서, 악기 엔진과 앱의 기반은 Charles Vestal의 AMB-1에서 왔습니다. 브라우저 에뮬레이터의 발상은 Groove OS에서 얻었습니다. 표에는 코드와 아이디어의 출처를 구분했습니다.

| What | Origin | Licence |
| --- | --- | --- |
| The platform: `base/` (boot, USB and USB audio, the TRS jack, storage, the update path, screen, panel, the screen reader, the host simulator and the browser emulator, build and install tools) | [fm1-base](https://github.com/charlesvestal/fm1-base) and [felucca-bsp](https://github.com/hugelton/felucca-bsp), from [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (@kurogedelic), Hügelton Instruments, under MPL-2.0 with his permission ([felucca-bsp#4](https://github.com/hugelton/felucca-bsp/issues/4)) | MPL-2.0 |
| `app/` (`app.c`, `app.h`, `ui.c`, `project.c`, `host.c`, `dsp/amb.c` with its Dattorro plate from FoMni-1), `web/app/`, `tests/`, `tools/` | AMB-1, Charles Vestal | MPL-2.0 |
| The idea of a browser emulator for FM-1 firmware (fm1-base's emulator) | [Groove OS](https://www.groove-os.com/) by Peter Gombos, whose site runs its firmware in the browser; no code from it | credit only |

## 외부 자료 · Third-party material

**한국어** · Barlow Semi Condensed와 Terminus 글꼴은 SIL OFL 1.1을 따릅니다. JieLi AC79 SDK에서 가져오는 세 파일은 빌드할 때 패키지에 포함됩니다. SDK 자체는 저장소에 들어 있지 않습니다.

| What | Licence | Where |
| --- | --- | --- |
| Fonts: Barlow Semi Condensed (The Barlow Project Authors), Terminus (Dimitar Toshkov Zhekov) | SIL OFL 1.1 | `base/assets/fonts/` |
| JieLi AC79 SDK: `uboot.boot`, `cfg_tool.bin`, `eq_cfg_hw.bin` are read from your SDK checkout at build time and placed in the package; no SDK files are in this tree | Apache-2.0 | <https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK> |

## 상표 · Trademarks

**한국어** · Felucca와 Hügelton Instruments는 Hügelton Instruments의 이름입니다. M-VAVE와 FM-1은 각 소유자의 상표입니다. 아래 원작 안내는 기기 호환성을 설명하며 해당 업체의 제휴나 지원을 의미하지 않습니다.

"Felucca" and "Hügelton Instruments" are names of Hügelton Instruments. "M-VAVE" and "FM-1" are trademarks of their
respective owners, used here only to say what hardware AMB-1 runs on. AMB-1 is independent firmware; it is not
affiliated with, endorsed by or supported by any of them.

## 무선 기능 · Radio

원작 AMB-1은 무선 기능을 사용하지 않습니다. SANJO-1 v1.0.5-dev는 사용자가 송신을 켜면 fm1-base의 Bluetooth Classic 스택과 SBC 인코더로 오디오를 보냅니다. Wi-Fi는 사용하지 않습니다. 구성 요소와 저작권 표기는 [fm1-base 기여자 목록](https://github.com/charlesvestal/fm1-base/blob/97bb325e54d1f5a2187228956a350a2416f1c9f7/CREDITS.md)을 참고하세요.

**EN** · The original AMB-1 leaves the radio off. SANJO-1 v1.0.5-dev uses fm1-base’s Bluetooth Classic stack and SBC encoder when audio transmission is enabled. Wi-Fi remains disabled. See the linked fm1-base credits for component attribution.
