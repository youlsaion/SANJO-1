# SANJO-1 v1.0.0-RC2 · 출시 전 검사 · Release checks

[펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC2.fwsc) · [SHA-256](../firmware/sanjo-1.0.0-RC2.fwsc.sha256) · [설치와 복구 · Installation and recovery](GUIDE.md) · [PDF](SANJO-1-1.0.0-RC2.pdf) · [메뉴 · Menus](RC1H.md)

RC2는 RC1H와 같은 음원, 배경 움직임과 메뉴를 사용합니다. 이번 변경은 출시 전 검사와 재현 절차에 집중했습니다. **FM-1에는 설치하지 않았습니다.** 장시간 TOUR 시뮬레이션은 중단했고 8시간 실기 검사는 미완료입니다.

**EN** · RC2 retains RC1H audio, animation and menus. This candidate adds release checks and reproducible procedures. No FM-1 was flashed. The extended simulation was stopped and the eight-hour device test is pending.

## FM-1에서 확인할 항목 · Hardware checklist

1. 필요한 설정은 SAVE로 저장합니다. [안내서](GUIDE.md)대로 해시를 대조하고 설치합니다. 재부팅까지 전원과 USB를 유지하고 HOME에서 GLO를 세 번 눌러 SETUP의 **1.0.0-RC2**를 확인합니다.
2. SEL+K4를 OFF, SEL+K1을 ORDER로 맞춥니다. MASTER를 낮춘 뒤 HOME에서 SEL+PLAY로 TOUR를 시작하고 시각을 적습니다. 재생 중에는 정지와 Freeze를 피합니다.
3. 8시간 이상 지난 뒤에도 곡이 바뀌는지 확인합니다. 끊김, 큰 잡음, 출력 고착, 재부팅의 목표는 각각 0회입니다. 문제가 생기면 경과 시간, 직전·현재 곡, 설정과 증상을 적습니다. 해무의 잡음과 궁→우중→월하 전환을 우선 확인합니다.
4. 별도 검사에서 USB로 아홉 곡을 녹음하고 최대 이펙트와 곡 전환 중 SETUP의 CPU 최고치와 여유를 기록합니다. 100회 이상 빠른 곡 이동 후 정상 재생, 저장·재부팅, USB 재연결, MIDI, Freeze와 Panic도 확인합니다. 실기 업데이트 복구는 아직 검증하지 않았습니다.

**EN** · Save wanted edits, compare the checksum and follow the guide. Keep power and USB connected through restart. Press GLO three times from HOME to verify RC2. Set SEL+K4 to OFF and SEL+K1 to ORDER. Start at low MASTER with SEL+PLAY and note the time. Avoid pauses and Freeze. After at least eight hours confirm continued changes and zero dropouts, bursts, stuck output or restarts. Log elapsed time, adjacent titles, settings and symptoms, especially Sea Mist and the transitions around Night Rain.

**EN** · Separately record all nine over USB, log peak CPU and headroom at maximum effects and transitions, and verify playback after 100 or more rapid changes. Check persistence, USB reconnection, MIDI, Freeze and Panic on hardware. Physical recovery remains unverified.

## 호스트 결과 · Host results

- 깨끗한 로컬 복제본 `5f89f77`, base `97bb325`, bsp `7a9d4da`에서 두 번 빌드했습니다. 빌드 `E1868924`, 622,073바이트, SHA-256 `9772c746b4561994474cb0d488b1b4d31b36f967f7d39ab134e0bb104288613c`가 일치했습니다.
- 호스트 검사 34개와 별도 웹 에뮬레이터 검사를 통과했습니다. 9곡 × 128개 시드 × 2,048틱으로 악구와 전개 경계를 확인했습니다. 시계 가속과 부분 렌더링을 사용했습니다.
- DSP 전환 108회 중 처음 8회 이후부터 새 곡의 에코, 시간, 리버브, 크기를 최대로 설정했습니다. 리셋 경계의 최대 샘플 차이는 0.061443 FS입니다. 호스트 CPU 시간은 일반 구간 1.233%, 전환 구간 1.169%로 재생 시간과 비교한 평균입니다. 실기 처리 여유는 이 값으로 계산할 수 없습니다.
- 별도로 PRESET을 108회 돌리고 매번 150ms 대기한 뒤 곡 번호와 재생 상태를 확인했습니다. 마지막 산문 20초 피크는 −14.2 dBFS, 저장 쓰기는 0회였습니다.

**EN** · Two builds from a clean local clone matched byte for byte. All 34 host checks and separate web tests passed. The accelerated 1,152-seed test samples audio around musical boundaries. The DSP test covered 108 transitions with maximum effects on the last 100 incoming selections. CPU times are host averages relative to playback duration, not device headroom. A separate 108-turn PRESET test checked every destination and playback after 150 ms waits, ending with a 20-second peak of −14.2 dBFS and no storage writes.

v0.8.23의 형식 11 구조를 재현한 합성 데이터로 아홉 슬롯의 여백, 튜닝, MIDI 출력 설정과 저장 후 재부팅을 확인했습니다. 실제 구형 기기에서 추출한 데이터는 사용하지 않았습니다. 가상 USB 세션은 1→0→2로 바뀌었습니다. MIDI 시작·클록·정지, Freeze 해제, Panic 후 정지와 재생을 확인했습니다. Panic 10초 뒤 1초간 피크는 −77.9 dBFS였습니다.

