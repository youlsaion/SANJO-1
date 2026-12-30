# SANJO-1 로드맵 · Roadmap to v1.0

**v1.0의 목표는 FM-1을 켜고 하루 종일 들어도 편안한 국악 앰비언트 악기입니다.** 산문·강산·설경·해무·궁·우중·월하·죽림·서울의 개성을 살리면서 작품 간 음량, 전환의 자연스러움, 장시간 안정성을 우선합니다.

**EN** · SANJO-1 v1.0 should be comfortable to leave playing all day. Preserve the character of all nine pieces while improving perceived loudness, transitions and reliability on the FM-1.

## 출발점 · Baseline

| 버전 | 확인한 상태 | English |
|---|---|---|
| [v0.8.23](docs/RELEASE-0.8.23.md) | 정식 배포 완료. FM-1 설치와 재부팅 확인 | Published and booted on hardware |
| [v0.9.0~v0.9.6](docs/TAKES.md) | 즉흥 변주, NEW TAKE, Evolve 구현. PC에서 1시간 TOUR와 1,152개 작품·시드 조합 검사 완료 | Variation features implemented. One simulated hour and 1,152 piece/seed combinations tested |
| v0.9.9 | main에 반영한 기준 커밋 c2f99d1 | Baseline on main at c2f99d1 |
| [v1.0.0-RC1A](docs/RC1A.md) | develop에서 실기 검증 준비 | Hardware test build on develop |
| [RC1B–RC1D](docs/RC1D.md) | 음량·순회·장시간 편성·풍경·취침 구현과 PC 검사 완료. 실기 검증 대기 | PC tests complete. FM-1 checks pending |
| [RC1E](docs/RC1E.md) | 아홉 영문 제목과 한글 명패를 함께 표시 | English titles in title case beside the Korean nameplates |
| [RC1F](docs/RC1F.md) | 풍경 표시와 곡 전환 개선. 실기 설치·부팅 확인 | Chime indicator and smoother transitions. Installed and booted on FM-1 |
| [RC1G](docs/RC1G.md) | 악대와 Jul, 풍경 아이콘, 아홉 작품의 움직임 개선 | AKDAE and Jul, refined wind chime and clearer motion in nine scenes |
| [RC1H](docs/RC1H.md) | 자연·여백 및 악기 10종의 한영 제목 | Bilingual titles for Nature, Space and ten instruments |
| [RC2](docs/RC2.md) | 에뮬레이터 검증 및 펌웨어 빌드 완료. 실기 검증 대기 | Emulator checks and package build complete. Device tests pending |
| [RC2A](docs/RC2A.md) | SEL·GLO 안내 분리, 자연 K4로 바람 조절 통합 | Separate SEL and GLO help, reserve Baram for NATURE K4 |

