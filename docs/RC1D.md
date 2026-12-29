# SANJO-1 v1.0.0-RC1B–RC1D · 시험 기록 · Test report

FM-1 한 대에서 최종 변경을 확인하려면 **RC1D 한 파일**만 사용하세요. 앞 단계가 포함됩니다. 세 버전의 USB 식별자는 모두 `FM-1_531010000`입니다. SETUP의 버전과 파일별 SHA-256으로 구분합니다. 설치 전 필요한 설정을 저장하고 [설치와 복구](GUIDE.md)를 읽으세요.

**EN** · For a single FM-1 test, install only RC1D. It includes B and C. All three share the USB identity above. Check the file hash before installation and the SETUP version after boot. Save wanted settings and review the installation and recovery guide first.

| 단계 · Stage | 빌드 · Build | FM-1 | 검증 · Checksum |
|---|---|---|---|
| RC1B | `690DCB74` | [펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC1B.fwsc) | [SHA-256](../firmware/sanjo-1.0.0-RC1B.fwsc.sha256) |
| RC1C | `B07D25B0` | [펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC1C.fwsc) | [SHA-256](../firmware/sanjo-1.0.0-RC1C.fwsc.sha256) |
| RC1D | `45350520` | [펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC1D.fwsc) | [SHA-256](../firmware/sanjo-1.0.0-RC1D.fwsc.sha256) |

## RC1B · 음량 · Loudness

PC에서 tools/listen.c로 각 곡을 시드 101로 300초씩 렌더링했습니다. 44.1 kHz 스테레오 32비트 정수에 담긴 24비트 신호를 FFmpeg에서 256배로 환산하고 ebur128로 측정했습니다. RC1D 재측정값은 RC1B와 표시 정밀도에서 일치합니다.

**EN** · Each host render used seed 101 and 300 seconds per piece. Meter 44.1 kHz stereo PCM using FFmpeg with `-f s32le -ar 44100 -ac 2 -i input.pcm -af volume=256,ebur128=peak=true -f null -` to account for the 24-bit range. RC1B and RC1D agree to the displayed precision.

| 작품 · Piece | RC1A LUFS | RC1D LUFS | RC1A dBTP | RC1D dBTP |
|---|---:|---:|---:|---:|
| 산문 Sanmun | -19.7 | -19.7 | -3.7 | -3.7 |
| 강산 River | -18.3 | -19.2 | -7.7 | -8.5 |
| 설경 Snow | -24.6 | -22.1 | -4.1 | -2.5 |
| 해무 Sea | -23.2 | -21.1 | -11.6 | -9.7 |
| 궁 Palace | -20.0 | -19.7 | -5.2 | -4.9 |
| 우중 Rain | -21.2 | -20.9 | -1.2 | -1.9 |
| 월하 Moon | -16.4 | -18.6 | -2.6 | -4.2 |
| 죽림 Bamboo | -17.1 | -18.8 | -3.6 | -4.8 |
| 서울 Seoul | -19.6 | -19.8 | -2.0 | -2.3 |

곡간 통합 음량 범위가 8.2 LU에서 3.5 LU로 좁아졌습니다. 좌우 샘플 피크를 함께 낮추고 비정상 수치가 들어오면 음소거합니다. 정상 신호 250 ms 후 20 ms에 걸쳐 복귀합니다. 다른 시드나 실기 아날로그 출력의 최대치는 달라질 수 있습니다.

**EN** · Integrated spread fell from 8.2 to 3.5 LU. Linked sample limiting preserves stereo balance. Invalid samples mute both channels until 250 ms of valid input, then gain recovers over 20 ms. True peaks may differ with other seeds or hardware.

## RC1C · 긴 연주 · Long listening

Evolve를 올리고 SEL + EDIT로 시작하세요. 약 5분마다 여섯 편성 순서 중 최근 두 순서를 피하고 악구 경계에서 바꿉니다. 9곡 × 128개 시드별로 5분 경계를 12차례 가속 통과해 재선택 방지와 다섯 구간 도달을 검사했습니다. TOUR는 5분 뒤 악구 끝 또는 늦어도 9분 54초에 감쇠를 시작합니다. 자연음과 잔향을 유지하며 앞곡 6초, 다음 곡 4초로 전환합니다.

**EN** · Raise Evolve and press SEL + EDIT. Every five minutes, select one of six arrangements excluding the last two, with changes latched between phrases. Twelve accelerated wraps per piece and seed checked history and section coverage across 9 × 128 cases. TOUR starts fading at a phrase ending after five minutes or by 9:54, carrying ambience through six seconds out and four in.

## RC1D · 화면과 취침 · Display and sleep

아홉 풍경의 움직임을 400 ms마다 갱신합니다. REC 고정, 정지, 감광 중에는 풍경의 움직임을 멈춥니다. SEL + K4로 OFF 또는 15·30·60·90·120분을 선택합니다. 정지·고정 시간도 포함하며 저장하지 않습니다. 15분 모의 순회에서 마지막 30초 감쇠 구간 진입, 정지, 순회 종료, 감광과 PLAY 복귀를 검사했습니다.

**EN** · The scene motion updates every 400 ms and pauses when frozen, stopped or dimmed. Hold SEL and turn K4 for OFF or 15/30/60/90/120 minutes. The timer includes paused and frozen time and is never saved. A simulated 15-minute tour checked the final 30-second fade interval, stop, tour exit, dimming and PLAY wake.

## RC2 전 확인 · Before RC2

RC1D 호스트 검사 31개, 별도 웹 에뮬레이터 아홉 작품 조작, 패키지와 로더 검사를 통과했습니다. [기존 설정 점검표](RC1A.md)도 적용됩니다. FM-1에는 설치하지 않았습니다. 입력 모니터링을 끄고 MASTER를 낮게 시작하세요. 실기에서 동일한 MASTER로 아홉 곡 USB 음량과 해무 잡음, 전환 시 끊김, 서울 화면의 CPU 사용률, 장시간 연주와 취침 복귀를 기록한 뒤 RC2를 판단하세요.

**EN** · All 31 RC1D host checks, separate web controls for nine pieces, package and loader checks passed. The RC1A settings checklist still applies. Hardware remains untested. Disable monitoring and start with low MASTER. Before RC2, record USB levels at a fixed setting, listen for Sea noise and transition gaps, and check Seoul CPU load, extended playback and sleep recovery on FM-1.
