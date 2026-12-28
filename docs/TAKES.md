# 새 연주 · New Take · v0.9.0–v0.9.6

정식판은 [v0.8.23](RELEASE-0.8.23.md)입니다. 아래 일곱 단계는 하나의 개발판 v0.9.6에 합쳤습니다. FM-1에는 정식판을 유지했습니다.

**EN** · [v0.8.23](RELEASE-0.8.23.md) remains the stable version on the FM-1. The seven stages below are integrated into one development build, v0.9.6.

## 연주 방법 · Playing

SEL을 누른 채 K2를 돌려 Evolve를 정하고 EDIT를 짧게 눌러 새 연주를 시작합니다. EDIT를 먼저 놓고 SEL을 놓습니다. SAVE를 짧게 누르면 현재 설정을 저장합니다. 1.5초 이상 누르면 현재 곡이 초기화됩니다. 번호는 전원을 켠 뒤 직접 요청한 새 연주의 횟수이며 재현용 시드가 아닙니다.

**EN** · Hold SEL, turn K2 for Evolve and tap EDIT for a fresh take. Release EDIT before SEL. Tap SAVE for settings. Holding it for 1.5 s resets the piece. The counter tracks manual requests since boot and is not a replay seed.

Evolve는 0~100입니다. 원래의 악구 변형 확률과 새 변주에 함께 쓰입니다. 0에서 새로 시작하면 기존 도입부를 사용합니다. 미세한 타이밍과 음색 변화는 남습니다. 연주 성격과 도입부를 다시 선택하려면 값을 바꾼 뒤 SEL + EDIT를 누릅니다. 기존 작품별 초기값과 저장 형식 11을 유지했습니다.

**EN** · Evolve (0–100) affects the existing phrase probabilities and new variations. At zero, restarting uses the original opening with its minor timing and timbre fluctuations. Press SEL + EDIT after changing the value to refresh the entire plan. Original per-piece defaults and save format 11 are retained.

## 개발 단계 · Stages

| 버전 | 구현 | English |
|---|---|---|
| 0.9.0 | 작품별 가중치를 둔 다섯 연주 성격, 도입부 네 유형, 선율·활·자연음 난수 분리 | Five weighted characters and four opening plans with separate composition, bow and ambience generators |
| 0.9.1 | 선법별 중간 음 변형과 악구 단위 길이 변화. 메나리·육자배기의 끝 두 음 보호 | Modal turns and phrasing with protected final pairs in Menari and Yukja |
| 0.9.2 | 최근 세 음의 음계상 위치를 기억해 인용·반대 방향 응답·생략 선택 | Recall up to three degrees for echoes, reflected replies or silence |
| 0.9.3 | 연주 시간 5분에 걸쳐 상승·두 번의 절정·정적·감쇠 곡선을 적용. 다음 구간에서는 다른 곡선으로 연결 | Four five-minute arcs control space, ornament, reply and density. The next section uses a different arc |
| 0.9.4 | 바람·물살·풍경과 연주 연결 | Couple gusts, water and chime events to playing |
| 0.9.5 | SEL + K2, SEL + EDIT, 곡별 직전 도입 유형 기억 | Evolve, New Take and per-piece opening history |
| 0.9.6 | 해무 파도 위상과 간격 변화, 범위 검사, 시드 재현, 한 시간 PC 투어 | Sea wave timing and phase, bounds checks, repeatability and one-hour PC tour |

도입 유형에는 같은 악기로 시작하는 경우도 있습니다. Evolve가 30 미만이면 원래 도입을 선택할 수 있습니다. 같은 유형을 피하는 기록은 전원을 끄면 지워집니다. 투어는 기존처럼 5분 뒤 악구가 끝날 때 넘어가며 9분 58초에 강제 감쇠를 시작합니다.

**EN** · Distinct openings can share the same first instrument. Below 30 the original opening can recur. History clears on power-off. Tour still waits for a phrase ending after five minutes and forces a fade at 9:58.

## 비교 청취 · Listening

산문 비교본은 0:00 정식판, 0:20 대금, 0:40 징, 1:00 가야금 도입 순입니다. 강산은 피리와 대금의 순서, 설경은 풍경과 첫 발현 사이의 간격, 해무는 파도의 위치와 아쟁의 활, 궁은 종과 돌의 응답을 비교하세요. 우중에서는 물살과 쉼, 월하에서는 첫 연튕김, 죽림에서는 숨과 하행선, 서울에서는 문답이 끼어드는 시점이 달라집니다.

**EN** · The Sanmun comparison plays the stable release, flute, gong and pluck openings at 20-second intervals. Listen for the first wind in River, space in Snow, surf and bow in Sea, bell replies in Palace, rain pauses, Moon rolls, Bamboo descents and the timing of Seoul exchanges.

## 재현과 검증 · Reproduction and validation

Linux에서 C 컴파일러, Python 3, NumPy와 하위 모듈이 필요합니다. [빌드 안내](../BUILDING.md)에 따라 호스트를 빌드한 뒤 실행합니다. 렌더링은 기기에 쓰지 않습니다.

**EN** · Use Linux with a C compiler, Python 3, NumPy and the submodules. Follow the [build guide](../BUILDING.md) for the host. These commands do not write to hardware.

```sh
python3 tools/render_takes.py
sh build.sh --host
sh tools/tour_soak.sh
```

90초 스테레오 WAV는 build/takes에 생성됩니다. 산문은 시드 101, 17912, 55244, 2849, 41879를, 나머지는 101, 2849, 17912를 사용합니다. 같은 빌드에서 새 프로세스로 시작하고 같은 설정과 시드를 써야 합니다. 시드 101의 산문은 두 번의 렌더링이 바이트 단위로 같았습니다.

**EN** · Find 90-second stereo files in build/takes. Use the seeds above, the same build, settings and a fresh process. Two Sanmun renders with seed 101 had identical PCM.

최종 29개 음원에서 최고 피크는 −1.73 dBFS였습니다. 9곡 × 128개 시드 × 1,024틱 검사에서 선법·사용자 음계 변경, 악구 이동, 도입부 반복과 전개 주기 경계를 확인했습니다. 한 시간 PC 투어 한 번에서 자동 전환 11회, 자동 저장 0회, 분별 피크 −22.2~−10.5 dBFS를 기록했습니다. 이 수치는 호스트 재생 조건에 해당합니다. FM-1의 CPU 부하, USB 출력과 장시간 안정성은 미측정입니다.

**EN** · The 29 final renders peaked at −1.73 dBFS. Stress checks covered 9 pieces × 128 seeds × 1,024 ticks including edited pools and form boundaries. One simulated hour had 11 transitions, no writes and per-minute peaks of −22.2 to −10.5 dBFS. Device CPU, USB levels and sustained stability are unmeasured.

UBSan은 외부 하위 모듈 base/include/fastmath.h 58행에서 음수의 왼쪽 시프트를 보고했습니다. 외부 원본은 유지했습니다. 검사용 임시 사본에서만 부호 없는 연산으로 바꿔 ASan·UBSan 검사를 통과했고, 아홉 작품에서 시드 101의 90초 PCM이 원본과 일치했습니다. 이 결과는 다른 컴파일러나 실기의 동작을 보장하지 않습니다.

**EN** · UBSan flagged a negative left shift at base/include/fastmath.h line 58. The upstream submodule remains unchanged. A temporary unsigned-shift copy passed strict ASan and UBSan and matched all nine 90-second seed-101 renders. This does not guarantee other compilers or hardware behave identically.
