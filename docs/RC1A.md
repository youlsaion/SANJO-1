# SANJO-1 v1.0.0-RC1A · 실기 점검표 · Hardware checklist

[펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC1A.fwsc) · [SHA-256](../firmware/sanjo-1.0.0-RC1A.fwsc.sha256) · [설치와 복구 · Installation and recovery](GUIDE.md) · [PDF](SANJO-1-1.0.0-RC1A.pdf)

## 설치 전후 · Before and after installation

1. 필요한 설정은 기록하고 SAVE를 짧게 누릅니다. MASTER를 낮추고 헤드폰과 외부 스피커를 분리합니다. 컴퓨터의 USB 입력 모니터링도 끕니다.
2. 파일 크기 622,073바이트와 SHA-256을 확인합니다. FM-1 한 대만 연결하고 [설치 절차](GUIDE.md)를 따릅니다. 재시작할 때까지 전원과 USB를 유지합니다.
3. SELECT로 SETUP에 가서 **1.0.0-RC1A**를 확인합니다. RC1과 USB ID가 같습니다. 낮은 음량에서 신호가 정상인지 확인한 뒤 청취합니다. 이상 출력이 생기면 즉시 음량을 낮추고 재생을 중단합니다.

**EN** · Record settings and tap SAVE. Lower MASTER, disconnect headphones and speakers, and disable USB monitoring. Check size and SHA-256, connect only the target FM-1 and follow the guide. Maintain USB and power through restart. Verify 1.0.0-RC1A in SETUP because RC1 shares the USB ID. Start low and stop playback if output is abnormal.

| 항목 · Item | 값 · Value |
|---|---|
| Build | `37675A7F` |
| USB | `FM-1_531010000` |
| SHA-256 | `332080c2a50c4ad94f782774ef4c525059d7fa64c67d94a93b9341552d705b14` |

## 저장된 곡 · Saved pieces

처음 불러올 때 강산·궁·월하의 이전 기본 설정과 일치하는 곡만 갱신합니다. 조율과 MIDI 전역값은 비교에서 제외합니다. 한 항목이라도 다르면 강산이 84 BPM으로 남거나 궁·월하의 관악기 음량이 0일 수 있습니다. 설정을 보존하려면 HOME을 누르고 SELECT를 돌려 강산을 66 BPM으로 맞추고, 궁과 월하에서는 ENV 페이지 K1을 각각 26과 24로 맞춥니다. 다른 설정은 그대로 두세요.

**EN** · Only matching previous factory recipes migrate on first load. Global tune and MIDI are ignored. Edited slots can retain 84 BPM or muted winds. To preserve other edits, hold HOME and turn SELECT for River at 66 BPM. Use ENV K1 for Palace at 26 and Moon at 24.

현재 곡의 편집을 모두 버리고 새 기본값을 들어볼 때만 SAVE를 1.5초간 누릅니다. 결과를 남길 때는 SAVE를 짧게 누릅니다. 이전 버전으로 돌아갈 계획이라면 중요한 값을 따로 기록하세요.

**EN** · Hold SAVE for 1.5 seconds only to discard current-piece edits and audition factory values. Tap SAVE to persist. Keep separate notes if you plan to downgrade.

## 듣는 순서 · Listening pass

첫 점검은 강산을 5분간 듣고 해무의 USB 출력을 확인한 뒤 궁과 월하로 넘어갑니다. SEL을 누르고 K2로 Evolve를 0보다 크게 설정한 뒤 SEL + EDIT로 새 연주를 시작합니다. 약 5분 단위로 다섯 구간을 지나며 다음 구간은 악구 경계에서 시작합니다. 구간 순서와 시간은 연주마다 달라질 수 있습니다. TOUR의 곡 이동은 별도로 약 5~10분입니다.

**EN** · Start with five minutes of River, check Sea over USB, then try Palace and Moon. Set Evolve above zero with SEL + K2 and begin a take with SEL + EDIT. Five sections unfold over roughly five minutes, changing at phrase boundaries. Timing and order can vary. TOUR changes pieces separately after about 5–10 minutes.

| 작품 | 확인할 변화 | Listen for |
|---|---|---|
| 강산 · River | 66 BPM, 12개 악구 중 최근 두 악구를 피하며 독주와 쉼을 교대 | Slower solos and rests, avoiding the two most recent phrases |
| 산문 · Sanmun | 징과 첫 문답 뒤 관악·현악 독주와 합주 | Solos and ensemble after the opening exchange |
| 해무 · Sea | 생황의 긴 호흡과 물결 사이의 쉼, 다른 곡으로 이동한 뒤 출력 정상 여부 | Mouth organ rests and clean output after switching away |
| 궁 · Palace | 편종과 편경 사이 관악기 진입 | Winds joining bronze and stone chimes |
| 월하 · Moon | 가야금 연튕김 뒤 간헐적 대금 응답 | Occasional flute after a zither roll |
| 죽림 · Bamboo | 잎새 바람에 따라 대금이 일찍 쉬는지 확인 | Shorter phrases during gusts |
| 우중 · Rain | 비가 강해질 때 거문고의 긴 쉼 | Longer rests under heavy rain |
| 설경 · Snow | 풍경과 드문 발현, 중후반 두 음의 응답 | Sparse plucks and a two-note reply |
| 서울 · Seoul | 세마치 합주와 한 악기만 남는 골목의 대비 | Lively exchanges alternating with solos |

## 검증 범위 · Verification scope

아홉 배경은 각각 240×140픽셀, 64색입니다. 호스트에서 30개 검사와 작품당 128개 시드, 시드당 2,048틱의 구간 전환 검사를 통과했습니다. 시계 값을 이동한 검사이므로 장시간 실기 재생 결과와 구분합니다. WebAssembly에서 아홉 곡과 조작을 확인했습니다. PC에서 이전·개선 연주를 같은 시드 101로 각 5분씩 렌더링했으며 강산은 승인된 시안과 WAV가 일치합니다.

**EN** · Nine 240×140 backgrounds use 64 colors each. Thirty host checks passed, including 128 seeds per piece at 2,048 ticks each with simulated clock jumps. WebAssembly controls and nine pieces passed. Five-minute before/after PC renders used seed 101. River matched the approved WAV exactly.

공용 라이브러리의 `base/include/fastmath.h:58` 음수 왼쪽 시프트 경고는 미해결입니다. 추가 검사에서 해당 시프트 검사를 제외하고 배열 경계 검사를 통과했습니다. 실기 CPU, USB 녹음, 빠른 전환, 복구, 8시간 연속 TOUR는 [RC2 점검](../ROADMAP.md)에 남아 있습니다.

**EN** · The upstream negative left shift at the line above remains open. Additional bounds tests passed with shift-base checks excluded. Hardware CPU, USB capture, rapid changes, recovery and an eight-hour TOUR remain pending for RC2.

| 기록 · Record | 결과 · Result |
|---|---|
| 빌드 / 작품 / 경과 시간 · Build / scene / elapsed | |
| MASTER / Evolve / TOUR / 저장 상태 · Settings and saved state | |
| USB 피크 / CPU 최고치 · USB peak / peak CPU | |
| 증상 / 직전 조작 / 재현 횟수 · Symptom / actions / repeats | |
