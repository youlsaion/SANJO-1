# SANJO-1 모바일 실행 계획 · Android and iOS

**제안 단계** · FM-1 없이 아홉 작품을 기기 안에서 실시간 합성하는 한영 앱을 만듭니다. 첫 버전의 중심은 화면을 끄고 듣는 감상과 간단한 즉흥 연주입니다. 기준 소스는 로컬 v0.9.6의 `0be427d`입니다. 모바일 출시 일정은 [FM-1 로드맵](../ROADMAP.md)과 분리합니다.

**EN** · Proposed standalone, bilingual mobile instrument for offline, screen-off listening and live variation. Prototype against local v0.9.6 commit `0be427d`. The mobile release has its own schedule.

<a id="low"></a>

## 1. 저음 편성 · Low voices

아래 표는 v0.9.6에서 출발한 초기 청취안입니다. 모바일에 v0.9.7을 반영할 때는 [최종 편성 및 음량표](LOW.md)를 사용합니다. 해무는 생황 71, 나머지 여덟 작품은 너울로 정했습니다.

**EN** · This table records the initial v0.9.6 proposal. When porting v0.9.7, use the [updated arrangements and levels](LOW.md), with Saeng 71 for Sea and Neoul for all other pieces.

| 작품 · Piece | v0.9.6 | 초기 제안 | Initial proposal |
|---|---|---|---|
| 산문 Sanmun | Drone 45 | 아쟁 30~35부터 비교. 징과 대금 사이에서 활이 들리도록 조절 | Try Ajaeng at 30–35 under the gong and flute |
| 강산 River | Drone 16 | 저음 끄기. 두 관악기의 문답 유지 | Mute Low to expose the wind dialogue |
| 설경 Snow | Drone 0 | 무음 유지 | Keep muted |
| 해무 Sea | Ajaeng 71 | 유지. 파도와 농현 균형 확인 | Keep and check against the surf |
| 궁 Palace | Drone 23 | 우선 저음 끄기. 생황을 다음 음색 후보로 검토 | Mute first, then audition a saenghwang patch |
| 우중 Rain | Drone 31 | 저음 끄기와 낮은 아쟁을 비교. 거문고 울림 보호 | Compare silence with a quiet bow under geomungo |
| 월하 Moon | Drone 0 | 가야금 독주 유지 | Keep solo strings |
| 죽림 Bamboo | Drone 0 | 대금과 잎새만 유지 | Keep flute and leaves exposed |
| 서울 Seoul | Ajaeng 36 | 유지. 빠른 문답과 겹칠 때만 감쇠 검토 | Retain Ajaeng and check masking during fast replies |

v0.9.6은 Drone과 아쟁이 모두 길게 이어졌습니다. v0.9.7의 아쟁과 생황은 악구에 맞춰 쉬므로 모바일에서도 이 타이밍을 유지합니다.

**EN** · Both low voices sustained in v0.9.6. Preserve the new phrase timing for ajaeng and saenghwang on mobile.