정식판은 [v1.0.0](https://github.com/youlsaion/SANJO-1/releases/tag/v1.0.0)입니다. [검증 기록](docs/PREFLIGHT-1.0.0.md)에서 RC2A 장시간 청취 결과와 실기·등록 점검 항목을 확인하세요.

**EN** · The stable release is v1.0.0. See the [1.0.0 release checklist](docs/PREFLIGHT-1.0.0.md) for RC2A listening observations and outstanding device and Hub checks.

## v0.9.7 · 음량과 음색 · Mastering and timbre

저역 지속음의 이름을 너울(Neoul)로 바꾸고 해무에는 생황을, 다른 여덟 곡에는 너울을 배정했습니다. [v0.9.7 PC 측정](docs/LOW.md)에 작품별 음량과 피크를 기록했습니다. 실기 청취와 CPU 검증은 남아 있습니다.

**EN** · Sea uses saenghwang. The other eight pieces select Neoul, the renamed sustained low voice. See [v0.9.7 PC levels and peaks](docs/LOW.md). Hardware listening and CPU checks remain open.

- [ ] 여러 연주에서 작품 전체의 Integrated LUFS, 실제 발음 구간의 Short-term LUFS, True Peak와 자연음 비율을 측정합니다. 설경처럼 침묵이 긴 작품은 첫 타격과 지속음도 따로 비교합니다.
- [ ] 가야금의 발현과 농현, 거문고의 술대와 목재 울림, 아쟁의 활과 떨림, 대금의 청과 호흡, 피리의 고역, 징의 맥놀이, 편종과 편경의 음색 차이를 점검합니다.
- [ ] 해무를 포함해 최대 리버브·딜레이, 연속 타격, 빠른 전환에서 비정상 수치와 출력 고착을 검사합니다. 기존 보호 기능을 검증하고 필요한 경우 DC 제거, 리미터, 음소거와 복구를 보강합니다.

**완료 기준** — 같은 MASTER에서 곡마다 음량을 다시 조절할 필요가 없는지 비교 청취합니다. 피크와 음량 측정표, 수정 전후 WAV, 이상 출력 검사 결과를 남깁니다.

**EN** · Compare integrated and short-term loudness, true peaks and ambience across takes. Check individual instruments, especially exposed attacks after silence. Stress the output protections with maximum effects and rapid changes. Keep matched before/after WAVs and measurements showing whether the nine pieces play comfortably at one master setting.

## v0.9.8 · 연주의 연속성 · Continuous performance

- [x] TOUR, OCT−/OCT+, PRESETS, NEW TAKE에서 잔향과 자연음 유지. 전환 부하와 정적 메모리 [PC 검사](docs/TOUR.md) 완료.
- [x] 대금의 청, 가야금 발현 위치, 아쟁 활 압력, 징 타격과 감쇠에 Evolve 연동 변화 적용.
- [ ] 실기 전환 부하와 청취 피로도 확인.

**EN** · All four transition paths retain the room and natural ambience. Evolve controls slow changes in the four instruments. PC measurements are logged. Hardware load and listening fatigue remain open.

**완료 기준** — 서울에서 산문으로 돌아오는 구간을 포함해 모든 자동 전환과 수동 전환을 녹음합니다. 클릭·팝, 잔향 절단, 갑작스러운 음량 상승을 확인하고 같은 작품을 30분 이상 들어 반복감과 피로도를 평가합니다.

**EN** · Carry ambience and reverb tails across automatic and manual changes, including New Take. Measure transition overhead and keep slow timbre changes close to the player's settings. Review recorded transitions, including Seoul back to Sanmun, for cuts, clicks and jumps. Listen to one piece for at least 30 minutes.

## v0.9.9 · 조작과 안정화 · Controls and stability

SEL + PLAY는 투어 켜기·끄기로 유지합니다. 재생 순서는 별도 설정으로 선택하고, 기존 곡당 5~10분과 수동 이동 후 타이머 재시작을 유지합니다.

**EN** · Keep SEL + PLAY as the tour toggle. Select the order separately, retain 5–10 minutes per piece and restart the timer after manual navigation.

| 모드 | 동작과 확인 사항 | English |
|---|---|---|
| ORDER | 아홉 작품을 순서대로 재생하고 서울 다음에 산문으로 복귀 | Play in order and wrap from Seoul to Sanmun |
| SHUFFLE | 한 바퀴에 각 작품을 한 번씩 재생하고 바퀴 경계에서 같은 곡의 연속 재생 방지 | Play each piece once per cycle without adjacent repeats across cycles |
| SINGLE | 현재 작품을 유지하고 매번 새 연주로 시작 | Stay on one piece and generate a fresh take each time |

- [x] SETUP 버전·CPU·미저장 표시, 수동 표지 버전, 저전력 알림, 5분 후 감광 옵션 적용.
- [x] 세 TOUR 모드, 저장 후 재시작, 단축키와 화면 읽기 시뮬레이션 검사.
- [ ] FM-1에서 HELP와 실제 키 동작, 밝기, 배터리 알림을 최종 대조.

**EN** · Version, CPU, unsaved and low-battery indicators and optional dimming are implemented. The simulator passed tour, persistence, shortcut and reader checks. Confirm the controls, help, display and battery warnings on hardware.

## v1.0.0-RC1 · 배포 준비 · Release preparation

- [x] `gh-pages` 배포용으로 한영 홈페이지를 준비합니다. 타이틀, 아홉 작품 그림과 미리듣기, 웹 에뮬레이터, 다운로드, 설명서, FAQ, I-ON SIDE-B 로고와 원작 크레딧을 포함합니다.
- [x] 브라우저에서 작품 선택, 시김새·여백·자연음 조절, NEW TAKE와 TOUR를 확인합니다. 웹 설치 도구는 연결·버전 확인, 업데이트 안내, 진행률, 재부팅 확인과 실패 시 복구까지 검증한 뒤 공개합니다.
- [x] [릴리스 워크플로](.github/workflows/release.yml)와 [사이트 배포 스크립트](tools/publish_pages.sh)의 패키지명, 기기 식별자, 플래시 설정을 SANJO-1에 맞게 검증합니다.
- [x] [한영 설명서](docs/MANUAL.md)와 [PDF](docs/SANJO-1-1.0.0-RC1.pdf)에 빠른 시작, 작품·악기·선법 소개, 조작표, 변주, USB 오디오·MIDI, 저장·초기화·복구, 문제 해결과 [라이선스](LICENSING.md)를 담습니다.

브라우저와 호스트 검증을 마쳤습니다. [배포 준비](BUILDING.md)는 develop에 포함하며 공개 사이트 전환, 태그 빌드와 실기 설치 검증은 별도입니다. 웹 설치 기능은 제공하지 않습니다.

**EN** · Browser controls and host tests passed. The bilingual site, manual and packaging checks are staged on develop. Public deployment, the tagged CI run and hardware validation remain separate. No web installer is exposed.


## v1.0.0-RC1A · 아홉 풍경과 연주 · Nine scenes and arrangements

[아홉 작품과 테스트 순서](docs/RC1A.md)를 기준으로 실제 FM-1에서 저장 설정과 새 기본값을 비교합니다. 특히 강산의 템포, 궁·월하의 관악기, 해무의 출력, 서울의 구간별 음량을 먼저 확인합니다. 결과를 기록하기 전에는 아래 실기 항목을 완료로 표시하지 않습니다.

**EN** · Compare saved and factory settings on FM-1. Prioritize River tempo, Palace and Moon wind levels, Sea output integrity and Seoul dynamics. Keep RC2 hardware checks open until measured.

## v1.0.0-RC1B · 음량과 출력 보호 · Mastering

같은 조건의 5분 연주로 아홉 곡의 통합 음량과 트루 피크를 측정합니다. 곡별 음량을 조정하되 설경과 해무의 여백은 유지합니다. 좌우 채널에 같은 피크 감쇄를 적용하고 비정상 신호를 차단합니다. 실기 USB 측정은 별도로 기록합니다.

**EN** · Measure integrated loudness and true peaks over matched five-minute renders. Trim each piece while preserving Snow and Sea dynamics, link stereo peak control and mute invalid output. Track FM-1 USB measurements separately.

## v1.0.0-RC1C · 장시간 연주와 순회 · Long listening

약 5분 단위의 편성과 최근 악구를 기억해 긴 연주의 반복을 줄입니다. 자동 순회는 6초 감쇠와 4초 상승 동안 잔향과 자연음으로 두 곡을 연결하고 수동 이동은 빠르게 유지합니다. 합성 엔진은 하나만 실행합니다.

**EN** · Retain recent arrangements and phrases across five-minute cycles. Use a six-second fade out and four-second fade in for automatic transitions with ambience and tails from one engine. Keep manual transitions short.

## v1.0.0-RC1D · 풍경과 취침 · Motion and sleep

아홉 풍경에 작은 움직임을 더하고 SEL + K4로 취침 시간을 15·30·60·90·120분 중 선택합니다. 마지막 30초에 출력을 줄이고 연주를 멈춘 뒤 화면을 어둡게 합니다. PLAY로 복귀합니다.

**EN** · Add subtle motion to all nine scenes and a 15/30/60/90/120-minute sleep timer on SEL + K4. Fade the final 30 seconds, stop and dim. Press PLAY to resume.

## v1.0.0-RC1E · 작품명 · Piece titles

산문은 Mountain Temple로, 강산은 Winding River로 표시합니다. [아홉 작품의 화면](docs/RC1E.md)과 음성 안내, 웹 데모, 설명서에 같은 표기를 씁니다. 곡 번호와 연주 설정은 유지합니다.

**EN** · HOME, spoken prompts, web demo and guide share the nine English titles. Piece IDs and musical settings are unchanged.

## v1.0.0-RC1F · 처마 풍경과 전환 · Chime and transitions

처마 풍경의 타격을 표시하고 아홉 장면의 움직임을 160ms마다 갱신합니다. 배경 그림은 1.28초, 자연음은 약 5초에 걸쳐 전환합니다. 실기에서 우중 전후의 소리와 화면 전환 중 부하를 다시 확인합니다.

**EN** · Wind chime strikes now have a dedicated icon. All nine scenes animate at 160 ms intervals, with a 1.28-second dissolve and roughly five seconds of ambience blending. Check the changes around Night Rain and measure CPU during scene changes on hardware.

## v1.0.0-RC2 · 출시 전 검사 · Release checks

[RC2 검증 기록](docs/RC2.md)에 빌드 식별자와 측정 조건, 결과, 실기 점검표를 정리했습니다. 실기 8시간 TOUR, USB 녹음, CPU 여유, 빠른 전환과 복구 확인은 열려 있습니다.

**EN** · See the RC2 report for build details, emulator results and open hardware checks, including the eight-hour TOUR, USB recordings, CPU headroom, switching and recovery.

| 검사 | 통과 기준 | English |
|---|---|---|
| 실기 TOUR | 8시간 이상 연속 재생. 드롭아웃·큰 잡음·출력 고착·예기치 않은 재부팅 0회 | At least 8 hours with no dropouts, noise bursts, stuck output or unexpected restarts |
| 음량·CPU | 9곡 모두 USB 녹음. 최대 이펙트와 전환 중 CPU 최고치 및 처리 여유 기록 | Record all nine via USB and log peak CPU and headroom under maximum effects and transitions |
| 변주·전환 | 작품별 100개 이상 시드로 시뮬레이션. 실기에서 100회 이상 빠른 전환 후 정상 재생 | Simulate at least 100 seeds per piece and verify playback after 100 or more rapid hardware changes |
| 설정·연결 | v0.8.23에서 업데이트 후 설정 호환, 저장·재부팅, USB 재연결, MIDI, Freeze와 Panic 확인 | Verify migration from v0.8.23, save/reboot, USB reconnection, MIDI, Freeze and Panic |
| 오류·복구 | 외부 수학 라이브러리의 [시프트 경고](docs/TAKES.md)를 검토하고 처리 근거 기록. 업데이트 실패 시 복구 절차 검증 | Document disposition of the upstream shift warning and verify update recovery |
| 배포 재현 | 깨끗한 클론에서 [빌드와 테스트](BUILDING.md) 재현. 설치 파일명, 버전, SHA-256, 링크, 한영 문서 대조 | Rebuild and test from a clean clone. Check filenames, version, SHA-256, links and bilingual docs |

## v1.0.0 · 정식 출시 · Stable release

1. 검증한 `develop`을 `main`에 병합합니다. 최종 버전 표기와 변경 이력을 확인하고 해당 커밋에 `v1.0.0` 태그를 붙입니다.
2. 태그에서 최종 패키지를 빌드하고 설치·재부팅을 확인합니다. 펌웨어, 메타데이터, SHA-256, 미리듣기, 작품별 WAV, 한영 PDF와 릴리스 노트를 GitHub Release에 게시합니다.
3. 홈페이지와 README의 설치 링크를 갱신합니다. 공개 파일을 다시 받아 해시와 버전을 대조하고 웹 데모와 복구 안내를 확인합니다.

**EN** · Merge the verified development branch into `main`, check the changelog and tag the final commit. Build from the tag, verify installation and restart, then publish the firmware, metadata, checksums, audio, bilingual PDF and notes. Update the site and README, download the public files again and verify hashes, versions, demo and recovery instructions.

## Android와 iOS · Mobile

[모바일 실행 계획](docs/MOBILE.md)에 따라 v0.9.6의 C 엔진으로 독립 앱을 시험합니다. FM-1 정식 출시와 별도로 진행하고 스토어 배포 전 두 플랫폼에서 재생과 복구를 검증합니다.

**EN** · The [mobile plan](docs/MOBILE.md) starts with the v0.9.6 C engine. Mobile delivery runs independently of the FM-1 release, with playback and recovery tests on both platforms.

## v1.1 이후 · Later releases

**Replay**를 우선 검토합니다. SEL + REC는 후보 단축키입니다. 같은 연주를 재현하려면 시드, 전개 방식, 시작 설정과 초기 상태가 필요합니다. 실시간 노브 조작까지 재현하려면 별도 이벤트 기록이 필요합니다. 현재 NEW TAKE 번호는 세션 내 요청 횟수입니다.

**EN** · Explore Replay first, with SEL + REC as a candidate shortcut. Capture the seed, form, settings and initial state. Reproducing live edits also requires an event log. The current New Take counter only counts requests in the session.

추가 후보는 해금·단소·소금·양금·장구, 제주·경주·한강·설악·다도해 등의 새 작품, Composer, 시간대별 연주와 수면 타이머, 프리셋 가져오기·내보내기, 외부 MIDI 합주, PC 독립 실행형과 VST3·AU 플러그인입니다.

**EN** · Other candidates include new instruments and regional pieces, Composer, time-of-day variations, a sleep timer, preset exchange, external MIDI ensembles, a desktop instrument and VST3/AU plug-ins.
