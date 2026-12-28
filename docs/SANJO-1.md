# SANJO-1 · 산조-1

<img src="img/sanjo-1.png" width="360" alt="창호 그림자가 드리운 마루 위의 가야금과 징, 관악기, SANJO-1">

M-VAVE FM-1을 위한 생성형 국악 앰비언트 펌웨어 개발 기록

**첫 소리의 목표**는 징을 한 번 친 뒤 그 울림 속에서 대금 한 음이 생겨나고, 그 음이 가라앉은 자리에 가야금이 짧게 답하는 것이다. 전원을 켜면 스스로 연주한다. 연주자는 음을 고르고, 호흡의 길이와 시김새의 깊이를 바꾼다.

**EN** · SANJO-1 is generative Korean ambient firmware for the M-VAVE FM-1. Start with [the controls](#landscape), [call and response](#dialogue) or [the roadmap](#roadmap). The earlier sections describe historical builds. For each comparison, check out that version before running its scripts.

## 청취 기준 · Listening reference

사용자가 제공한 약 2분 39초의 `mist_over_the_temple_gate.mp3`를 듣고 나눈 구간이다. 악기명은 들리는 질감을 옮길 합성 파트의 이름이다. 음원은 로컬 청취용으로 두고 펌웨어에는 합성 엔진만 넣는다.

**EN** · The opening of *Mist Over the Temple Gate* inspired a low gong, a distant flute and a plucked reply. The reference grows denser, rises into a high register and thins to ambience. Sanmun varies the timing on each pass. The recording served as a listening reference only.

| 구간 | 들리는 변화 | 기본 프리셋 ‘산문’의 설계 |
|---|---|---|
| 0:00–0:30 | 낮은 금속 울림이 먼저 공간을 열고, 가는 환경음과 짧은 뜯는 소리가 드러난다. | 징을 먼저 발음한다. 긴 꼬리 위로 바람을 낮게 깔고 첫 응답을 늦춘다. |
| 0:30–1:05 | 관악기 같은 한 선율이 앞으로 나오고 긴 음 끝에서 떨림이 또렷해진다. | 독주 한 성부에 호흡을 몰아주고 현의 응답은 문장 끝에 둔다. |
| 1:05–1:45 | 금속 타격이 공간을 다시 열고 넓은 지속음이 부풀었다가 걷힌다. | 저음 중심은 유지하고 기존 ARC로 배경의 밝기와 두께를 바꾼다. |
| 1:45–2:29 | 선율이 한 번 비었다가 높은 음역으로 크게 솟는다. | 독주 음역과 장식 빈도를 함께 높인다. 징의 빈도는 고정한다. |
| 2:29–끝 | 금속 잔향과 가느다란 환경음만 남는다. | 새 발음을 막고 잔향을 그대로 흘려보낸 뒤 다음 호흡으로 넘어간다. |

이 시간표는 청취 비교용이다. 실제 연주는 각 구간의 길이를 바꾸고, 서로 다른 길이의 루프가 계속 돌게 한다.

## AMB-1 구조와 변경 지점 · Engine architecture

분석 기준은 [포크의 9157f76](https://github.com/youlsaion/fm1-amb/tree/9157f76), fm1-base `97bb325`, felucca-bsp `7a9d4da`다. 장치 드라이버와 부트로더는 그대로 두고 앱에서 시작한다.

**EN** · The architecture review starts at AMB-1 commit `9157f76`. Follow the files below from parameter and preset storage through the DSP, panel and host tests.

| 경로 | 현재 동작 | SANJO-1 변경점 |
|---|---|---|
| [app.c](../app/app.c) · [app.h](../app/app.h) | 시작할 때 엔진 초기화 → 프로젝트 로드 → 파라미터 적용. UI와 저장 코드를 한 번에 컴파일하고 DSP는 별도 최적화한다. | 초기화 순서와 USB MIDI 출력 경계를 유지한다. |
| [project.c](../app/project.c) | 8개 곡의 설정과 음 집합을 슬롯별로 유지한다. Tune과 MIDI는 전역이다. 기존 식별자는 ENO1, 포맷은 4다. | 새 파라미터 추가 전 저장 식별자와 슬롯 크기를 정한다. 이전 데이터를 잘못 읽거나 자동 덮어쓰지 않게 시험한다. |
| [ui.c](../app/ui.c) · [words.tsv](../app/words.tsv) | 건반과 MIDI 입력으로 음을 추가·제거한다. 페이지별 노브 4개, 화면, LED, 도움말과 스크린 리더를 관리한다. | 모드와 허용음을 구별해 표시한다. 같은 음 집합이어도 다른 시김새를 선택할 수 있게 한다. |
| [amb.h](../app/dsp/amb.h) · [amb.c](../app/dsp/amb.c) | 44.1 kHz. UI 명령을 큐에 넣고 오디오 인터럽트의 en_render가 블록 시작에 처리한다. | 새 제어도 같은 큐를 쓴다. 음별 상태는 고정 배열에 두고 무거운 계산은 제어 주기로 옮긴다. |
| [host.c](../app/host.c) · [테스트](../tests/run_tests.sh) | 호스트 시나리오에서 입력, 저장, 화면과 오디오를 검사한다. | 고정 시드로 같은 구간을 뽑아 버전 간 비교한다. |
| [fm1.toml](../app/fm1.toml) · [웹 API](../web/app/amb_api.c) | 장치 패키지와 웹 앱이 엔진을 공유한다. 웹 앱은 별도 화면을 쓴다. | USB 이름·패키지 ID·배포 주소·웹 파라미터를 각각 검사한다. |

### 음 하나가 결정되는 과정 · From scale to sound

**EN** · A root-relative mask selects pitches. The engine chooses a degree, applies tuning and voices the result across independent layers. Echo, tape and plate reverb share the final mix. Sanmun later added its own phrase scheduler.

1. **허용음** — `set_mode`가 중심음 기준 12비트 마스크를 고른다. `en_pool → pool_set → scale_set`이 이를 음 목록으로 푼다. 현재 저장 검사는 중심음을 포함한 최소 세 음을 요구한다.
2. **진행** — `chord_change`는 가중치로 다음 도수를 고른다. `pad_retarget`은 화음과 네 성부의 이동을 계산하고, `bass_to`는 저음을 옮기며, `bell_note`도 현재 도수에서 출발한다. 고정 I–IV–V 진행은 없다. 이 세 경로를 함께 바꿔야 독주와 지속 저음이 독립한다. 중간에 저음을 옮기는 `P_FIFTH` 경로도 점검한다.
3. **음높이** — `P_TUNE`은 전체에 같은 배율을 곱한다. 음별 보정은 정수 음을 선택한 시점에 중심음 대비 음급으로 조회한다. 내부 합성은 `mtof(기준음 + (음별 센트 + 시김새 센트) / 100)`를 사용한다. 베이스는 보정한 목표로 미끄러지게 한다. 외부 MIDI는 우선 정수 음을 유지한다.
4. **발음** — 패드는 네 성부가 따로 호흡한다. 벨은 13·17·23·29박 루프가 6개 발음 슬롯을 공유한다. `bell_voice`에서 주파수가 결정되므로, 현을 뜯은 뒤 농현하려면 `render_bells`에서도 피치를 갱신해야 한다. 징은 긴 감쇠를 보호할 전용 슬롯을 우선 검토한다.
5. **공간** — `render_chunk`가 패드·베이스·벨·타악을 모아 에코, 테이프 루프, 플레이트 리버브에 보낸다. 여백은 발음 예약 단계에 적용한다. 이미 울리는 소리와 이펙트 버퍼는 유지한다.

<a id="roadmap"></a>

## 버전별 로드맵 · Roadmap

정식판은 [v0.8.23](RELEASE-0.8.23.md)입니다. [v0.9.0~v0.9.6 개발 기록](TAKES.md)에서 작품별 변주, 새 연주 단축키와 PC 검증 범위를 확인하세요. 실기 베타는 별도 단계로 남습니다.

**EN** · See [stable v0.8.23](RELEASE-0.8.23.md) and the [v0.9.0–v0.9.6 development log](TAKES.md) for musical changes, shortcuts and PC checks. Hardware validation remains separate.

v0.9.7에서는 해무에 생황을, 나머지 여덟 작품에 너울을 배정했습니다. [저음 편성과 음량 측정](LOW.md)을 참고하세요.

**EN** · v0.9.7 assigns saenghwang to Sea and Neoul to the other eight pieces. See [arrangements and measurements](LOW.md).

v0.9.8은 전환 중 잔향과 자연음을 이어 주고 v0.9.9는 투어 순서와 화면 옵션을 추가했습니다. [동작과 검증 기록](TOUR.md)을 참고하세요.

**EN** · v0.9.8 carries ambience across cuts. v0.9.9 adds tour order and display options. See [behavior and validation](TOUR.md).

### v0.8.9까지의 개발 이력 · Version history

**EN** · Versions 0.1–0.3 introduced modal tuning, ornamentation and the Sanmun ensemble. Versions 0.4–0.6 added phrasing, nature levels and selectable instruments. Version 0.7 introduced exchanges between players and the landscape display. Version 0.8 added Seoul and a distinct scene for each piece.

| 버전 | 들려줄 변화 | 구현 범위 | 완료 기준 |
|---|---|---|---|
| **0.0 기반** | AMB-1 원음 확보 | 하위 저장소 고정, DSP 기준 테스트, 호스트 WAV·화면 확보, 장치 빌드 환경 점검 | 동일 시드로 기준 연주를 재현하고 기존 저장·화면 테스트 통과 |
| **0.1 선법** | 중심음은 머물고 선율만 움직인다 | 평조·계면조·메나리 초안, 음별 센트 표, 중심음 드론, 짧은 종지 규칙. EDIT는 다음 문장 요청으로 전환 | 12개 조로 옮겨도 허용음·종지 유지. 보정 0과 시험값 +10센트의 주파수 차이를 패드·현·저음에서 확인 |
| **0.2 시김새** | 한 음 안에서 표정이 바뀐다 | 대금용 한 성부에 추성 → 지연 농현 → 선택적 퇴성. 음별 역할과 Sigimsae 연결 | 같은 음을 8초씩 0·50·100으로 비교. 0에서 추가 변조가 사라지고 짧은 음에 늦은 농현이 남지 않음 |
| **0.3 산문 MVP** | 징·대금·가야금이 번갈아 등장한다 | 징의 비정수 FM과 맥놀이, 가야금의 짧은 잡음과 공명, 대금의 호흡과 청. 단순한 응답 대기 적용 | 90초 녹음에서 첫 징 뒤 10~20초 사이에 첫 독주나 현 응답. 징 꼬리가 새 발음에 잘리지 않음 |
| **[0.3.1 음색](#tuning)** | 세 악기의 질감을 다듬는다 | 징의 맥놀이, 대금의 청과 숨결, 현과 몸통 공명 | 악기별 독주와 합주 비교, 패키지 검사 |
| **[0.3.2 산조가야금](#silk)** | 현을 뜯는 순간과 나무의 울림을 살린다 | 명주실 발현, 안족 전달 필터, 몸통 공명 | 같은 여덟 음으로 단계별 음색 비교 |
| **[0.3.3 선법별 주법](#gestures)** | 음마다 다른 왼손 표현을 쓴다 | 추성·퇴성·꺾는 음 | 세 선법에서 음정 변화와 복귀 확인 |
| **[0.3.4 연튕김과 선율](#phrases)** | 짧은 가락을 중심음으로 마친다 | 두세 번 연튕김, 선법별 가락과 종지 | 밀도별 발현 횟수와 간격 확인 |
| **[0.3.5 공간감](#space)** | 세 악기의 거리감을 구분한다 | 악기별 초기 반사음, 에코와 잔향 조절 | 공간계를 끈 출력이 이전 버전과 일치 |
| **[0.4.0 여백과 장단](#breath)** | 징의 여운 뒤에 대금과 가야금이 문답한다 | Yeobaek·Baram·Jangdan·Ullim, 무박과 진양조·굿거리·세마치에서 착안한 강약 패턴, ARC 연동 | 같은 시드로 5분씩 비교해 여백을 늘릴수록 새 문장 수가 줄어듦. 정지·재개와 외부 클록에서 꼬리와 위상 확인 |
| **[0.4.1 실기 밸런스](#balance)** | 징의 중심을 안정시키고 가야금 응답을 살린다 | 저역 잔향의 좌우 차이, 대금 레벨, 가야금 여음 조정 | 같은 설정의 FM-1 USB 녹음과 고정 시드 렌더링 비교. 실기 최대 부하 시험은 남음 |
| **[0.5.0 산사의 자연음](#nature)** | 산문의 여백에 처마 끝 풍경, 계곡물, 잎새 바람이 들린다 | Baram으로 세 소리의 크기를 함께 조절한다 | 같은 연주의 PC 합주와 단독 음원 비교. Baram 0에서 v0.4.1과 평조 PCM 일치 |
| **[0.5.1 자연음 개별 조절](#courtyard)** | 산문의 자연음을 따로 조절한다 | 풍경의 되튕김과 물살, 잎새의 거리감, Nature 페이지 | 저장 형식 6 불러오기, 재부팅과 프리셋 전환, 같은 연주로 WAV 비교 |
| **[0.6.0 악기 확장과 토리](#timbre)** | 네 파트별 악기 선택 | 거문고·아쟁·피리·편종·편경, 육자배기와 메나리 | 24개 편성 호스트 테스트, 기존 평조 PCM 일치, 실기 합주 최대 관측 67% |
| **[0.6.1 악기 음색 정교화](#refine)** | 아쟁이 여백에서만 짧게 농현한다 | 거문고 타격·피리 겹서·편종·편경 조정 | 기존 편성 PCM 일치, 4개 선법과 5개 단독 음색 비교 |
| **[0.7.0 문답과 여백](#dialogue)** | 관악기와 현악기가 선율을 주고받는다 | 악구 중간 답주, 현악기 선창, 저음이 빠지는 쉼 | 첫 문답의 음계 연결과 쉼 검증, 4개 선법 비교 |
| **[0.7.1 화면과 조작](#landscape)** | 악구와 조작 상태를 한눈에 확인한다 | 산수화, 위상 격자, 노브, LED, 음성 안내 | 240×240 시뮬레이터와 두 편성 PCM 비교 통과 |
| **[0.8.0 서울](#seoul)** | 아홉 곡에 각기 다른 풍경을 배정한다 | 한강 야경과 빠른 세마치 문답 | 곡별 화면, 기존 설정 불러오기와 저장·재시작 검사 |
| **[0.8.1 타이틀](#title)** | 첫 소리와 표지를 함께 보여 준다 | 페이드, 즉시 조작, 업데이트 진행률 | 부팅 입력과 업데이트 로더 모의 검사 |
| **[0.8.2 죽림](#bamboo)** | 대금 독주와 바람 | 메나리 하행과 긴 쉼 | 선율, 화면, 서울 설정 이전 검사 |
| **[0.8.3–0.8.9 아홉 풍경](#expansion)** | 작품별 연주 규칙과 풍경 | 6곡 추가, 총 16곡 | 설정 이전, 90초씩 렌더링, 화면·업데이트 모의 검사 |

<a id="expansion"></a>

### v0.8.2–v0.8.9 국악 앰비언트 작품 확장 · New Korean ambient pieces

v0.8.3~0.8.8은 작품별 개발 단계이며 v0.8.9에 통합해 한 번에 공개합니다. 산문·서울·죽림과 새 여섯 작품에 기존 일곱 곡을 더해 총 16곡입니다. [화면과 조작](MANUAL.md#collection)

**EN** · Milestones 0.8.3–0.8.8 ship together in v0.8.9. Nine Korean pieces and seven legacy presets share one bank. [Controls](MANUAL.md#collection)

| 버전 · Version | 작품 · Piece | 음악과 화면 · Music and scene |
|---|---|---|
| **[0.8.2 죽림](#bamboo)** | Bamboo | 안개 낀 대숲에서 대금의 하행 종지와 잎새 소리 / Solo daegeum, falling cadences and leaves in mist |
| 0.8.3 월하 | Moon | 달빛 아래 정자, 가야금의 연튕김에 느린 농현으로 응답 / Gayageum rolls answered by sustained bends under moonlight |
| 0.8.4 우중 | Rain | 한옥 처마의 빗방울 밀도에 따라 쉬어 가는 거문고와 저음 / Geomungo and a low drone pause with rain on a tiled roof |
| 0.8.5 궁 | Palace | 단청과 궁궐, 편종과 편경이 서로 다른 주기로 교대 / Bronze and stone chimes alternate in a palace courtyard |
| 0.8.6 해무 | Sea | 동해의 물결에 맞춰 긴 아쟁 활과 계면조 종지 / Long ajaeng strokes and Gyemyeon cadences over waves |
| 0.8.7 설경 | Snow | 눈 덮인 산사에서 풍경의 잔향 뒤에 드문 가야금 한 음 / Sparse plucks follow fading chimes in a snowy temple |
| 0.8.8 강산 | River | 굽이진 강을 따라 굿거리로 피리와 대금이 주고받기 / Piri and daegeum exchange Gutgeori phrases along the river |
| 0.8.9 아홉 작품 통합 | Collection | 산문의 긴 호흡과 서울의 짧은 응답, 음량·전환·저장 검증 / Contrast Sanmun’s long phrases with quicker Seoul replies, balance and test the set |

FM-1용 패키지 빌드, 업데이트 모의 검사, 저장 형식 이전, 화면과 DSP 테스트, 웹 앱과 에뮬레이터의 WebAssembly 검사를 통과했습니다. 음원은 PC에서 펌웨어 DSP로 렌더링했습니다. v0.8.9의 실기 플래시, USB 녹음, 장시간 CPU 측정은 남아 있습니다.

**EN** · The FM-1 build, simulated update, save migration, display and DSP tests, and WebAssembly checks for the web app and emulator passed. Audio is rendered by the host DSP. Flashing v0.8.9 on hardware, USB capture and sustained CPU measurements are pending.

### 다음 개발 계획 · Next milestones

브랜치 정리부터 v0.9.7~v0.9.9 개발, 실기 8시간 TOUR 검사, v1.0 출시와 이후 후보까지 [루트 로드맵](../ROADMAP.md)에서 관리합니다.

**EN** · The [project roadmap](../ROADMAP.md) tracks branch preparation, v0.9.7–v0.9.9, the eight-hour hardware tour, v1.0 release checks and later ideas.

### 0.1–0.2 설계 메모 · Early design notes

선법별로 허용음, 중심음, 진행 방향, 종지 후보, 시김새 역할, 센트 보정을 따로 둔다. 아래 음은 사용자 예시를 바탕으로 한 창작용 출발점이다. 전통 조율의 표준값으로 간주하지 않는다.

**EN** · Each mode defines its own pitch set, melodic direction, cadences, ornaments and cents offsets. The initial vibrato experiment used a 0.6-second delay and 3–5 cycles per second. These are creative tuning choices.

| 프리셋 | 초기 음 재료 | 문장 규칙 |
|---|---|---|
| 평조 | G–A–C–D–E, 상대 반음 0·2·5·7·9 | G를 길게 두고 D에서 쉬거나 G로 돌아온다. |
| 계면조 | E–G–A–B–D, 상대 반음 0·3·5·7·10 | E를 받치고 긴 음 끝에만 깊은 떨림을 허용한다. |
| 메나리 | 첫 비교에서는 계면조와 같은 음 집합 | 상승 때 D를 덜 쓰고 하행 때 D를 거쳐 내려오게 해 방향 차이를 듣는다. |
| 육자배기 | 0.6에서 확정 | 떠는 음·평으로 내는 음·꺾는 음을 지정하고 꺾임의 도착음을 따로 둔다. |

농현의 첫 실험은 발음 후 0.6초 대기, 초당 3~5회, 최대 ±35센트로 시작한다. 추성은 첫 150ms, 퇴성은 끝 250ms에 배치한다. 짧은 발음에서는 구간을 줄인다. 징의 맥놀이와 중심 드론은 Sigimsae에서 제외한다. 음 집합을 건반으로 편집해 종지 후보가 빠지면 중심음으로 돌아간다.

### 조작과 시각 방향 초기안 · Panel concepts

아래 표는 초기 구상이다. 현재 기기 조작은 [v0.7.1 화면과 조작](#landscape)를 참고한다.

**EN** · These early panel concepts evolved into the current [landscape controls](#landscape). The cover remains a project illustration. The device draws its own small landscape.

| 페이지 | 노브 1 | 노브 2 | 노브 3 | 노브 4 |
|---|---|---|---|---|
| HOME | Sigimsae · 시김새 | Yeobaek · 여백 | Jangdan · 호흡 길이 | Ullim · 잔향량 |
| ENV | 대금 레벨 | 숨 길이 | 청의 밝기 | Baram · 공기음 |
| ARP | 현 레벨 | 뜯는 강도 | 몸통 울림 | 음역 |
| SEQ | 징 레벨 | 맥놀이 | 감쇠 | 장단 유형 |

HOME의 기존 템포 조작은 HOME+SELECT에 남긴다. ALGORITHM은 선법, PRESETS는 장면을 고른다. 여백을 오른쪽으로 돌리면 응답 대기 시간이 길어지고 새 문장을 건너뛸 확률이 커진다. Baram을 0으로 두면 환경음도 완전히 사라진다.

새 [타이틀 그림](img/sanjo-1.png)에서 오른쪽 아래 표시를 지운 편집본을 표지로 사용한다. 기기에서는 어두운 마루와 밝은 창호 그림자의 대비, 오른쪽 위 징, 중앙 SANJO-1 글자를 우선한다. 연주 화면에서는 창호 네 줄에 루프별 위치를 점으로 표시하고 징이 울릴 때만 원이 퍼지게 한다. 기존 상단 28·중앙 144·하단 68픽셀 구획을 활용한다.

<a id="tuning"></a>

## v0.3.1 음색 조정과 FM-1 빌드 · Instrument tuning and build

v0.3과 같은 시드, D 중심음, 72 BPM, 시김새 65로 연주한다. 제공된 참고곡은 음색 분석에만 사용했다. 첫 타격이 포함된 구간의 저역이 약 58 Hz와 116 Hz에 집중된 점을 참고했다. 합주를 분석한 값이므로 이를 실제 징의 고유 음높이로 단정하지 않는다.

**EN** · Listen for the gong’s low beating, changes in flute breath pressure and the short strike of a string against its bridge. The low frequencies in the reference came from the full mix, so they do not identify the pitch of an isolated gong.

| 악기 | 변화 | 비교할 지점 |
|---|---|---|
| 징 | 기본 D에서 55·110 Hz 부근을 보강하고, 채의 충격에 따라 높은 공명이 일시적으로 변하도록 했다. | 첫 타격 후 금속성 배음이 물러나고 아래쪽 맥놀이가 남는 과정 |
| 대금 | 숨 세기와 취구의 공기 흐름에 반응하는 공명 필터로 청을 표현했다. 이음새에서 추성을 줄이고 긴 음의 농현에 비대칭을 더했다. | 첫 음에서 숨이 소리로 바뀌는 순간과 높은 배음의 변화 |
| 가야금 | 손끝 잡음의 고역을 낮추고 안족을 통과하는 진동과 세 몸통 공명을 섞었다. 현을 누르는 강도는 타격마다 달라진다. | 강한 첫 음과 가벼운 응답의 감쇠 및 음높이 변동 |

Linux 체크아웃에서 `sh tools/render_tuning.sh`와 `python3 tools/tuning.py`를 실행한다. 기준 커밋은 aff43e6이다. `build/v031/wav`에 14개 WAV가 생성된다. 01은 징·대금·가야금 순으로 12초씩, 02는 계면조·평조·메나리 순으로 30초씩 v0.3과 v0.3.1을 들려준다. 두 비교본은 구간별 RMS를 맞췄다. 개별 합주는 출력 게인을 그대로 유지했고 독주는 피크를 맞췄다.

패키지 식별자는 로컬 개발용 FM-1_531000301이다. SANJO 프로젝트는 기존 AMB의 0xFC000 대신 0xD8000에서 시작하는 두 섹터와 SNJ1 식별자를 사용한다. 패널 보정 위치는 0xDC000을 유지한다. 이전 AMB 형식의 프로젝트는 자동으로 불러오지 않는다. 다른 펌웨어의 저장 영역과 중복될 수 있으므로 기존 기기 데이터 보존은 보장하지 않는다. OTA 진입 및 로더 테스트는 시뮬레이션으로 수행했다. 기기에서 부팅, 장시간 재생, USB 및 복구는 아직 검증하지 않았다.

**EN** · Run `sh tools/render_tuning.sh` and `python3 tools/tuning.py` against `aff43e6`. The 14 WAVs include level-matched comparisons. Only the loader and OTA simulations had been checked at this stage. Back up settings before installing.

<a id="sanmun"></a>

## v0.3 산문 · 세 악기의 합주 · Sanmun ensemble

첫 프리셋을 Sanmun으로 바꿨다. 기존 저장값은 그대로 읽는다. 저장된 v0.2 음색을 산문으로 바꾸려면 국악 선법을 고르고 ENV의 네 번째 노브에서 Sanmun을 선택한다. Rhodes로 돌아가면 기존 패드와 벨을 들을 수 있다. 구현은 [sanmun.h](../app/dsp/sanmun.h)에 있다.

**EN** · Sanmun became the first preset. To use it with older settings, select a Korean mode and choose Sanmun on ENV K4. The jing opens the phrase, the daegeum enters after a pause and the gayageum answers.

| 조작 | 악기와 합성 방식 |
|---|---|
| SEQ | 징. 14개 공명 성분과 타격 잡음을 합성한다. 중심 주파수 부근에서 0.57 Hz 간격의 두 성분이 맥놀이를 만든다. Hits는 타격 간격, Shine은 높은 배음, Swing은 가야금 응답 시점을 조절한다. |
| ARP | 가야금. 세 개의 분수 지연선을 사용해 현을 뜯고 누르는 움직임을 만들고 두 개의 공명 필터로 몸통 울림을 더한다. Density는 응답 횟수와 간격, Tone은 손끝 잡음과 감쇠를 바꾼다. |
| ENV | 대금. 한 성부에서 음 사이를 미끄러지며, 음높이를 따라가는 대역 통과 잡음과 압력에 따라 강해지는 높은 배음으로 숨과 청을 표현한다. Swell은 숨의 시작, Bright는 청의 강도를 바꾼다. |
| LFO · HOME | LFO에서 저음 드론을 조절한다. HOME의 첫 노브는 대금의 추성·농현·퇴성과 가야금의 현 누르기를 함께 조절한다. |

산문에서는 세 악기가 각각 다음 발음까지의 시간을 16분음표 단위로 센다. 72 BPM에서 첫 징은 시작과 동시에, 가야금은 약 10.83초, 대금은 약 14.17초에 들어온다. 두 번째 징은 약 15초에 울린다. 기본 화면의 네 루프 표시는 이전 엔진에서 물려받은 것으로, 세 악기의 실제 발음 시간표와는 다르다. 첨부곡은 음색과 공간의 참고 자료로만 사용했다.

### WAV 재현 · Rendering WAVs

Git에 v0.2 커밋 4ff898a가 있는 Linux 체크아웃에서 다음을 실행한다. C 컴파일러, Python과 NumPy가 필요하다.

**EN** · Use Linux with commit `4ff898a` available. The ten WAVs include a three-minute comparison in Gyemyeon, Pyeongjo and Menari order, six full mixes and three solos. Listen for the transition from sustained pad to individual instruments.

```sh
sh tools/render_sanmun.sh
python3 tools/sanmun.py
```

`build/v03/wav`에 10개 파일, `build/v03/SANJO-1_v0.3_WAV.zip`에 묶음 파일을 만든다.

- 3분 비교본은 계면조 → 평조 → 메나리 순서다. 각 선법에서 v0.2와 v0.3의 처음 30초를 같은 RMS로 맞춘다. 음색과 연주 구조가 함께 바뀐다.
- 90초 합주 여섯 개는 같은 D 중심음, 72 BPM, 시김새 65, 시드 입력 101과 공통 게인으로 렌더링한다.
- 독주 세 개는 계면조에서 나머지 파트의 레벨을 0으로 두고 렌더링한 후, 시작 대기 시간을 줄이고 피크를 맞췄다. 잔향을 포함한다.

호스트 DSP 테스트와 시뮬레이터 시나리오 9개가 통과했다. 추가 검사에서 fm1-base의 `base/include/fastmath.h:58`에 음수 왼쪽 시프트 경고가 보고됐다. 하위 저장소는 변경하지 않았다. 실기 CPU 부하와 웹 빌드, 실기 패키지 및 재생은 미검증이다.

<a id="sigimsae"></a>

## v0.2 개발 기록과 청취 가이드 · Ornaments

평조·계면조·메나리에서 HOME의 첫 노브가 Sigimsae로 바뀐다. 0~100 사이에서 조절하며 기본값은 65다. 템포는 HOME을 누른 채 SELECT로 바꾼다. 기존 8개 모드에서는 첫 노브가 계속 템포를 맡는다. 강도는 곡마다 저장한다. 저장 형식 5는 이전 형식 3과 4를 읽고 새 항목을 기본값으로 채운다. 구버전은 형식 5를 읽지 못한다.

패드의 움직이는 음에만 시김새를 적용한다. 저음, 중심음, 받침음, 벨은 변조 대상에서 뺀다. 느린 음량 변화 속에서도 추성과 퇴성이 들리도록 한 호흡의 12~32%에서 목표음까지 올리고 60~76%에서 내린다. 농현은 발음 후 최소 0.6초를 기다린 뒤 호흡에 맞춰 시작한다. 두 저주파 진동을 겹쳐 속도와 깊이를 바꾸며, 선율 생성기의 난수는 소비하지 않는다. 노브를 끝에서 끝으로 돌리면 약 80ms에 걸쳐 새 값에 도달한다.

**EN** · HOME K1 adjusts Sigimsae from 0 to 100. A moving pad voice slides into pitch, develops irregular vibrato and falls away. The drone, supporting notes and bells remain steady. External MIDI still sends integer notes.

| 선법 | 최대 추성 시작점 | 최대 농현 범위 | 최대 퇴성 도착점 |
|---|---:|---:|---:|
| 평조 | −55¢ | ±21¢ | −62¢ |
| 계면조 | −55¢ | ±35¢ | −62¢ |
| 메나리 | −55¢ | ±27¢ | −95¢ |

수치는 v0.1의 음별 조율에 더하는 창작용 설정이다. 외부 MIDI는 정수 음을 유지한다.

### 청취용 파일 재현 · Rendering examples

Linux에서 v0.1.0 태그와 하위 저장소를 포함한 체크아웃, C 컴파일러, Git, Python, NumPy가 필요하다.

**EN** · Use the v0.1.0 tag and submodules. The first script checks 90 seconds of zero-depth audio against the reference. Compare the same F4 in Gyemyeon at 0, 50 and 100 before listening to the mixes.

```sh
sh tools/render_sigimsae.sh
python3 tools/sigimsae.py
```

첫 명령은 각 선법의 v0.1.0 출력과 현재 엔진의 강도 0 출력을 90초간 비교한다. 두 번째 명령은 `build/v02/wav`에 8개 WAV를 만들고 `build/v02/SANJO-1_v0.2_WAV.zip`으로 묶는다.

- 01_AB는 평조 → 계면조 → 메나리 순서다. 각 선법에서 v0.1과 v0.2 기본값의 첫 20초를 같은 RMS로 맞춰 연이어 재생한다.
- 02_Sigimsae는 계면조 패드 F4 한 음을 8초씩 0 → 50 → 100 순서로 재생한다. 에코, 리버브, 기존 Motion은 껐다.
- 90초 합주 6개는 Garden, 중심음 D, 72 BPM, 시드 입력 101, 공통 출력 게인으로 렌더링했다.

## v0.1 개발 기록과 청취 가이드 · Modal engine

새 프로젝트의 Garden은 D 평조로 시작한다. ALGORITHM을 오른쪽으로 한 칸 돌리면 계면조, 한 칸 더 돌리면 메나리다. 기존 8개 모드의 번호와 저장 포맷은 유지했다. 이미 저장된 Garden이 있으면 ALGORITHM에서 직접 선택한다. 이번 버전은 호스트에서 검증한 개발판이다. AMB-1과 플래시 저장 위치를 공유하므로 실기 설치용으로 배포하지 않는다.

**EN** · New projects start in D Pyeongjo. Turn ALGORITHM for Gyemyeon or Menari. The low voice holds the tonic. The table gives the pitch sets and tuning offsets used in this build.

| 화면 이름 | D 기준 허용음 | 왼쪽 음 순서의 보정값(센트) |
|---|---|---|
| Pyeongjo | D E G A B | 0, +4, −2, +2, −16 |
| Gyemyeon | D F G A C | 0, +16, −2, +2, −4 |
| Menari | D F G A C | 0, +10, −2, +2, −12 |

세 모드에서 베이스는 중심음을 유지하므로 기존 Fifth 설정은 적용하지 않는다. 패드는 중심음과 5도를 받치고 나머지 음이 이동한다. 화면 중앙은 움직이는 패드 음을 표시한다. 네 테이프는 각각 실제 발음 여섯 번을 한 문장으로 세고 중심음으로 돌아온다. 메나리 기본형에서는 윗 D를 지나 내려올 때 C가 나온다. EDIT는 다음 마디에 패드 음을 바꾸고 각 루프의 문장을 다시 시작한다. MIDI 출력은 정수 음이고 센트 보정은 내장 합성에만 적용된다. 수치는 이 프로젝트의 창작용 설정이다.

### 비교 WAV · Listening comparison

원본 커밋 9157f76과 현재 엔진에 동일한 Garden 설정, D, 72 BPM, 시드 입력 101, 256프레임 블록을 사용했다. 악기별 레벨과 이펙트는 동일하며 진행 방식이 달라지면서 난수 소비와 개별 발음 시점도 달라질 수 있다. 첨부 MP3는 사용하지 않았다.

**EN** · Run `python3 tools/listen.py` with commit `9157f76` available. Each stereo take lasts 90 seconds. The comparison matches the RMS levels of seconds 15–45 and plays AMB-1, Pyeongjo, Gyemyeon and Menari in that order.

- 개별 파일은 각각 90초, 44.1 kHz 스테레오 16비트 PCM이다. 출력 게인을 유지하고 마지막 2초만 페이드아웃했다.
- 비교본은 각 파일의 15~45초를 RMS 기준으로 맞춰 원본 → 평조 → 계면조 → 메나리 순으로 30초씩 연결했다. 첫 구간 중간에 원본 베이스가 D에서 G로 이동한다.
- Linux에서 Git, C 컴파일러, Python과 NumPy를 준비하고 저장소 루트에서 `python3 tools/listen.py`를 실행하면 `build/audio`에 WAV 다섯 개가 생성된다.

### 확인한 범위 · Test coverage

기존 DSP 테스트, 3개 선법 × 12개 중심음과 사용자 편집 음계, 종지, 드론, +10센트 보정 경로, 호스트 빌드 및 8개 시나리오를 통과했다. 웹 빌드와 장치 패키지, FM-1 실기 재생은 미검증이다.

**EN** · Host tests cover three modes in all twelve keys, edited scales, cadence behavior, drone stability and tuning. The results apply to the test build.

## 원본 기준 측정 · Upstream baseline

원본의 [C 엔진 테스트](../tests/host/amb_test.c)를 네트워크를 끈 로컬 Docker node:20에서 실행해 통과했다. 20초 재생 peak 0.285, RMS 0.0587, 6마디, 2분간 화음 전환 5회였다. 이는 기준 측정치이며 SANJO-1의 음량 목표는 별도 청취로 정한다. 빌드 절차는 [BUILDING.md](../BUILDING.md)를 참고한다.

**EN** · The upstream C engine test measured a peak of 0.285 and RMS of 0.0587 over 20 seconds. This is a reference for comparing changes.


<a id="silk"></a>
## v0.3.2 산조가야금 청취 가이드 · Gayageum strings

명주실을 당겨 놓을 때의 짧은 충격과 마찰을 초기 파형에 섞었다. 현을 순환하는 파형에는 음색 노브에 연동한 감쇠와 배음 분산을 적용했다. 안족 전달 필터를 통과한 신호는 네 개의 공명기를 공유한다. 공명 주파수는 약 190, 344, 660, 1285Hz로 설정한 합성용 근삿값이다. 실제 악기의 단음이나 임펄스 응답을 녹음해 넣지 않았다. 첫 강음에는 느리게 시작해 빨라지는 농현을 넣었다. 뒤따르는 약음에는 짧게 눌렀다 놓는 전성과 평음 중 하나를 사용한다. Sigimsae를 0으로 내리면 왼손 압력이 사라진다.

Linux에서 기준 커밋 a348d9e가 있는 체크아웃으로 아래 명령을 실행한다. C 컴파일러와 Python 3, NumPy가 필요하다.

**EN** · The gayageum now combines a short release impact, silk-string friction and body resonance. Use the dry take to hear the attack, then compare solo and ensemble takes with seed 101. The baseline commit is `a348d9e`.

```sh
sh tools/render_silk.sh
python3 tools/silk.py
```

결과는 `build/v032/wav`와 `build/v032/SANJO-1_v0.3.2_WAV.zip`에 생성된다. 44.1kHz 16비트 스테레오이며 드라이는 한 채널을 양쪽에 복사했다. 비교 파일은 구간별 RMS를 맞췄다.

| 번호 | 구성 | 전환 시점 |
|---|---|---|
| 01~04 | 동일한 여덟 음을 v0.3.1, 새 현, 새 현과 안족·몸통, 농현까지 적용한 v0.3.2로 연주 | 각 12초 |
| 05 | 01~04 연속 청취 | 12초, 24초, 36초 |
| 06 | 드라이 v0.3.1 → v0.3.2 | 12초 |
| 07 | 에코와 잔향이 있는 계면조 가야금 독주 A/B | 20초 |
| 08 | 계면조 합주 10~40초 구간 A/B | 30초 |
| 09 | v0.3.2 공간계 독주 | 20초 |
| 10~11 | v0.3.1과 v0.3.2 합주 원래 출력 레벨 | 각 90초 |

드라이는 주법을 비교하기 위한 고정 연주다. 독주와 합주는 동일한 시드 101로 연주 엔진을 실행했다. 호스트에서 렌더링했으며 기기의 아날로그 출력과 실시간 부하는 별도 확인이 필요하다.

<a id="gestures"></a>
## v0.3.3 선법별 가야금 주법 · Mode-specific techniques

산문 프리셋에서 중심음 기준의 음정과 강세로 주법을 정한다. 아래는 SANJO-1에서 사용하는 창작 설정이다. 음정은 중심음과의 반음 차이다. 표에 없는 음과 중심음은 평음으로 둔다. 다른 선법으로 바꿔도 이미 울리는 현은 처음의 주법을 유지한다.

**EN** · The mode, interval above the tonic and accent determine whether a gayageum note rises into pitch, falls away or bends sharply. The rising gesture reaches its target in about 0.24 seconds.

| 선법 | 연주 방식 |
|---|---|
| 평조 | 2의 강음과 5는 추성, 7의 강음은 농현, 9는 퇴성. 전체 깊이는 다른 두 선법의 52% |
| 계면조 | 10은 꺾는 음, 3은 강하면 농현, 약하면 전성. 5는 강하면 추성, 약하면 퇴성. 7은 농현 |
| 메나리 | 10, 5, 3은 퇴성. 7은 강하면 추성, 약하면 전성 |

추성은 낮게 시작해 약 0.24초 안에 목표음에 닿는다. 퇴성은 0.16초를 유지한 뒤 약 0.38초 동안 내려가며 그대로 사라진다. 꺾는 음은 높은 음에서 시작해 빠르게 목표음 아래를 스친 뒤 복귀한다. Sigimsae는 실시간으로 왼손 움직임의 깊이를 조절한다. 0에서는 발현 자체의 짧은 피치 변화와 선법의 미세 조율만 남는다. MIDI 출력은 기존 노트 이벤트를 유지한다.

### 재현과 청취 · Reproduction

기준 커밋 5041203이 있는 Linux 체크아웃에서 C 컴파일러와 NumPy를 사용한다.

**EN** · Use baseline `5041203`. The dry comparison holds the timing and accents of eight scale positions constant. Compare the shape of each bend before listening with ambience.

```sh
sh tools/render_gestures.sh
python3 tools/gestures.py
```

결과는 `build/v033/wav`와 `build/v033/SANJO-1_v0.3.3_WAV.zip`에 저장된다. 이전 v0.3.2 단계별 현 모델 비교는 해당 커밋에서 실행한다.

| WAV | 평조 시작 | 계면조 시작 | 메나리 시작 | 각 선법 내 구성 |
|---|---|---|---|---|
| 01_Dry_AB | 0초 | 24초 | 48초 | 구버전 12초, 신버전 12초 |
| 02_Solo_AB | 0초 | 40초 | 80초 | 구버전 20초, 신버전 20초 |
| 03_Mix_AB | 0초 | 60초 | 120초 | 구버전 30초, 신버전 30초 |
| 04_Dry_v033 | 0초 | 12초 | 24초 | 신버전만 12초 |

드라이는 D를 기준으로 같은 음계 순번의 여덟 음을 같은 시점과 강세로 발현한다. 첫 음의 꺾임과 하행, 2.6초에 시작하는 세 번째 음의 방향을 비교해 볼 수 있다. 한 채널을 양쪽으로 복사했다. 잔향 독주와 합주는 시드 101, Sigimsae 65의 자동 연주다. 비교 구간별 RMS를 맞췄고 Full 파일 6개는 각 버전의 원래 출력 레벨로 90초를 담았다. 호스트 렌더링 결과이며 기기 출력은 별도 확인이 필요하다.

<a id="phrases"></a>
## v0.3.4 가야금의 연튕김과 선율 · Repeated plucks and motifs

산문에서 가야금이 선법별 세 가지 가락을 번갈아 연주한다. 다음 가락은 직전과 다른 두 개 중에서 고른다. 첫 음은 강하게, 끝은 중심음으로 부드럽게 마친다. 연튕김은 한 가락 중 한 곳에만 넣는다. 짧은 선행음은 시김새를 생략하고 마지막 발현에 선법별 주법을 적용한다. 하나의 현을 다시 뜯을 때는 이전 진동에서 약 1ms 동안 이어 붙인다. 정지, 동결 또는 음계·조·옥타브 변경 시 대기 중인 연튕김을 취소한다.

**EN** · The player alternates three motifs per mode. Density controls phrase length and repeated strokes. From 20 upward the first phrase includes a roll. At the default tempo the first gap is about 91–94 ms, and a third stroke follows 20% faster.

| Density | 기본 가락 | 연튕김 |
|---|---|---|
| 0–19 | 두 음 | 없음 |
| 20–59 | 네 음 | 선택한 음을 두 번 |
| 60–69 | 다섯 음 | 선택한 음을 두 번 |
| 70–100 | 다섯 음 | 선택한 음을 세 번 |

20 이상에서 첫 가락은 연튕김을 포함한다. 이후 확률은 밀도에 30을 더한 백분율로 최대 100%다. 기본 템포에서 첫 간격은 약 91~94ms이고 세 번 튕길 때 두 번째 간격을 20% 줄인다. 시김새 깊이는 기존 Sigimsae로 조절한다.

### 비교 재현 · Reproduction

기준 커밋 fe950f6이 있는 Linux 체크아웃에서 C 컴파일러와 Python 3, NumPy로 실행한다.

**EN** · Use baseline `fe950f6`. Track 05 steps through Density 10, 40 and 85 in Gyemyeon, five seconds per setting. Compare the number of attacks and the space before the final note.

```sh
sh tools/render_phrases.sh
python3 tools/phrases.py
```

결과는 `build/v034/wav` 및 `build/v034/SANJO-1_v0.3.4_WAV.zip`에 저장한다. 시드 101, Sigimsae 65, 기본 Density 40을 사용했다. 두 버전 모두 실제 자동 연주를 렌더링했다. 가야금의 음 수와 시점이 달라지고 공용 난수 진행에 따라 합주의 다른 파트도 달라질 수 있다. 비교 구간은 RMS를 맞추고 Full 파일은 본래 레벨을 유지한다.

| 파일 | 평조 시작 | 계면조 시작 | 메나리 시작 | 각 선법 내 v0.3.3 → v0.3.4 |
|---|---|---|---|---|
| 01_Dry_AB | 0초 | 36초 | 72초 | 각 18초 |
| 02_Solo_AB | 0초 | 40초 | 80초 | 각 20초 |
| 03_Mix_AB | 0초 | 60초 | 120초 | 각 30초 |
| 04_Dry_v034 | 0초 | 18초 | 36초 | 신버전만 각 18초 |

05_Density_10_40_85는 계면조에서 밀도 10, 40, 85를 5초씩 들려준다. 그 밖에 선법별 A/B 9개와 90초 합주 6개가 있다. 모두 호스트 렌더링으로 실제 FM-1의 출력과 부하는 별도 확인이 필요하다.

<a id="space"></a>
## v0.3.5 산문의 거리감과 잔향 · Depth and reflections

세 악기가 공유하는 플레이트 리버브 앞에 악기별로 짧은 반사음을 추가했다. 징은 직접음의 고역을 부드럽게 줄이고 반사음을 넓게 배치했다. 대금은 왼쪽의 직접음에 오른쪽에서 먼저 돌아오는 반사음을 더했다. 가야금은 오른쪽의 발현음을 살리고 늦게 돌아오는 반사음과 에코의 양을 줄였다. 저역이 긴 잔향에 쌓이지 않게 악기별로 공간계에 보내는 주파수 대역을 조정했다.

**EN** · Short early reflections place each voice at a different apparent distance before the shared plate. Reverb adjusts those reflections and the sense of depth. Echo controls repeating sounds.

| 악기 | 왼쪽 반사 | 오른쪽 반사 | 에코 전송 계수 변경 |
|---|---|---|---|
| 징 | 6.3ms | 10.0ms | 0.26 → 0.13 |
| 대금 | 16.8ms | 12.6ms | 0.45 → 0.32 |
| 가야금 | 19.3ms | 22.6ms | 0.62 → 0.19 |

기존 Reverb로 반사음과 거리감을 함께 조절한다. Echo는 반복음을 조절한다. 두 값을 모두 0으로 두고 시작한 계면조 90초 렌더링은 v0.3.4와 동일하다. 연주 중 노브를 내리면 기존 잔향은 자연스럽게 사라진다. 설정 저장 형식은 그대로다.

### 재현과 청취 · Reproduction

기준 커밋 79dfb97이 있는 Linux 체크아웃에서 C 컴파일러와 NumPy로 실행한다.

**EN** · Use baseline `79dfb97`. Compare room depth with the dry signal and check that the tails stay clear. The three delay buffers and filters added 12,320 bytes of RAM. Hardware load had yet to be measured.

```sh
sh tools/render_space.sh
python3 tools/space.py
```

결과는 `build/v035/wav`와 `build/v035/SANJO-1_v0.3.5_WAV.zip`에 생성된다. 호스트에서 시드 101, Sigimsae 65, 기본 Reverb 65와 Echo 45를 사용했다. 비교 구간은 RMS를 맞췄다. Full 파일은 마지막 페이드 외에 원래 출력 레벨을 유지한다.

| 파일 | 들어볼 부분 |
|---|---|
| 01_Instruments_AB | 계면조 징 0초, 대금 24초, 가야금 48초부터 각각 v0.3.4와 v0.3.5를 12초씩 비교 |
| 02_Modes_AB | 평조 0초, 계면조 60초, 메나리 120초부터 두 버전을 30초씩 비교 |
| 03_Dry_v034_v035 | 같은 계면조 10~30초 구간을 효과 끔, v0.3.4, v0.3.5 순서로 20초씩 비교 |
| 악기별·선법별 AB 6개 | 각 비교 파일을 개별로 분리 |
| Full 6개 | 선법별 각 버전 90초 자동 연주 |

새 반사음 버퍼 세 개와 필터 상태에 일반 RAM 12,320바이트를 추가 사용한다. 실기에서의 연산 부하와 아날로그 출력은 별도 확인이 필요하다.

<a id="breath"></a>
## v0.4.0 여백과 장단 · Space and rhythm

산문에서는 징을 친 다음 새 발음을 잠시 기다린다. 대금이 한 호흡을 마치고 쉬면 가야금이 응답한다. 가야금이 중심음으로 돌아온 뒤 다음 징을 기다린다. 여백 동안 드론, 바람, 이미 울린 현과 잔향은 이어진다. 가야금의 연튕김과 선법별 시김새는 그대로다.

**EN** · Yeobaek changes the wait after the gong and between the wind call and plucked response. The drone, wind and reverb continue during those pauses.

### 기기 조작 · Controls

평조·계면조·메나리 중 하나를 고르고 ENV 4번을 Sanmun에 맞춘다. 아래 표는 초기 기획안을 구체화한 현재 배치다.

**EN** · Select Sanmun on ENV K4. HOME K1–K4 control ornament depth, space, rhythmic feel and reverb. Turn SELECT while holding HOME for tempo. LFO K4 controls ambience. Space changes take effect at the next wait, rhythm changes at the next phrase. Older firmware cannot read save format 6.

| 페이지 | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| HOME | Sigimsae 65 | Yeobaek 50 | Jangdan Free | Ullim 65 |
| ENV | 대금 레벨 | Swell | Bright | Colour |
| ARP | 가야금 레벨 | Density | Tone | Octave |
| LFO | 드론 레벨 | Octave | Glide | Baram 12 |
| SEQ | 징 레벨 | Motion | Swing | Shine |
| FX | Echo | Echo time | Reverb | Size |

- HOME을 누른 채 SELECT로 템포를 바꾼다. Ullim과 FX 3번은 같은 값이다. Motion은 HOME에서 SEQ 2번으로 이동했다. 산문 HOME에서 Evolve와 Drift를 직접 바꾸는 기능은 빠졌다. 다른 프리셋의 배치는 유지한다.
- Yeobaek은 새 대기 구간을 정할 때 적용된다. 72 BPM에서 첫 징부터 대금까지는 0에서 약 2.5초, 50에서 10.8초, 100에서 19.2초다. 곡의 ARC와 Motion에 따라 이후 대기 시간이 달라진다. 유효 여백이 55를 넘으면 첫 문답 이후 가야금 응답 전체를 최대 45% 확률로 쉰다. Density는 응답 안의 음 수와 연튕김을 조절한다.
- Jangdan은 다음 징이나 EDIT로 시작하는 새 가락에 적용된다. Free는 음 길이를 조금씩 바꾼다. Jinyang, Gutgeori, Semachi는 각각 24·12·9 단위의 길이와 강약에서 영감을 받은 창작 패턴이다. 전통 장구 반주를 재현하지 않는다. 가야금의 음 간격도 함께 달라진다.
- Baram은 대금의 숨소리와 별개로 여백을 채우는 합성 바람이다. 연주가 시작되면 낮아진다. 0으로 내리면 짧은 페이드 후 사라진다. 개별 악기 레벨과 독립적이다.
- 저장 형식 6은 형식 3·4·5를 불러온다. 기존 설정에 새 파라미터 기본값을 더한다. 구버전은 형식 6을 읽지 못하므로 돌아갈 계획이라면 업데이트 전에 기존 설정을 기록한다.

### 청취와 재현 · Listening guide

커밋 64f1a1d가 있는 Linux 체크아웃에서 C 컴파일러와 Python 3, NumPy로 실행한다.

**EN** · Use baseline `64f1a1d`. Compare Yeobaek 0, 50 and 100 at a fixed tempo. The timing test counts replies over 1,440 sixteenth notes at 72 BPM with a fixed Arc setting.

```sh
sh tools/render_breath.sh
python3 tools/breath.py
```

`build/v04/wav`와 `build/v04/SANJO-1_v0.4.0_WAV.zip`에 44.1kHz 16비트 스테레오 16개가 생성된다. 시드 101, Sigimsae 65로 렌더링한다. A/B와 여백·장단 비교는 구간별 RMS를 맞춘다. 바람 비교와 90초 전체 음원은 페이드 외에 출력 레벨을 유지한다.

| 파일 | 구성 |
|---|---|
| Gyemyeon_AB, Pyeongjo_AB, Menari_AB | 각 선법에서 v0.3.5 40초 후 v0.4.0 40초 |
| 01_Yeobaek_0_50_100 | 계면조 Free에서 0·50·100을 각 36초 |
| 02_Jangdan | 계면조 여백 15에서 Free·Jinyang·Gutgeori·Semachi를 각 23초 |
| 03_Baram_0_85 | 계면조에서 바람 0과 85를 각 10초 |
| Full 6개, Jangdan 4개 | 각 버전·선법 및 각 장단의 90초 자동 연주 |

72 BPM에 해당하는 1,440회의 16분음표 틱을 동일한 초기 난수 상태와 고정 ARC로 진행한 테스트에서 여백 0·50·100의 가야금 응답은 Free 21·10·2회, Jinyang 17·9·2회, Gutgeori 27·11·3회, Semachi 30·12·4회였다. 실시간 연주에서는 난수와 ARC에 따라 달라진다.


<a id="balance"></a>
## v0.4.1 실기 밸런스 · Hardware mix

D 평조, 진양조, 72 BPM으로 같은 FM-1의 USB 라인 출력을 Windows WASAPI에서 44.1 kHz, 16비트 스테레오로 각각 66초 녹음했다. 시김새 65, 여백 50, 울림 65, 에코 45, 크기 80, 징 40, 대금 60, 가야금 65, 드론 45, 바람 12다. 저장 후 펌웨어를 교체하고 각 페이지의 설정값을 다시 확인했다.

징은 직접음의 좌우 균형을 조정하고 산문 리버브의 저역에서 좌우 차이를 줄였다. 대금은 합성 출력 계수를 0.76에서 0.68로 낮췄다. 가야금은 처음 45ms 동안 현 신호의 배율을 1에서 1.31까지 높이고 오른쪽 쏠림을 줄였다. 드론과 바람은 여백 구간의 레벨을 유지하기 위해 그대로 뒀다.

**EN** · The FM-1 was recorded over USB in D Pyeongjo at 72 BPM. The mix centers the gong, softens the daegeum and brings the initial gayageum attack forward.

### 녹음 측정 · Measurements

첫 발음의 MIDI 이벤트를 기준으로 징 0.08~2.08초, 대금 0.08~3.7초, 가야금 0.08~2.9초의 USB 원본을 측정했다. 각 구간에는 드론과 잔향이 포함된다. 첫 문답의 음 순서는 같지만 자동 연주라 강약과 시점은 조금 다르다.

**EN** · The gong’s right-minus-left RMS difference fell from +4.64 to +0.39 dB. The flute window fell by 2.76 dB and the plucked window rose by 2.28 dB. These windows include drone and reverb. The display showed 40% CPU during normal playback.

| 측정값 | v0.4.0 | v0.4.1 |
|---|---:|---:|
| 징 구간 오른쪽과 왼쪽의 RMS 차이 | +4.64 dB | +0.39 dB |
| 대금 구간 RMS | −44.32 dBFS | −47.08 dBFS |
| 가야금 구간 RMS | −47.50 dBFS | −45.22 dBFS |
| 징 이후 7~9초 여백 RMS | −55.30 dBFS | −55.39 dBFS |

두 녹음에서 클리핑과 입력 버퍼 넘침은 없었다. 설정 화면에서 정상 연주 중 CPU 40%를 관측했다. 아날로그 출력과 최대 부하 장시간 재생은 검증하지 않았다.

### 청취 파일 · Recordings

로컬 `build/v041/wav`에서 01은 v0.4.0과 v0.4.1 각 30초, 02는 징·대금·가야금 순서로 각 버전 6초씩 들려준다. FM1_USB의 raw 파일은 66초 원본이고 편집본은 양쪽에 약 28.59 dB의 동일 게인을 적용했다. Host는 시드 101로 PC에서 합성했다. Host_Instruments_AB는 악기별 각 10초다.

Linux에서 기준 커밋 a8c519d와 C 컴파일러, NumPy가 있으면 아래 명령으로 PC 비교본을 만들 수 있다. 실기 비교본은 USB 녹음과 같은 이름의 MIDI 시점 로그가 로컬에 있을 때만 포함한다.

**EN** · Local recordings in `build/v041/wav` include a 30-second excerpt per version and instrument comparisons. The commands below generate separate host renders using `a8c519d` as the baseline.

```sh
sh tools/render_balance.sh
python3 tools/balance.py
```

<a id="nature"></a>

## v0.5.0 산사의 자연음 · Courtyard sounds

산문에서 **LFO K4 · Baram**을 돌린다. 기본값 12에서는 징의 여운 뒤에 자연음이 작게 들린다. 소리의 결을 확인하려면 30~40으로 올린다. 0으로 내리면 자연음이 부드럽게 사라지고 이미 울리던 공간 잔향이 남는다. 저장 형식과 악기 노브는 그대로다.

**EN** · LFO K4 sets Baram. Try 12 for subtle ambience, 30–40 to hear details or 0 to let the old reverb tail fade out. The wind chime, stream and rustling leaves have independent randomness. Their target level drops to 44% under a melody.

- 처마 끝 풍경은 바람이 강해지고 선율이 쉴 때 울린다. 다섯 공명 성분 중 가까운 두 성분이 맥놀이를 만들고 때때로 추가 한 번 더 가볍게 부딪힌다.
- 계곡물은 좌우로 흐르는 물살 위에 높이와 위치가 다른 네 개의 짧은 물거품 공명을 겹친다.
- 잎새 바람은 수 초에 걸쳐 방향이 바뀐다. 바람이 강하면 짧고 밝은 잎사귀 소리가 섞인다.
- 대금이 불거나 가야금이 응답하는 동안 환경음의 목표 진폭은 44%로 낮아진다. 환경음은 별도 난수로 합성하며 외부 음원이나 샘플을 사용하지 않는다.

### 비교 청취 · Listening guide

**EN** · Compare the v0.4.1 reference at `a001c73` with the nature layer enabled and muted. The stereo WAVs in `build/v05/wav` come from host renders at 44.1 kHz and 16 bits.

`build/v05/wav`에 44.1 kHz 16비트 스테레오 WAV를 만든다. 두 버전 모두 PC에서 시드 101, Jangdan 1로 합성한다. 합주는 기본 Baram 설정으로 같은 크기에서 비교한다. 각 구간 끝 0.5초는 페이드아웃한다.

| 파일 | 순서 |
|---|---|
| 01~03 | 평조, 계면조, 메나리. 각각 v0.4.1 30초 뒤 v0.5.0 30초 |
| 04_Nature | 풍경, 계곡물, 잎새 바람, 세 소리 함께. 각각 10초씩 Baram 38 |
| 05_Courtyard_AB | 평조 3~11초 구간을 두 버전 순으로 비교 |
| 06~11 | 각 선법의 버전별 90초 합주 |
| Chime, Stream, Leaves, Courtyard | 악기를 음소거한 90초 환경음. Baram 38 |

`tools/render_nature.sh`는 v0.4.1 기준 커밋 a001c73과 현재 DSP를 빌드하고 Baram 0에서 90초 평조 PCM이 바이트 단위로 일치하는지 검사한다. `python3 tools/nature.py`로 WAV와 ZIP을 생성한다. 실기 최대 부하와 실제 출력은 추가 확인이 필요하다.


<a id="courtyard"></a>

## v0.5.1 자연음 개별 조절 · Nature mixer

HOME에서 GLO 또는 LFO를 두 번 누르거나 SELECT를 오른쪽으로 두 칸 돌리면 NATURE가 열린다. K1 Chime으로 처마 끝 풍경 소리를 조절한다. K4 Baram으로 자연음 전체 음량을 바꿔도 개별 비율은 유지된다. SAVE를 짧게 눌러 저장한다.

**EN** · From HOME, tap GLO or LFO twice or turn SELECT two steps right to open NATURE. K1 Chime controls the wind chime, K2 Stream the water and K3 Leaves the rustling foliage. Each ranges from 0 to 100 and defaults to 70. K4 Baram changes the overall level while preserving the mix. Tap SAVE briefly to store it.

| 노브 | 표시 | 초기값 | 소리 |
|---|---|---:|---|
| K1 | Chime | 70 | 풍경. 바람의 세기에 따라 추가 반대편을 다시 치면서 배음과 여운이 달라진다. |
| K2 | Stream | 70 | 계곡물. 낮은 물살과 돌에 부딪히는 소리, 물거품의 밀도가 바람과 별개로 변한다. |
| K3 | Leaves | 70 | 잎새 바람. 먼 숲은 천천히 따라오고 가까운 잎새는 짧은 바람에 반응한다. |
| K4 | Baram | 12 | Bass의 K4와 같은 전체 자연음 크기. 기존 프로젝트에서는 저장된 값을 유지한다. |

모두 0~100 범위다. K1~K3의 70은 기준 크기다. 개별 노브를 0으로 내리면 그 소리의 직접음과 리버브로 보내는 신호가 함께 줄어든다. 기존 울림은 자연스럽게 잦아든다. K4를 내렸다 올리면 세 소리의 비율은 그대로다. 대금과 가야금 연주 중에는 배경이 자동으로 작아진다.

SAVE를 짧게 눌러 저장한다. 저장 형식 7은 형식 3~6도 읽으며 각 프리셋의 새 값은 70으로 채운다. v0.5.0은 형식 7을 읽지 못하므로 다운그레이드 전에 기존 설정을 기록해 둔다.

### 비교 청취와 검증 · Listening tests

**EN** · A/B files play v0.5.0 first. Nature examples use Baram 38 for ten seconds per side. Ensemble examples use 12 for thirty seconds. Run `sh tools/render_courtyard.sh` and `python3 tools/courtyard.py`. With Baram at zero the 90-second Pyeongjo PCM matched exactly.

`build/v051/wav`의 AB 파일은 앞쪽이 v0.5.0, 뒤쪽이 v0.5.1이다. PC에서 시드 101, 시김새 65, 진양으로 합성했다. 버전마다 따로 음량을 정규화하지 않았다.

- Chime, Stream, Leaves, Courtyard는 Baram 38로 각 10초씩 비교한다. 풍경은 첫 3초를 건너뛴다. 새 버전의 단독 음원은 실제 개별 노브로 나머지 소리를 끈 결과다.
- Pyeongjo, Gyemyeon, Menari 합주는 Baram 12로 각 30초씩 비교한다. 버전별 전체 합주와 새 버전의 자연음은 각 90초다.
- `sh tools/render_courtyard.sh`와 `python3 tools/courtyard.py`로 다시 만든다. 기준 커밋은 92d8a77이다.
- Baram 0에서 90초 평조 PCM이 일치했다. 악기와 개별 자연음을 모두 끈 상태에서 Baram 38로 90초간 출력이 0임을 확인했다. 시뮬레이터에서 저장 형식 변환, 노브, 재부팅 및 프리셋 전환을 검사했다.
- 풍경의 고정 주파수 성분은 타격 시 회전 계수를 구해 매 샘플의 사인 테이블 조회를 줄였다. v0.5.1 실기에서 Baram 12 합주 시 오디오 부하를 평균 56.9%, 최대 관측값 66%로 측정했다.

<a id="timbre"></a>

## v0.6.0 악기 확장과 토리 · Instruments and regional modes

산문의 HOME에서 ENV를 눌러 관악기 페이지로 이동하고, ENV를 한 번 더 누르면 **Timbre**가 열린다. HOME에서 GLO를 한 번 눌러도 된다. K1부터 K4까지 각각 하나를 선택한다. 개별 레벨은 아래 버튼의 K1으로 조절한다.

**EN** · Tap ENV twice from HOME for Timbre. K1 selects daegeum or piri, K2 gayageum or geomungo, K3 Neoul, Ajaeng or Saeng, K4 jing, pyeonjong or pyeongyeong. New wind, string and percussion choices take effect on the next attack, allowing existing tails to decay.

| 노브 | 기존 음색 | 새 음색 | 레벨 |
|---|---|---|---|
| K1 Wind | Daegeum 대금 | Piri 피리 | ENV |
| K2 Pluck | Gayageum 가야금 | Geomungo 거문고 | ARP |
| K3 Low | Neoul 너울 | Ajaeng 아쟁, Saeng 생황 | LFO |
| K4 Strike | Jing 징 | P.Jong 편종, P.Gyeong 편경 | SEQ |

관악기와 발현악기는 다음 음부터 바뀌며 이미 뜯은 줄은 여음을 유지한다. 타악기는 다음 타격부터 바뀐다. 저음은 전환 직전의 파형과 새 파형의 차이를 짧게 감쇠시킨다. 빠르게 확인하려면 PLAY로 멈췄다가 재생한다. SAVE를 짧게 눌러 프리셋에 저장한다. 저장 형식 8은 3~7을 읽고 원래 편성을 유지한다. v0.5.1은 형식 8을 읽지 못하므로 이전 버전으로 돌아갈 때 설정을 별도로 기록해 둔다.

### 합성 방식 · Synthesis

**EN** · The piri models a pressure-sensitive double reed. Geomungo combines a stick strike with fast treble decay. Ajaeng uses bow friction and body resonances. Bronze bells beat slowly, while stone chimes emphasize a short, bright impact.

- 피리는 호흡 압력에 따라 비대칭으로 닫히는 겹서리드와 두 공명 대역을 사용한다. ENV의 Bright는 높은 대역을 조절한다.
- 거문고는 낮은 음역, 술대의 타격 공명, 줄이 괘에 닿는 거친 순간과 빠른 고역 감쇠를 모델링했다. ARP의 Tone과 Octave로 조절한다.
- 아쟁은 저음 드론의 자리를 사용한다. 활의 왕복에 따라 줄이 미끄러지는 시간과 마찰이 달라지고 몸통의 두 공명이 이를 받는다. HOME의 시김새를 올리면 음의 흔들림이 깊어진다.
- 편종은 근접한 두 부분음의 맥놀이를, 편경은 짧은 타격과 빠르게 감쇠하는 비정수 배음을 강조했다. 징의 14개 공명기 중 7개만 사용한다.

### 토리 · Regional gestures

ALGORITHM을 돌려 Menari 다음의 Yukja를 고른다. 낮은 미를 기준음으로 삼아 다른 조로 옮긴다. [한국민족문화대백과사전의 육자배기토리 설명](https://encykorea.aks.ac.kr/Article/E0072833)을 참고해 미를 굵게 떨고 라는 비교적 곧게 내며 도에서 시로 꺾는 동작을 구현했다. 메나리는 하행하는 라–솔–미에서 솔을 짧게 거친다. 전통 주법을 바탕으로 앰비언트 연주에 맞게 만든 합성 음색과 선율 규칙이다.

**EN** · Select Yukja after Menari with ALGORITHM. Yukja gives the low reference tone a broad shake, steadies the fourth and bends down a semitone from do to si. Menari uses a brief sol on the way down. These gestures are stylized for ambient performance.

### 비교 음원 · Audio comparison

**EN** · Run `sh tools/render_timbre.sh` and `python3 tools/timbre.py`. Compare five solo colors, the ensemble changes and the isolated Menari phrase rules. Host tests covered 24 combinations. The original Pyeongjo setup matched v0.5.1 for 90 seconds.

`sh tools/render_timbre.sh`와 `python3 tools/timbre.py`로 `build/v06/wav`와 ZIP을 만든다. 시드 101, 시김새 65, 굿거리, 합주 Baram 12, 단독 Baram 0으로 PC에서 렌더링한다. 각 구간 끝 0.5초를 페이드아웃한다.

- Instruments는 피리·거문고·아쟁·편종·편경을 각 10초씩 들려준다. 개별 AB는 기존 악기 10초와 새 악기 10초다. Pyeonjong_AB는 징·편종·편경 순서다. 저음 비교는 양쪽 모두 3배 증폭했다.
- Pyeongjo, Gyemyeon, Menari의 AB는 v0.5.1 기존 편성과 v0.6.0 피리·거문고·아쟁·편종을 각 30초씩 비교한다. 각 버전의 전체 합주는 90초다.
- Menari_Tori_AB는 기존 악기를 그대로 두고 선율 규칙만 바꿔 각 14초씩 비교한다. Yukja는 새 편성에서 편경을 고른 90초 연주다.
- 기존 편성으로 렌더링한 평조는 v0.5.1과 90초 PCM이 일치했다. 호스트에서 24개 조합, 선법별 12개 기준음, 저장 변환과 재부팅을 검사했다. v0.6.0 실기 합주에서 피리·거문고·아쟁·징은 평균 59.3%, 징을 편종으로 바꾸면 50.2%였다.


<a id="refine"></a>

## v0.6.1 악기 음색 정교화 · Instrument refinement

산문 HOME에서 ENV를 두 번 누르고 K1 피리, K2 거문고, K3 아쟁, K4 편종 또는 편경을 선택한다. 저장 형식과 조작은 v0.6.0과 같다.

**EN** · Ajaeng holds its center pitch and ornaments selected gaps for about one to two seconds. Listen for the geomungo stick leaving the string, the opening of the piri reed and the different decays of bronze and stone.

- 아쟁은 저음의 중심을 유지한다. 타악기 뒤의 긴 여백과 한 번 걸러 오는 응답 뒤의 여백에서 약 1~2초간 농현한다. 2.8초보다 짧은 틈은 건너뛰고 관악기 진입이나 Freeze에서 농현을 풀어 준다. HOME K1 시김새는 농현의 깊이를 조절하며 0에서는 활의 결만 남는다.
- 거문고는 술대가 줄에서 떨어진 직후 나무에 닿는 시간, 두 공명 대역과 괘의 접촉을 조절한다. 피리는 겹서가 열리고 닫히는 시간을 다르게 모델링하고, 새 호흡과 이어 부는 음의 시작을 구분한다.
- 편종은 낮은 두 부분음의 맥놀이와 배음별 여운을 다듬었다. 편경은 돌을 치는 짧은 소리가 울림보다 먼저 들린다.

### 청취와 검증 · Listening tests

**EN** · Run `sh tools/render_refine.sh` and `python3 tools/refine.py` using `582ad12`. The A/B order is v0.6.0 then v0.6.1. The USB take showed a central 90% pitch span of 2.71 cents and a 1.62 dB level span. The piri, geomungo, ajaeng and jing mix averaged 58.76% CPU.

`sh tools/render_refine.sh`와 `python3 tools/refine.py`로 582ad12 기준 비교본을 만든다. PC에서 시드 101, 굿거리, 시김새 65, 합주 Baram 12, 단독 Baram 0으로 렌더링한다. AB는 v0.6.0 다음 v0.6.1 순서다. 각 구간 끝 0.5초는 페이드아웃한다.

| 파일 | 버전당 길이 |
|---|---|
| Ajaeng_AB | 15초, 두 버전 모두 3배 증폭 |
| Geomungo_AB, Piri_AB | 각각 8초, 10초 |
| Pyeonjong_AB, Pyeongyeong_AB | 각각 9초 |
| 평조·계면조·메나리·육자배기 합주 AB | 각각 30초, 피리·거문고·아쟁·편종 |

합주와 아쟁은 각 90초 원본도 제공한다. 이전 실험 파일 `build/v06/bow/soft.pcm`이 있으면 Ajaeng_ABC에 기존 버전, 실험안, 새 버전을 각 15초씩 담는다.

아쟁의 첫 1.2~14.4초를 140ms 창으로 분석했다. D2 근처의 기본음과 RMS에 대한 5~95백분위 폭은 각각 115.82→3.16센트와 6.33→1.47dB다. 새 버전에서 기준음을 벗어난 최대 거리는 19.57센트였다. 대금·가야금·기본 드론·징의 평조 90초 PCM은 두 버전이 동일하다. 이후 v0.6.1 USB 실측에서는 각각 2.71센트와 1.62dB, 피리·거문고·아쟁·징 합주의 CPU 평균은 58.76%였다.

<a id="dialogue"></a>

## v0.7.0 문답과 여백 · Call and response

산문에서 징이 긴 단락을 열고, 대금 또는 피리가 두세 음 뒤에 숨을 고른다. 가야금 또는 거문고는 그 끝음을 다른 음역에서 받아 짧게 답한다. 관악기는 현악기의 끝음에서 다시 시작해 종지한다. 다음 구절은 현악기가 먼저 열며, 이후에는 관악기가 한 구절을 끝까지 부른 뒤 답하는 형태도 섞인다. 음은 현재 선법의 음계 순번으로 이어받는다. EDIT는 진행 중인 문답을 정리하고 관악기 한 구절부터 시작한다.

**EN** · After the gong, the wind player pauses and the plucked voice answers in another register. The wind resumes from that answer. Strings lead the next phrase. EDIT starts a fresh wind phrase.

여백은 징 이후 대기와 답주 간격, 긴 쉼의 빈도를 함께 조절한다. Arc 보정 후 여백이 30 미만이면 저음을 유지한다. 30 이상에서는 두 구절마다, 75 이상에서는 매 구절 끝에 저음이 서서히 사라진다. 징과 현의 감쇠, 리버브, 바람은 계속 흐른다. 아쟁은 충분한 시간이 남은 홀수 번째 종지에서 짧게 농현한다. 시김새 0은 농현을 끈다. 기존 저장 형식과 노브 배치는 유지한다.

**EN** · After Arc adjustment, Yeobaek below 30 keeps the low voice, 30–74 fades it every other phrase and 75 or higher fades it at each ending. Reverb and nature continue. Set Sigimsae to 0 to disable the bow ornament.

### 비교 청취 · Listening guide

리눅스에서 `sh tools/render_dialogue.sh` 후 `python3 tools/dialogue.py`를 실행한다. 기준 커밋은 `71d25f1`이다. 두 DSP를 별도로 컴파일하고 시드 101, 굿거리, 시김새 65, 여백 55, Baram 12로 각각 90초 생성한다. 음원은 44.1kHz 스테레오 PCM16이며 각 구간 끝에 0.5초 페이드를 적용한다. 원곡 샘플은 포함하지 않는다.

**EN** · Run `sh tools/render_dialogue.sh` and `python3 tools/dialogue.py` on Linux with `71d25f1` available. Both versions use seed 101, Gutgeori, Sigimsae 65, Yeobaek 55 and Baram 12. The reference recording contributes no samples.

**EN** · `Dialogue_AB.wav` plays 15 seconds per version, v0.6.1 first. In the full v0.7.0 Pyeongjo take, listen for piri at 11.66 s, geomungo at 15.62 s and piri again at 18.74 s. After the pause, geomungo leads at 33.33 s.

- `build/v07/wav/Dialogue_AB.wav`는 10~25초를 v0.6.1과 v0.7.0 순으로 연결한다. 나머지 AB는 각 45초다.
- `Sanmun`은 대금·가야금·드론·징, 네 선법 파일은 피리·거문고·아쟁·징이다. `Yeobaek_15_55_85`는 36초씩 이어진다.
- 평조 v0.7.0에서 11.66초 피리, 15.62초 거문고, 18.74초 피리 순으로 이어진다. 30~32초 RMS는 -43.4 dBFS다. 33.33초 거문고가 다음 구절을 열고 36.66초 피리가 응답한다. 이 시각은 해당 렌더 기준이다. CSV 열은 블록 시작 초, MIDI 채널(0부터), 음 번호, 세기 순이다.

호스트 DSP, 시뮬레이터, OTA 및 로더 테스트를 통과했다. v0.7.0 실기 USB 출력과 CPU, 웹 빌드는 미검증이다.

<a id="landscape"></a>

## v0.7.1 화면과 조작 · Display and controls

**EN** · Sanmun opens directly on a 240 × 240 landscape. The name shows the foreground instrument. Ripples follow percussion for up to 4.8 seconds. Yeobaek marks a pause in the low voice. Frozen holds the phrase and Resting means playback has stopped.

![징과 파문](img/v071/gong.png) ![대금과 음계](img/v071/wind.png) ![악기 선택](img/v071/voices.png)

산문은 별도의 시작 화면 대기 없이 바로 연주할 수 있다. 기존 사진은 프로젝트 표지로 유지한다. 240×240 LCD에는 산조 낙관, 능선과 정자, 물에 비친 해를 직접 그린다. 다른 프리셋은 원형 루프를 유지하며 색상은 공통이다.

- **위** — 곡, 조와 선법, 박자 표시등, 템포, 저장하지 않은 변경을 알리는 금색 점, 배터리를 표시한다. 설정 페이지에서는 CPU 표시 공간에 따라 선법이 생략될 수 있다.
- **가운데** — 악기 이름은 현재 전면에 있는 한 파트를 뜻한다. 타악기 발음 뒤 최대 4.8초 동안 파문이 퍼진다. Yeobaek은 저음이 물러나는 구간이다. Frozen은 진행 고정, Resting은 정지다.
- **격자와 음계** — 왼쪽 네 줄은 13·17·23·29칸 루프의 진행 위치를 각각 12칸으로 줄여 표시한다. 실제 발음 시점은 오른쪽에서 확인한다. 관악기와 발현악기의 음은 금색으로, 기본음은 밑줄로 표시한다. 8음부터는 12음을 두 줄에 표시하고 제외된 음을 어둡게 한다.
- **아래** — 왼쪽부터 K1~K4에 대응한다. 조작 중인 칸과 값은 금색으로 강조하며 상단 띠에는 노브 번호와 값을 표시한다. 편종과 편경의 전체 이름도 여기서 확인할 수 있다.

**EN** · Four rows show the phases of the 13-, 17-, 23- and 29-step loops. Gold identifies the active wind or plucked pitch. An underline marks the root. The bottom strip follows K1–K4 from left to right and shows the full value while you turn a knob.

![자연음](img/v071/stream.png) ![단축키](img/v071/shortcuts.png) ![정지](img/v071/stop.png)

| 조작 | 동작 | English |
|---|---|---|
| SEL 버튼 0.9초 이상 | 누르는 동안 산문 단축키 확인 | Hold SEL for 0.9 s to show shortcuts |
| SELECT 회전 / HOME을 누르고 SELECT 회전 | 페이지 이동 / 템포 변경 | Turn SELECT for pages. Hold HOME while turning it for tempo. |
| HOME | 시김새, 여백, 장단, 울림 | Ornament depth, space, rhythmic feel, reverb |
| ENV / ENV 한 번 더 | 관악기 / 네 파트 음색 선택 | Wind / tap again to choose all four timbres |
| LFO / LFO 한 번 더 | 저음 / 풍경, 계곡물, 잎새, 바람 총량 | Low voice / tap again for chime, stream, leaves and total ambience |
| ARP / SEQ / FX / GLO | 발현악기 / 타악기 / 공간 / 설정 | Plucked strings / percussion / effects / setup |
| OCT−, OCT+ | 이전 곡, 다음 곡. v0.8.22부터 짧게 누르거나 0.9초간 누르면 한 곡 이동 | Previous / next piece. From v0.8.22, tap or hold for 0.9 s to move once. |
| SEL + PLAY | 투어 켜기·끄기. 켤 때만 2초간 OCT 키 안내 표시 | Toggle the tour. A two-second OCT tip appears only when starting. |
| REC / PLAY | 진행 고정·해제 / 재생·정지 | Freeze or resume / play or rest |
| SAVE 짧게 | 저장. 미저장 상태는 SAVE LED에도 표시한다. 1.5초 이상 길게 누르면 현재 곡이 초기화되므로 주의한다. | Tap to save. Holding for 1.5 s resets the current piece. |

스크린 리더의 WHERE 요청은 현재 화면의 악기와 음, 선법과 음계, 고정·정지 및 미저장 상태를 읽는다. 자동 연주 중 매 음을 발화하지 않는다. 실제 기기에서의 LED, LCD 가독성, 음성 출력은 확인 전이다.

검증은 `tests/scenarios/landscape.amb`에서 화면 캡처와 음성 문자열, 저장 상태를 점검한다. v0.7.0의 산문 기본 편성과 피리·거문고·아쟁·징 평조를 동일한 설정으로 각각 90초 렌더링한 뒤 PCM이 바이트 단위로 일치하는지 확인했다. 패키지 ID는 `FM-1_531000701`이다.


**EN** · Request WHERE for the current voice, note, scale and transport state. A gold dot and the SAVE LED indicate unsaved edits. The simulator and two 90-second PCM comparisons passed. Physical LCD, LED and speech behavior still need a hardware check.
<a id="bamboo"></a>

## v0.8.2 죽림 · Bamboo

![죽림 시뮬레이터 화면 · Bamboo in the simulator](img/v08/Bamboo.png)

산문에서 PRESETS를 왼쪽으로 두 칸 돌린다. E 메나리, 66 BPM, 자유 호흡으로 시작한다. 짧은 부름에서 높은 음으로 올랐다가 낮은 미로 내려온다. 가끔 높은 악구를 생략한다. 대금이 쉴 때는 잎새가 앞으로 나오고, 긴 종지 뒤에는 바람을 더 오래 남긴다. 기본 설정에서는 징·가야금·저음·풍경·물소리를 끈다.

**EN** · Turn PRESETS two steps left from Sanmun. Bamboo starts in E Menari at 66 BPM with free phrasing. A solo flute sometimes skips the upper phrase and descends to E. Leaves swell between calls, with a longer rest after the final cadence.

형식 10은 기존 여덟 슬롯을 보존하고 서울을 인덱스 8에서 9로 옮긴다. 빈자리에 죽림을 넣어 총 열 곡이 된다. v0.8.1에서 저장한 서울의 설정과 현재 곡을 시뮬레이터에서 이전했다. 실기와 웹 전체 빌드 검증은 남아 있다.

**EN** · Format 10 preserves slots 0–7 and moves Seoul from index 8 to 9, placing Bamboo at 8. The simulator verified migration of the active Seoul preset and saved settings. Device and full web builds still need runtime checks.

Linux에서 아래 명령으로 펌웨어 DSP를 렌더링한다. 비교 파일은 산문과 죽림을 각 30초씩 담는다. 86초 독주는 다음 악구가 시작되기 전 바람에서 끝난다.

**EN** · Run on Linux with a C compiler and NumPy. The host DSP writes an 86-second solo and a 60-second comparison (Sanmun then Bamboo, 30 seconds each) under `build/v082`.

```sh
sh tools/render_bamboo.sh
python3 tools/bamboo.py
```

<a id="title"></a>

## v0.8.1 부팅과 업데이트 화면 · Startup and update screens

부팅하면 첫 소리와 함께 타이틀이 0.5초 동안 밝아집니다. 2초간 유지한 뒤 0.5초 동안 어두워지고 현재 곡의 풍경이 열립니다. 버튼이나 건반을 누르거나 노브를 돌리면 즉시 넘어갑니다. 첫 조작도 그대로 적용됩니다.

**EN** · The title fades in over 0.5 seconds as playback starts, stays for 2 seconds and fades to black over 0.5 seconds before the piece appears. Press a button or key, or turn a knob to skip. That first action still takes effect.

업데이트를 시작할 때는 현재 설치된 펌웨어의 화면이 먼저 보일 수 있습니다. v0.8.1 패키지의 로더가 실행되면 작은 타이틀 아래에 진행률과 경고가 나타납니다. 이 단계는 건너뛸 수 없습니다. 재시작할 때까지 전원과 USB 연결을 유지하세요. USB LOST가 뜨면 전원을 유지하고 USB 케이블을 다시 연결하세요.

**EN** · The installed firmware may appear first. Once the v0.8.1 package loader runs, progress and warnings appear below a small title. This step cannot be skipped. Keep power and USB connected until restart. If USB LOST appears, reconnect USB while keeping power on.

부팅용 240×240 RGB565 그림은 `app/title_pixels.inc`에 저장한다. 기존 화면 버퍼를 반 화면씩 재사용한다. `tools/title_build.py`는 기기 빌드 중 임시 복사본에서만 로더 화면을 바꾼다. 120×120 8색 표지를 넣은 로더는 18,917바이트다. 부팅 입력, 업데이트 진입, 진행률, USB 단절과 복구, 완료 표시를 모의 검사했다. 실기와 웹은 아직 확인하지 않았다.

**EN** · The 240×240 RGB565 title reuses the existing canvas in two passes. The build stages a temporary loader with a 120×120 eight-color cover (18,917 bytes for the loader). Simulation covered startup controls, update entry, progress, USB loss and recovery, and completion. Hardware and web checks are pending.

<a id="seoul"></a>

## v0.8.0 서울과 아홉 가지 풍경 · Seoul and nine scenes

산문에서 PRESETS를 왼쪽으로 한 칸 돌리면 서울로 이동한다. 남산 N서울타워와 롯데월드타워, 한강의 아치교를 한 화면에 재구성했다. 연주가 진행되면 차량 불빛이 서로 반대 방향으로 흐른다. 풍경은 곡에 따라 정해지므로 선법이나 음색을 바꿔도 남는다.

**EN** · Turn PRESETS one step left from Sanmun. Seoul combines N Seoul Tower, Lotte World Tower and an arched bridge across the Han River. Headlights move with the beat. Scenes follow the piece even when you change its mode or timbre.

| Sanmun · 산문 | Departures · 공항 | Voices · 오로라 |
|---|---|---|
| ![Sanmun](img/v08/Sanmun.png) | ![Departures](img/v08/Departures.png) | ![Voices](img/v08/Voices.png) |
| **Afternoon · 기와담** | **Night Bus · 심야 버스** | **Shoreline · 등대** |
| ![Afternoon](img/v08/Afternoon.png) | ![Night Bus](img/v08/NightBus.png) | ![Shoreline](img/v08/Shoreline.png) |
| **Glass · 유리** | **Tides · 밤바다** | **Seoul · 한강 야경** |
| ![Glass](img/v08/Glass.png) | ![Tides](img/v08/Tides.png) | ![Seoul](img/v08/Seoul.png) |

서울은 G 평조, 세마치, 96 BPM, 여백 24, 밀도 74, 시김새 49, 울림 61로 시작한다. 편경의 밝은 타격 뒤에 피리와 가야금이 번갈아 들어오며 아쟁이 저음을 잇는다. 더 느긋하게 만들려면 HOME K2로 여백을 늘리거나 ARP K2로 밀도를 낮춘다.

**EN** · Seoul starts in G Pyeongjo at 96 BPM with Semachi, Yeobaek 24, Density 74, Sigimsae 49 and Ullim 61. Pyeongyeong opens the scene, piri and gayageum exchange phrases and ajaeng sustains the low register. Raise HOME K2 or lower ARP K2 to give the voices more room.

저장 형식 9는 형식 3~8의 여덟 슬롯을 유지하고 서울을 마지막에 추가한다. 구버전은 형식 9를 읽지 못한다. 기본 편성에서 산문과 서울은 SEL 길게 누르기로 도움말을 열며, 다른 일곱 곡은 SEL을 짧게 눌러 원형 보기로 전환할 수 있다.

**EN** · Format 9 imports the eight slots from formats 3–8 and appends Seoul. Older versions cannot read format 9. With default sounds, hold SEL for help in Sanmun and Seoul. Tap SEL in the other seven pieces to toggle the original rings.

### 비교 청취 · Listening comparison

Linux에서 C 컴파일러와 Python 3, NumPy로 다음 명령을 실행한다. 시드 101의 호스트 렌더이며 실기 녹음과 CPU 측정은 별도다.

**EN** · On Linux, use a C compiler and Python 3 with NumPy. The host renders use seed 101. The two 90-second files and the 30 + 30 second comparison are in `build/v08/`, Sanmun first. Hardware audio and CPU remain unverified.

```sh
sh tools/render_seoul.sh
python3 tools/seoul.py
```