모바일에서 [아쟁](https://www.gugak.go.kr/ency/topic/view/71)의 저음 활과 [생황](https://www.gugak.go.kr/ency/topic/view/74)의 화음을 각각 재생하며 CPU를 측정합니다. 거문고는 기존 Pluck 파트를 활용합니다.

**EN** · Benchmark ajaeng and saenghwang separately on mobile. Keep geomungo on the Pluck part.

**이전 원칙** · 저장값 0은 Neoul, 1은 Ajaeng, 2는 Saeng입니다. 새 음색은 번호를 뒤에 추가합니다. 저음 끄기는 우선 Level 0으로 처리하고 별도 Off 버튼을 만들면 이전 레벨을 기억합니다. 산문은 공통 기본값을 가져오므로 개별 작품 설정과 저장 형식 이전 경로를 모두 시험합니다.

**EN** · Preserve voice IDs 0 (Neoul), 1 (Ajaeng) and 2 (Saeng) and append new ones. Start with level zero for mute and remember the previous level if a mute toggle is added. Test both Sanmun's inherited defaults and per-piece save migration.

## 2. 첫 출시 범위 · First release

| 화면 | 사용자 동작 | English |
|---|---|---|
| 작품 | 아홉 풍경을 큰 그림과 한영 제목으로 탐색하고 탭해 재생 | Browse nine illustrated scenes and tap to play |
| 감상 | 현재 악기, 재생·일시정지, 앞뒤 곡, 투어, 새 연주, 수면 타이머 | Show the active instrument, transport, tour, New Take and sleep timer |
| 연주 | 시김새·여백·장단·울림·Evolve, 악기와 자연음 조절, 작품별 저장과 초기화 | Edit expression, space, rhythm, reverb, variation, timbres and ambience per piece |
| 설정 | 언어, 저전력 표시, 도움말, 오픈소스 고지와 소스 링크 | Language, low-power visuals, help, notices and source links |

첫 실행은 정지 상태로 열고 사용자가 재생을 누르면 시작합니다. 기본 투어는 현재 순서와 5~10분 호흡을 유지합니다. 셔플과 한 곡 반복은 펌웨어와 공통 규칙이 확정된 뒤 추가합니다. 화면 낭독, 큰 글씨, 동작 줄이기를 지원합니다. 첫 버전에는 로그인·광고·분석 SDK·마이크·클라우드가 필요 없습니다.

**EN** · Start on user action. Keep ordered tours and the 5–10 minute cadence. Defer shuffle and single-piece tours until shared rules are ready. Support screen readers, larger text and reduced motion. No account, ads, analytics SDK, microphone or cloud dependency in the proposed first release.

## 3. 공통 엔진 · Shared engine

같은 저장소의 `mobile/core`, `mobile/android`, `mobile/ios`에서 시작합니다. [DSP](../app/dsp/amb.h)는 한 벌만 유지하고 [웹용 연결 코드](../web/app/amb_api.c)의 PCM 변환 방식을 참고합니다. [펌웨어 UI](../app/ui.c)에 있는 투어 시계와 NEW TAKE 동작을 먼저 테스트로 고정한 뒤 기기 버튼과 무관한 C 제어부로 분리합니다.

**EN** · Use three mobile directories in this repository. Compile the existing DSP once per target. Capture firmware behavior in tests before extracting transport, tour timing and New Take from the hardware UI.

1. C 인터페이스로 초기화, 작품 선택, 시드, 재생, 설정 변경, 렌더링, 상태 조회를 제공합니다. 화면 순번과 내부 작품 ID가 다르므로 `en_slot` 매핑을 사용합니다. 저장 데이터에는 작품 ID와 버전을 기록합니다.
2. DSP는 전역 상태를 쓰므로 프로세스당 한 인스턴스만 실행합니다. UI·잠금 화면 명령은 한 곳에서 순서대로 전달합니다. 기존 64칸 큐가 가득 차면 명령을 버리므로 슬라이더 변경은 합치고 곡 전환·정지는 유실되지 않게 별도로 검사합니다. 오디오 스레드에서만 기존 큐와 DSP에 접근하고 화면은 원자적으로 게시된 상태 복사본을 읽습니다.
3. 내부 44.1 kHz 스테레오를 유지합니다. `en_render`의 좌우 교차 정수 출력을 8,388,608로 나눠 float로 바꾸고 실제 출력률에 맞게 한 번만 변환합니다. 버퍼는 미리 준비하고 콜백에서 할당·잠금·파일 접근·UI 호출을 금지합니다.
4. 투어와 수면 타이머는 화면 갱신과 분리합니다. 연주 시간은 렌더링된 프레임을 기준으로 세며 일시정지·통화 중에는 진행하지 않습니다. 화면이 꺼지면 그림 갱신을 멈춥니다.

**EN** · Expose a C API, map menu indices to stable score IDs and version saved data. Keep one DSP owner on the audio thread. Serialize commands, coalesce sliders and test queue overflow while protecting transport. Publish snapshots safely. Convert interleaved integer PCM to float and resample from 44.1 kHz once if needed. Preallocate buffers. Keep clocks running on played frames, suspend them on interruptions and stop offscreen animation.

## 4. 플랫폼별 구현 · Native integration

**Android** · Kotlin과 Jetpack Compose로 화면을 만들고 NDK·CMake로 엔진을 빌드합니다. JNI는 명령과 상태 전달에만 쓰고 [Oboe](https://developer.android.com/games/sdk/oboe/low-latency-audio)에서 C 렌더러를 직접 실행합니다. [MediaSessionService](https://developer.android.com/media/media3/session/background-playback)에 합성 엔진 제어를 연결하는 Player 어댑터를 두고 알림·잠금 화면과 [오디오 포커스](https://developer.android.com/media/optimize/audio-focus)를 처리합니다.

**EN** · Use Compose, JNI for control, NDK/CMake and Oboe for rendering. Connect a custom Player adapter to Media3 for background playback, notifications, lock-screen controls and audio focus.

**iOS** · SwiftUI에서 공통 C API를 호출합니다. [AVAudioEngine과 AVAudioSourceNode](https://developer.apple.com/videos/play/wwdc2019/510/)로 합성하고 [AVAudioSession](https://developer.apple.com/documentation/avfaudio/avaudiosession/category-swift.struct/playback)의 재생 범주와 백그라운드 오디오를 설정합니다. 잠금 화면은 MPNowPlayingInfoCenter와 MPRemoteCommandCenter를 연결합니다. 통화와 출력 경로 변경 시 그래프를 점검합니다.

**EN** · Use SwiftUI with the C API, an AVAudioSourceNode render block, playback audio session and background audio. Connect Now Playing and remote commands, then handle interruptions and route changes.

**공통 정책** · 이어폰 분리 시 즉시 일시정지하고 스피커로 자동 재생하지 않습니다. 통화 종료 시 기존 재생 상태와 OS의 재개 허용 여부를 모두 확인합니다. 재생 중복과 전환 잡음을 막고 시스템 음량을 변경하지 않습니다.

**EN** · Pause on headphone loss. Resume after calls only if previously playing and permitted by the OS. Prevent duplicate playback and route-change pops. Leave system volume alone.

## 5. 진행 순서 · Milestones

개발자 한 명이 두 플랫폼에 순차적으로 집중하고 두 종류의 실기와 Mac을 확보한 경우 **10~14주**를 첫 계획으로 잡습니다. 계정 승인, 외부 베타 대기, 심사·재심사와 펌웨어 병행 일정은 별도입니다.

**EN** · Estimate 10–14 engineering weeks for one developer with test devices and a Mac. Allow additional time for account approval, beta requirements, review and concurrent firmware work.

| 단계 | 기간 | 산출물과 완료 조건 | English |
|---|---|---|---|
| M0 | 1주 | 기준 커밋·시드·PCM 고정, 기기와 개발 계정 점검, 저음 청취안 선택 | Freeze reference renders, check hardware and accounts, select bass presets |
| M1 | 1~2주 | C 엔진 분리. PC에서 9곡 시작·정지·투어·빠른 조작과 저장 복원 검사 | Portable C core with transport, stress and persistence tests |
| M2 | 2~3주 | Android 시제품. 산문 1곡으로 출력·잠금 화면부터 검증한 뒤 9곡 확장 | Android vertical slice with locked-screen Sanmun, then all nine |
| M3 | 2~3주 | iPhone 시제품. 같은 시드와 조작으로 Android와 비교 | iPhone build with matched-seed and control parity checks |
| M4 | 2주 | 한영 화면·원화·타이머·접근성 완성, 실기 장시간 시험 | Finish artwork, localization, timer and accessibility. Run device soak tests |
| M5 | 2~3주 | 비공개 베타, 결함 수정, 상점 자료, 서명 빌드와 단계적 배포 | Closed beta, fixes, store assets, signed builds and staged rollout |

### 출시 기준 · Acceptance

- [ ] 아홉 작품 각각 3개 시드로 90초씩 비교합니다. 동일한 호스트 빌드에서는 PCM 일치를 확인합니다. 서로 다른 플랫폼에서는 변환 전 음표 순서·타이밍과 음량을 먼저 대조하고 출력률 변환 후 음정·길이·클리핑을 확인합니다.
- [ ] 두 플랫폼에서 44.1/48 kHz 경로, 블루투스·유선 연결 해제, 통화, 다른 음악 앱, 잠금 화면, 프로세스 재시작과 저장 마이그레이션을 검사합니다.
- [ ] 플랫폼별 보급형 또는 구형 기기와 최신 기기에서 8시간 TOUR, 빠른 전환 100회, 슬라이더 연속 입력을 시험합니다. 충돌·과출력·의도하지 않은 무음과 자동 스피커 전환은 0회가 목표입니다. 콜백 지연·드롭아웃, 발열과 시간당 배터리 감소량을 기기별로 남깁니다.

**EN** · Test 27 matched 90-second renders, both sample rates, routes, interruptions and save migration. On older and current devices per platform, run eight-hour tours, 100 fast switches and slider stress. Require no crashes, overloads, unintended silence or speaker handoffs. Log callback delays, dropout counts, heat and battery drain.

## 6. 출시 준비 · Distribution

1. Windows에서 Android SDK·NDK·CMake를 점검하고 iOS용 [Mac과 Xcode](https://developer.apple.com/xcode/system-requirements/)를 확보합니다. 회사 배포 계정, 앱 식별자, 서명 키 보관과 복구 담당자를 정합니다. 실제 기기와 TestFlight 접근은 M0에서 확인합니다.
2. 한영 설명·스크린샷·지원 페이지·개인정보 처리방침을 작성합니다. [Google Play Data safety](https://support.google.com/googleplay/android-developer/answer/10787469?hl=en)와 [Apple App Privacy](https://developer.apple.com/app-store/app-privacy-details/)에는 포함한 SDK까지 확인해 실제 동작을 신고합니다.
3. [Google Play 테스트 요건](https://support.google.com/googleplay/android-developer/answer/14151465?hl=en)의 계정별 적용 여부를 확인하고 내부·비공개 테스트와 [TestFlight](https://developer.apple.com/testflight/)로 검증합니다. 제출 직전 [Android 대상 API](https://developer.android.com/google/play/requirements/target-sdk)와 [Apple 제출 요건](https://developer.apple.com/app-store/submitting/)을 다시 확인합니다.
4. [라이선스 기록](../LICENSING.md)과 [MPL FAQ](https://www.mozilla.org/en-US/MPL/2.0/FAQ/)에 따라 포함 파일과 고지, 배포 버전의 해당 소스 제공 경로를 검토합니다. 표지·아홉 원화·로고·서체의 앱 및 마케팅 사용 권한을 확인합니다. 참고 MP3와 FM-1 업데이트 로더는 앱에 넣지 않습니다.

**EN** · Prepare Android and Mac/Xcode environments, signing, recovery ownership and store accounts. Audit SDK data flows and submit accurate disclosures. Check account-specific testing and current store requirements, then beta test on Play and TestFlight. Review source availability, notices and artwork rights. Exclude the reference MP3 and hardware installer.

첫 출시 전 가격과 대상 국가를 확정합니다. 광고 없이 한 번 구매하는 모델을 우선 검토합니다. WAV 내보내기, 녹음, MIDI, AUv3, 클라우드 동기화, FM-1 원격 제어는 이후 후보입니다.

**EN** · Decide pricing and territories before submission. Consider an ad-free paid download. Defer export, recording, MIDI, AUv3, sync and remote FM-1 control.
