# SANJO-1 · 산조-1

**스스로 연주하는 국악 앰비언트 신디사이저**<br>
**Generative Korean ambient music for the M-VAVE FM-1**

**[▶ Sanmun · 산문 v0.7.0 듣기 · Listen (WAV, 1:30)](docs/audio/Sanmun_v0.7.0.wav)**<br>
대금 · 가야금 · 드론 · 징 — PC에서 펌웨어 DSP로 생성한 연주 / Host rendering of the firmware DSP

[Listen / 비교 음원](https://github.com/youlsaion/SANJO-1/releases/download/v0.1.0/SANJO-1_v0.1_comparison.wav) · [v0.1.0 release](https://github.com/youlsaion/SANJO-1/releases/tag/v0.1.0) · [개발 로드맵 · Roadmap](docs/SANJO-1.md#roadmap)

<img src="docs/img/sanjo-1.png" width="540" alt="SANJO-1 · A gayageum, a brass gong and a wind instrument in the shadow of a lattice window">

SANJO-1은 [Charles Vestal의 AMB-1](https://github.com/charlesvestal/fm1-amb)을 바탕으로 만든 국악 앰비언트 펌웨어입니다. 산문에서는 징이 길게 울린 뒤 관악기와 현악기가 서로의 끝음을 이어받습니다. 악구 사이에는 물소리와 바람, 잔향이 남습니다.

**EN** · SANJO-1 builds on Charles Vestal’s AMB-1. In Sanmun, a gong opens the piece. Wind and plucked strings pick up each other’s last notes, leaving room for stream sounds, wind and fading resonance.

> **[v0.8.2 · 죽림 / Bamboo](docs/SANJO-1.md#bamboo)**<br>
> 산문에서 PRESETS를 왼쪽으로 두 칸 돌리면 대나무 숲에서 대금이 잎새 바람에 답합니다.<br>
> **EN** · Turn PRESETS two steps left from Sanmun to hear solo daegeum and rustling leaves.

> **[v0.8.1 · 부팅과 업데이트 화면 / Startup and update screens](docs/SANJO-1.md#title)**<br>
> 첫 소리와 함께 표지가 나타납니다. 버튼이나 건반을 누르거나 노브를 돌리면 곧바로 연주 화면을 조작할 수 있습니다.<br>
> **EN** · The cover appears as playback begins. The first button, key or knob action skips it and controls the instrument.

> **v0.8.0 · 서울과 아홉 가지 풍경 / Seoul and nine scenes**<br>
> 산문에서 PRESETS를 왼쪽으로 한 칸 돌리면 서울이 열립니다. 한강 야경 위로 피리와 가야금이 짧은 가락을 주고받습니다.<br>
> **EN** · Turn PRESETS one step left from Sanmun for Seoul. Piri and gayageum trade short phrases over the Han River at night. [풍경 모음 · Gallery](docs/SANJO-1.md#seoul)<br>
> SEL을 길게 눌러 단축키를 확인하세요. 시뮬레이터에서 검증했으며 기기와 웹 확인은 남아 있습니다.<br>
> **EN** · Hold SEL for shortcuts. The simulator passed. Hardware and web checks are pending.

[빠른 시작 · Quick start](docs/MANUAL.md) · [조작표 · Controls](docs/SANJO-1.md#landscape) · [문답 연주 · Call and response](docs/SANJO-1.md#dialogue) · [빌드 · Build](BUILDING.md)

![서울 · Seoul](docs/img/v08/Seoul.png) ![음색](docs/img/v071/voices.png) ![도움말](docs/img/v071/shortcuts.png)

## v0.4 · 여백과 장단 / Space and rhythm

새 프로젝트의 첫 프리셋에서 징이 울리고 대금과 가야금이 차례로 들어옵니다. HOME에서는 시김새, 여백, 장단, 울림을 조절합니다. LFO 4번으로 바람을 조절하고 HOME을 누른 채 SELECT를 돌려 템포를 바꿉니다. 기존 설정을 불러왔다면 평조·계면조·메나리 중 한 선법을 선택하고 ENV의 네 번째 노브를 Sanmun으로 맞추세요. [악기 설계와 비교 음원 제작 방법](docs/SANJO-1.md#sanmun)

**EN** · The first preset now opens with a beating gong, a pause, a breath-driven solo and a plucked reply. ENV controls the daegeum, ARP the gayageum, SEQ the jing and LFO the drone. To hear the previous arrangement, select Rhodes on ENV knob 4.

## v0.2 · 시김새 / Ornamentation

평조·계면조·메나리에서 HOME의 첫 노브로 추성·농현·퇴성을 함께 조절합니다. 0은 v0.1의 음높이 움직임을 그대로 유지합니다. [비교 음원 제작 방법과 조작 안내](docs/SANJO-1.md#sigimsae)

**EN** · On the three SANJO modes, HOME knob 1 controls Sigimsae (0–100, default 65). Hold HOME and turn SELECT for tempo. The moving pad note rises into pitch, develops a delayed, irregular vibrato and falls away. The drone and bells stay steady.

## Listen · 같은 소리, 다른 선법

[Two-minute comparison · 2분 비교 듣기](https://github.com/youlsaion/SANJO-1/releases/download/v0.1.0/SANJO-1_v0.1_comparison.wav)

| Start | Full take · 각 90초 | Listen for · 청취 포인트 |
|---|---|---|
| 0:00 | [AMB-1 · Dorian](https://github.com/youlsaion/SANJO-1/releases/download/v0.1.0/AMB-1_Dorian.wav) | The bass moves from D to G halfway through this excerpt. 저음의 이동 |
| 0:30 | [SANJO-1 · 평조](https://github.com/youlsaion/SANJO-1/releases/download/v0.1.0/SANJO-1_Pyeongjo.wav) | D E G A B over a steady D. 중심음과 열린 울림 |
| 1:00 | [SANJO-1 · 계면조](https://github.com/youlsaion/SANJO-1/releases/download/v0.1.0/SANJO-1_Gyemyeon.wav) | D F G A C with a raised F relative to equal temperament. 음별 미세조율 |
| 1:30 | [SANJO-1 · 메나리](https://github.com/youlsaion/SANJO-1/releases/download/v0.1.0/SANJO-1_Menari.wav) | Hear C on the descent from upper D. 하행하는 선율 |

The comparison joins seconds 15–45 of each render at matched RMS levels. All four use Garden at 72 BPM with the same seed input, timbres and effects. The tunings are creative interpretations.<br>
각 원본의 15~45초를 같은 평균 실효 음량으로 맞췄습니다. 미세조율 값은 각 선법의 성격을 탐색하기 위해 정했습니다.

## 조작 · Controls

| Control | Function | 기능 |
|---|---|---|
| HOME K1–K4 | Ornament depth, space, rhythmic feel, reverb | 시김새, 여백, 장단, 울림 |
| ENV ×2 / LFO ×2 | From HOME, select instruments / mix nature sounds | HOME에서 악기 선택 / 자연음 믹서 |
| ALGORITHM | Select Pyeongjo, Gyemyeon, Menari or Yukja | 평조, 계면조, 메나리, 육자배기 선택 |
| Keys | Edit the note pool | 중심음을 유지하며 허용음 편집 |
| EDIT | Request a new phrase | 다음 마디에 새 문장 시작 |
| PLAY / REC | Play or rest / freeze | 재생·쉼 / 패드와 잔향 유지 |
| PRESETS | Choose a piece | 기존 AMB-1 프리셋 선택 |

## Roadmap · 개발 계획

- **0.1** Modal engine, microtuning and drone · 선법, 음별 센트 보정, 중심음 드론
- **0.2** Sigimsae · 농현, 추성, 퇴성
- **0.3** Temple Gate · 징, 대금, 가야금 합성
- **0.4.0** Rhythm and space · 여백과 장단, 바람과 울림 구현
- **0.4.1** Hardware mix tuning · FM-1 USB 녹음 기반 밸런스 조정 완료
- **0.5.0** Nature sounds · 처마 끝 풍경, 계곡물, 잎새 바람 합성
- **0.5.1** Nature mixer · 바람에 따른 풍경의 반동, 물살과 잎새 소리, 개별 음량 조절
- **0.6.0** Instruments and regional modes · 거문고·아쟁·피리·편종·편경과 토리
- **0.6.1** Instrument refinement · 아쟁 농현, 거문고 술대, 피리 겹서, 편종과 편경
- **0.7.0** Call and response · 관악기와 현악기의 문답, 자연음과 잔향이 남는 쉼
- **0.7.1** Display and controls · 산수화와 정간보 기반 화면, 조작과 접근성
- **0.8.0** Seoul and nine scenes · 서울 프리셋과 곡별 풍경
- **0.8.1** Startup and update screens · 부팅과 업데이트 화면
- **0.8.2–0.8.9** [국악 앰비언트 작품 확장 · New Korean ambient pieces](docs/SANJO-1.md#expansion)
- **0.9–1.0** Hardware validation and distribution · 실기 검증, 설치 패키지, 웹 데모

## 문서 작성 · Documentation

문서는 한국어로 작성하고 문단이나 짧은 절마다 영어로 요약합니다. [작성 원칙](AGENTS.md)에 따라 두 언어를 함께 수정하고 `python3 tools/check_docs.py`로 확인하세요.

**EN** · Each short section pairs Korean text with an English summary. Update both together and run `python3 tools/check_docs.py`. See the [writing guide](AGENTS.md).

## Development · 개발 환경

하위 모듈까지 복제하세요. Linux에서 비교 음원을 만들려면 기준 커밋 `9157f76`, C 컴파일러, Python 3, NumPy가 필요합니다. 생성한 WAV는 `build/audio/`에 저장합니다. 공개 프리뷰는 `main`, 개발은 `develop`에서 관리합니다.

**EN** · Clone with submodules. On Linux, the listening tool needs Git history including commit 9157f76, a C compiler, Python 3 and NumPy. See [BUILDING.md](BUILDING.md) for host simulator prerequisites.

```sh
git clone --recursive https://github.com/youlsaion/SANJO-1.git
cd SANJO-1
python3 tools/listen.py
sh tests/run_tests.sh
```

WAV files are written to `build/audio/`. The `main` branch tracks published previews. Work continues on `develop`.

## 제작진과 라이선스 · Credits and license

원작은 Charles Vestal의 AMB-1입니다. [라이선스 원문](LICENSE)과 [코드 및 자료 출처](LICENSING.md)를 참고하세요.

SANJO-1 is a fork of AMB-1 by Charles Vestal. See the [MPL-2.0 license](LICENSE) and [upstream attribution](LICENSING.md).

### 원작 기여자 · Original AMB-1 credits

원작의 생성 음악 구상은 Brian Eno에게서 영감을 받았습니다. 잔향은 Jon Dattorro의 설계를, 리듬은 Godfried Toussaint가 설명한 Bjorklund 알고리즘을 참고합니다. 플랫폼과 에뮬레이터 관련 기여자는 아래에 기록했습니다.

The idea comes from Brian Eno's generative music: *Music for Airports*' tape loops of unequal
length, and the echo chain of *Discreet Music*. The reverb is Jon Dattorro's plate ("Effect Design,
Part 1", JAES 1997), as in [FoMni-1](https://github.com/charlesvestal/fm1-fomni); the Euclidean
rhythms are Godfried Toussaint's reading of Bjorklund's algorithm. AMB-1 is built on
[fm1-base](https://github.com/charlesvestal/fm1-base) and [felucca-bsp](https://github.com/hugelton/felucca-bsp),
from [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments). The idea of running
FM-1 firmware in the browser comes from [Groove OS](https://www.groove-os.com/). MPL-2.0 (0.9 and earlier:
GPL-3.0-only); see [LICENSING.md](LICENSING.md).

M-VAVE and FM-1 are trademarks of their owners. AMB-1 is not affiliated with M-VAVE, Brian Eno or
Hügelton Instruments.
