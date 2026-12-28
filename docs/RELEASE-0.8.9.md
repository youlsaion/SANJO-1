# SANJO-1 v0.8.9 · 아홉 풍경 / Nine Scenes

[펌웨어 · Firmware](https://github.com/youlsaion/SANJO-1/releases/download/v0.8.9/sanjo-0.8.9.fwsc) · [3분 듣기 · Preview](https://github.com/youlsaion/SANJO-1/releases/download/v0.8.9/SANJO-1_v0.8.9_Preview.wav) · [아홉 곡 WAV · All tracks](https://github.com/youlsaion/SANJO-1/releases/download/v0.8.9/SANJO-1_v0.8.9_WAV.zip) · [SHA-256](https://github.com/youlsaion/SANJO-1/releases/download/v0.8.9/SHA256SUMS.txt)

월하·우중·궁·해무·설경·강산을 산문·서울·죽림과 함께 담았습니다. 월하부터 강산까지는 각각 v0.8.3~v0.8.8 개발 단계에 해당하며 이 릴리스에 통합했습니다. 작품마다 악구가 바뀌는 방식과 화면이 다릅니다.

**EN** · Moon, Rain, Palace, Sea, Snow and River join Sanmun, Seoul and Bamboo. This release combines development stages 0.8.3 through 0.8.8, each with its own phrasing and landscape.

## 듣기와 조작 · Listening and controls

산문에서 PRESETS를 왼쪽으로 돌린 칸 수와 3분 미리 듣기의 시작 시각입니다. 저장된 곡으로 시작하면 먼저 Sanmun을 찾으세요. 오른쪽으로 돌리면 Departures, Voices, Afternoon, Night Bus, Shoreline, Glass, Tides 순으로 기존 일곱 곡이 이어집니다.

**EN** · The table counts PRESETS clicks left from Sanmun and shows offsets in the preview. If another piece loads, find Sanmun first. Turn right from Sanmun for the seven legacy presets, from Departures through Tides.

| 왼쪽 칸 수 · Left | 작품 · Piece | 시작 · Start | 들을 지점 · Listen for |
|---:|---|---:|---|
| 0 | 산문 · Sanmun | 0:00 | 징 뒤에 이어지는 대금과 가야금 / Gong, flute and plucked replies |
| 1 | 서울 · Seoul | 0:20 | 짧은 세마치 문답 / Quick Semachi exchanges |
| 2 | 죽림 · Bamboo | 0:40 | 잎새 사이로 내려오는 대금 / Falling flute line and rustling leaves |
| 3 | 월하 · Moon | 1:00 | 연튕김 뒤 길게 떠는 줄 / Gayageum rolls and sustained bends |
| 4 | 우중 · Rain | 1:20 | 빗줄기가 굵어질 때 쉬는 거문고 / Geomungo rests in heavier rain |
| 5 | 궁 · Palace | 1:40 | 다른 간격으로 답하는 편종과 편경 / Bronze and stone chimes at unequal intervals |
| 6 | 해무 · Sea | 2:00 | 파도 위로 내려오는 아쟁 / Bowed descent over waves |
| 7 | 설경 · Snow | 2:20 | 처마 풍경과 드문 가야금 / Eaves chimes and sparse plucks |
| 8 | 강산 · River | 2:40 | 굿거리 위에서 피리와 대금의 교대 / Piri and daegeum trading Gutgeori phrases |

ZIP에는 곡마다 90초씩 44.1 kHz, 16비트 스테레오 WAV가 들어 있습니다. 각 곡의 상대 음량을 유지해 설경의 긴 쉼과 서울의 촘촘한 문답을 비교할 수 있습니다.

**EN** · The ZIP contains nine 90-second stereo WAVs at 44.1 kHz and 16 bits. Levels preserve the contrast between the long silences in Snow and the dense exchanges in Seoul.

## 설치 전 확인 · Before installing

업데이트 전 필요한 설정을 기록하고 SAVE를 짧게 눌러 저장하세요. 1.5초간 누르면 현재 곡이 초기화됩니다. v0.8.9는 이전 형식 9·10의 서울과 죽림을 새 위치로 옮기고 16곡을 형식 11로 저장합니다. 이전 펌웨어는 형식 11을 읽지 못합니다.

**EN** · Record important settings and tap SAVE before updating. Holding SAVE for 1.5 seconds resets the current piece. v0.8.9 migrates Seoul and, where present, Bamboo from formats 9 and 10. It saves all 16 pieces in format 11, which older firmware cannot read.

M-VAVE FM-1용 `sanjo-0.8.9.fwsc`의 SHA-256을 확인하고 [설치 안내](https://github.com/youlsaion/SANJO-1/blob/v0.8.9/BUILDING.md)를 따르세요. 재부팅이 끝날 때까지 전원과 USB를 유지하세요. 설치 후 식별자는 `FM-1_531000809`입니다.

**EN** · Check the M-VAVE FM-1 package hash, follow the [installation guide](https://github.com/youlsaion/SANJO-1/blob/v0.8.9/BUILDING.md), and keep power and USB connected through reboot. Verify the device reports `FM-1_531000809`.

```text
ab0919c03041348dcba93154aad886657696bcc1b1fbbb3ae44ee24a970ea743  sanjo-0.8.9.fwsc
```

FM-1용 패키지 빌드, 업데이트 모의 검사, 저장 형식 이전, 화면과 DSP 테스트, 웹 앱과 에뮬레이터의 WebAssembly 검사를 통과했습니다. 음원은 PC에서 펌웨어 DSP로 렌더링했습니다. v0.8.9의 실기 플래시, USB 녹음, 장시간 CPU 측정은 남아 있습니다.

**EN** · The FM-1 build, simulated update, save migration, display and DSP tests, and WebAssembly checks for the web app and emulator passed. Audio is rendered by the host DSP. Flashing v0.8.9 on hardware, USB capture and sustained CPU measurements are pending.

[사용 설명서 · Manual](https://github.com/youlsaion/SANJO-1/blob/v0.8.9/docs/MANUAL.md) · [소스 · Source](https://github.com/youlsaion/SANJO-1/tree/v0.8.9) · [라이선스 · Credits](https://github.com/youlsaion/SANJO-1/blob/v0.8.9/LICENSING.md)
