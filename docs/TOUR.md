# 자동 순회 · TOUR

RC1F에서 화면은 1.28초, 자연음은 약 5초에 걸쳐 전환됩니다. 수동 이동 시 악기 소리는 약 160ms 동안 줄고 다음 곡은 240ms 동안 커집니다. 연속 이동이나 재생 조작이 들어오면 대기 시간을 줄입니다. [RC1F 검증 기록](RC1F.md)을 참고하세요.

**EN** · RC1F dissolves the image over 1.28 seconds and blends ambience for about five seconds. Manual skips fade instruments out over 160 ms and in over 240 ms. Further skips or transport input shorten the wait.

RC1C부터 자동 전환에 6초 감쇠와 4초 상승을 적용합니다. 자연음과 잔향은 이어집니다. 아래는 이전 버전의 기록입니다. [최신 사용법](GUIDE.md)과 [검사 기록](RC1D.md)을 참고하세요.

**EN** · Since RC1C, automatic changes fade out over six seconds and in over four while ambience and effects continue. The notes below are historical. See the current guide and test report above.

## v0.9.8–0.9.9 · 전환과 투어 · Transitions and tours

[v0.9.9 개발판](../firmware/sanjo-0.9.9.fwsc)과 [SHA-256](../firmware/sanjo-0.9.9.fwsc.sha256)은 FM-1용입니다. 빌드 번호는 `CC237C18`, 설치 ID는 `FM-1_531000909`입니다. 설치 전 [사용 설명서](MANUAL.md)를 읽고 필요한 설정을 저장하세요.

**EN** · This FM-1 development package has build ID `CC237C18` and identity `FM-1_531000909`. Check the linked digest, read the manual and save wanted edits before installation.

## 연주의 연속성 · Continuity

곡 이동이나 새 연주 때 직접음은 20 ms에 걸쳐 줄이고 다음 연주를 약 12 ms에 걸쳐 엽니다. TOUR는 기존 2초 마무리 동안 직접음을 줄입니다. 자연음 발생기와 잔향의 좌우 필터, 에코와 리버브를 이어 쓰므로 두 곡의 합성기를 동시에 돌리지 않습니다.

**EN** · Live changes taper the dry signal over 20 ms and reopen it over roughly 12 ms. The tour also has a two-second ending. The field, stereo return filter, echo and plate remain active across changes using one synthesis engine.

Evolve를 올리면 79초 주기의 완만한 움직임이 대금의 청, 가야금 발현 위치, 아쟁 활 압력과 징의 밝기·감쇠에 반영됩니다. 0에서는 이 변화가 멈춥니다. 노브에 저장된 값은 바뀌지 않습니다.

**EN** · Evolve scales a slow 79-second variation in flute membrane, pluck position, bow pressure and gong brightness and decay. Zero removes the variation. Stored knob values stay intact.

## 조작 · Controls

SEL + PLAY로 투어를 켜고 SEL + K1으로 ORDER, SHUFFLE, SINGLE을 고릅니다. SEL + K2는 Evolve, SEL + K3는 5분 후 화면 어둡게 하기입니다. SAVE를 짧게 누르면 순서와 화면 설정은 저장되고 재부팅하면 투어는 꺼집니다. [자세한 조작법](MANUAL.md)

**EN** · Toggle tours with SEL + PLAY. Hold SEL and use K1 for order, K2 for Evolve or K3 for idle dimming. Tap SAVE to store order and dimming. Reboot leaves the tour off.

## PC 검증 · PC validation

| 검사 · Test | 결과 | English |
|---|---|---|
| 수동 전환 · Manual | OCT 양방향, PRESETS, NEW TAKE를 아홉 작품에서 녹음. 피크 −11.49 dBFS | All nine pieces, both OCT directions, PRESETS and NEW TAKE |
| TOUR | 60분에 11회 전환. 서울 → 산문 포함. 피크 −10.46 dBFS | 11 changes in one hour including Seoul to Sanmun |
| 산문 · Sanmun | 약 31분 연속 렌더링. 피크 −13.42 dBFS | About 31 minutes of uninterrupted playback |
| SHUFFLE | 시작점 9개 × 100바퀴. 바퀴 내 중복과 경계 연속 재생 없음 | 900 cycles, no duplicates or adjacent repeats |
| CPU | PC에서 90회 측정. 평상시 실시간의 1.219%, 전환 구간 1.180% | Host render time relative to audio duration. Small differences include timing noise |
| 메모리 · Memory | 정적 RAM 73,876 / 98,304 B, 오디오 풀 332,208 / 344,064 B | Static RAM and pool from the device linker |

세 녹음에서 1초 단위로 확인한 완전 무음 구간은 없었습니다. 별도 고정 조건에서 전환 직전과 직후 한 샘플의 차이는 좌우 필터 상태를 유지하면서 최대 0.1274에서 0.0304 FS로 줄었습니다. 이는 녹음 전체의 음량이나 청감상 클릭 여부를 뜻하지 않습니다.

**EN** · No complete one-second block was silent. In a separate deterministic test the largest adjacent-sample step at the reset dropped from 0.1274 to 0.0304 FS after preserving the stereo filter. This is neither an overall peak nor a listening assessment.

호스트를 빌드한 뒤 저장소 루트에서 아래 명령을 실행합니다. 두 번째 명령은 약 1 GB의 WAV와 로그를 로컬에 만듭니다. 실기 CPU, USB 출력, 실제 장시간 청취 피로도는 아직 확인하지 않았습니다.

**EN** · After building the host, run these commands from the repository root. The second writes about 1 GB of local WAVs and logs. Device CPU, USB output and extended listening fatigue remain unverified.

```sh
sh tests/run_tests.sh
sh tools/record_transitions.sh
```