**EN** · A synthetic format-11 fixture based on v0.8.23 checked all nine Yeobaek slots, tuning, MIDI output and save/reboot. No real upgrade dump was used. Virtual USB reconnect, MIDI transport and clock, Freeze and Panic passed. The one-second peak ten seconds after Panic was −77.9 dBFS, followed by successful playback.

가상 플래시에서 두 번째 섹터 삭제 후 쓰기 실패를 주입했습니다. 실패 보고, 부팅 영역과 재시도 표시 보존, 재시도 성공, 앱 영역 일치와 재설치 시 추가 삭제 0회를 확인했습니다. 이 검사는 전원 차단 실험과 다릅니다.

**EN** · Simulated programming failure after the second sector erase preserved the boot area and retry marker. Retry completed with matching application bytes and reinstall required no further erases. Power loss was not tested.

## 음량 · Levels

공장 편성으로 44.1 kHz 스테레오를 시드 101과 2849에서 각각 300초씩 렌더링했습니다. I는 통합 음량, S는 I−10 LUFS 이상인 3초 구간의 중앙값입니다. 최고치는 두 연주 중 큰 True Peak입니다. 마지막 열은 시드 101의 자연음 단독 렌더와 전체 렌더 사이의 RMS 차이입니다. 악기를 끄면 악구 선택도 바뀔 수 있어 대략적인 비교에만 씁니다. [측정값 27개](RC2-levels.csv)

**EN** · Each factory scene ran for 300 seconds at 44.1 kHz stereo per seed (101 / 2849). I is integrated loudness, S the median short-term value above I−10 LUFS, and TP the higher true peak. The final column compares nature-only and full RMS at seed 101. Muting voices can alter phrasing, so this is an estimate. The CSV includes all 27 renders.

| 작품 · Piece | I (LUFS) | S (LUFS) | TP (dBTP) | 자연음 · Air Δ (dB) |
|---|---:|---:|---:|---:|
| 산문 Mountain Temple | -19.7 / -20.6 | -19.9 / -21.9 | -3.7 | -21.6 |
| 강산 Winding River | -19.2 / -19.3 | -19.5 / -19.6 | -7.8 | -17.9 |
| 설경 Winter Lights | -22.1 / -22.6 | -23.7 / -24.9 | -2.5 | -3.0 |
| 해무 Sea Mist | -21.1 / -21.1 | -21.4 / -21.2 | -9.6 | -9.6 |
| 궁 Royal Palace | -19.7 / -20.5 | -20.5 / -21.2 | -4.9 | -32.0 |
| 우중 Night Rain | -20.8 / -19.9 | -20.4 / -19.7 | -2.0 | -14.5 |
| 월하 Moonlight | -18.6 / -18.6 | -20.7 / -20.7 | -3.4 | -31.3 |
| 죽림 Bamboo Grove | -18.8 / -18.7 | -19.2 / -19.1 | -4.8 | -16.2 |
| 서울 Seoul | -19.8 / -20.1 | -21.8 / -22.1 | -2.3 | -26.9 |

설경은 통합 음량이 가장 낮지만 피크가 −2.5 dBTP입니다. 시드 101과 2849의 첫 1초 샘플 피크는 각각 −14.9, −13.7 dBFS이고 10초 이후 1초 피크의 중앙값은 −22.2, −25.0 dBFS입니다. 여백을 고려해 일괄 증폭하지 않았습니다. 해무 두 연주에서 클리핑은 없었으나 실기 잡음 여부는 별도 확인이 필요합니다.

**EN** · Winter Lights has low integrated loudness but reaches −2.5 dBTP. First-second sample peaks were −14.9 and −13.7 dBFS, versus median one-second peaks of −22.2 and −25.0 after ten seconds. Gain was left unchanged. Neither Sea Mist render clipped. Device noise remains a separate check.

## 수학 라이브러리 · Math library

원본 `base/include/fastmath.h:58`에서 UBSan이 음수 −6의 왼쪽 시프트를 보고했습니다. 임시 검사 사본만 `b.u += (uint32_t)n << 23;`으로 바꾸고 ASan·UBSan과 부동소수점 변환 검사로 bridge, take, sanjo 테스트를 통과했습니다. [기존 PCM 대조](TAKES.md)와 이번 검사는 특정 환경의 근거입니다. 하위 모듈과 배포 빌드는 원본을 사용하므로 경고는 미해결이며 정식 출시 전 상위 수정 또는 고정 버전 변경을 검토합니다.

**EN** · UBSan reproduced a negative shift in the pinned upstream header. Only a temporary unsigned-shift copy passed the three strict sanitizer suites. The earlier PCM comparison and these runs are environment-specific. The release candidate retains the upstream code and the warning remains open for review before stable release.

## 재현 · Reproduce

[빌드 환경](../BUILDING.md)에서 아래 순서로 실행합니다. 음량 분석에는 NumPy와 FFmpeg가 필요하며 원시 오디오 약 2.86 GB를 로컬에 생성합니다. 웹 검사는 Emscripten과 Node.js가 필요합니다.

**EN** · Use the linked build environment. Level analysis requires NumPy and FFmpeg and writes about 2.86 GB of local PCM. Web tests require Emscripten and Node.js.

```sh
git submodule update --init --recursive
sh build.sh --release 1.0.0-RC2
SANJO_PACKAGE=app/build/sanjo-1.0.0-RC2.fwsc sh tests/run_tests.sh
sh tests/rc2_rapid.sh
sh tools/rc2_render.sh
python3 tools/rc2_levels.py build/rc2
sh build.sh --web --release 1.0.0-RC2
node tests/host/emu_test.mjs app/build/emu/app.wasm
node tests/host/pages_test.mjs app/build/emu/app.wasm
```
