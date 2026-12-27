# SANJO-1 · 산조-1

**Generative Korean ambient music for the M-VAVE FM-1**<br>
**스스로 연주하는 국악 앰비언트 신시사이저**

**[▶ Sanmun · 산문 v0.7.0 듣기 (WAV, 1분 30초)](docs/audio/Sanmun_v0.7.0.wav)**<br>
대금 · 가야금 · 드론 · 징 — PC에서 펌웨어 DSP로 생성한 연주 / Host rendering of the firmware DSP

[Listen / 비교 음원](https://github.com/youlsaion/SANJO-1/releases/download/v0.1.0/SANJO-1_v0.1_comparison.wav) · [v0.1.0 release](https://github.com/youlsaion/SANJO-1/releases/tag/v0.1.0) · [개발 로드맵](docs/SANJO-1.md#roadmap)

<img src="docs/img/sanjo-1.png" width="540" alt="SANJO-1 · A gayageum, a brass gong and a wind instrument in the shadow of a lattice window">

SANJO-1 explores how a sustained drone changes the way a melody feels. Four independent tape loops play short phrases over a breathing pad. Each phrase finds its way back to the tonic. The project builds on [Charles Vestal’s AMB-1](https://github.com/charlesvestal/fm1-amb).

낮은 중심음 위에 네 개의 테이프 루프가 서로 다른 속도로 선율을 그립니다. 패드가 천천히 부풀고 가라앉는 동안 각 선율은 여섯 번의 발음을 거쳐 중심음으로 돌아옵니다. 국악의 선법과 시김새, 여백에서 영감을 받아 만드는 프로젝트입니다.

> **v0.7.0 · Local build / 산문 문답과 여백**<br>
> Wind and strings trade phrases while the low voice fades into the courtyard. Host audio only. FM-1 playback and the web build remain unverified for this version. The release links above lead to the published v0.1.0 preview.<br>
> 산문에서 여백 55, 굿거리로 시작해 보세요. 현악기가 관악기의 끝음을 받고, 긴 쉼 뒤에는 먼저 다음 구절을 엽니다. [v0.7.0 비교 가이드](docs/SANJO-1.md#dialogue) · [빌드 방법](BUILDING.md)

## v0.4 · 여백과 장단

The first preset now opens with a beating gong, a pause, a breath-driven solo and a plucked reply. ENV controls the daegeum, ARP the gayageum, SEQ the jing and LFO the drone. To hear the previous arrangement, select Rhodes on ENV knob 4.

새 프로젝트의 첫 프리셋에서 징이 울리고 대금과 가야금이 차례로 들어옵니다. HOME에서는 시김새, 여백, 장단, 울림을 조절합니다. LFO 4번으로 바람을 조절하고 HOME을 누른 채 SELECT를 돌려 템포를 바꿉니다. 기존 설정을 불러왔다면 평조·계면조·메나리 중 한 선법을 선택하고 ENV의 네 번째 노브를 Sanmun으로 맞추세요. [악기 설계와 비교 음원 제작 방법](docs/SANJO-1.md#sanmun)

## v0.2 · 시김새

On the three SANJO modes, HOME knob 1 controls Sigimsae (0–100, default 65). Hold HOME and turn SELECT for tempo. The moving pad note rises into pitch, develops a delayed, irregular vibrato and falls away. The drone and bells stay steady.

평조·계면조·메나리에서 HOME의 첫 노브로 추성·농현·퇴성을 함께 조절합니다. 0은 v0.1의 음높이 움직임을 그대로 유지합니다. [비교 음원 제작 방법과 조작 안내](docs/SANJO-1.md#sigimsae)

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

## Controls · 조작

| Control | Function | 기능 |
|---|---|---|
| ALGORITHM | Select a mode | 새 Garden에서 평조 → 계면조 → 메나리 순으로 선택 |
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
- **0.7.x** Display and controls · 산수화와 정간보 기반 화면, 조작과 접근성
- **0.8** Korean landscape presets · 한국적 풍경 테마의 전용 프리셋
- **0.9–1.0** Hardware validation and distribution · 실기 검증, 설치 패키지, 웹 데모

## Development · 개발 환경

Clone with submodules. On Linux, the listening tool needs Git history including commit 9157f76, a C compiler, Python 3 and NumPy. See [BUILDING.md](BUILDING.md) for host simulator prerequisites.

```sh
git clone --recursive https://github.com/youlsaion/SANJO-1.git
cd SANJO-1
python3 tools/listen.py
sh tests/run_tests.sh
```

WAV files are written to `build/audio/`. The `main` branch tracks published previews. Work continues on `develop`.

## Credits and license

SANJO-1 is a fork of AMB-1 by Charles Vestal. See the [MPL-2.0 license](LICENSE) and [upstream attribution](LICENSING.md).

### Original AMB-1 credits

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
