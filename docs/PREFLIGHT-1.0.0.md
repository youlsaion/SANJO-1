# 1.0.0 공개 전 확인 · Preflight

로컬 빌드 D5F133DB의 패키지는 622,073바이트이며 업데이트 로더를 포함합니다. 식별자는 FM-1_531010000, 플래시는 856014와 B36014입니다. [체크섬](../firmware/sanjo-1.0.0.fwsc.sha256)과 메타데이터를 대조했습니다. 호스트 35개 검사와 별도로 웹 앱, 에뮬레이터, 아홉 작품의 화면·출력·단축키 검사를 통과했습니다.

**EN** · Local build D5F133DB includes the update loader. The 622,073-byte package, metadata, flash IDs and digest were checked. All 35 host checks passed, as did separate web app, emulator and nine-scene tests.

RC2A를 약 12시간 청취한 뒤 죽림 ORDER를 확인했습니다. 마지막 30초의 CPU는 평균 47.5%, 범위 46~50%였습니다. USB 입력은 사실상 무음이었고 전체 재생 시간이나 재부팅 이력은 확인되지 않았습니다. [RC2 실기 점검과 fastmath.h 경고](RC2.md)는 별도로 검토합니다. RC2A에서 V15로 전환할 때 쓰기 전 USB 인식 오류가 발생해 전원을 다시 켜고 연결했습니다. 이후 [정식판 설치와 복귀](RELEASE-1.0.0.md)를 완료했고 두 번 모두 SETUP에서 1.0.0을 확인했습니다.

**EN** · After roughly 12 hours of reported listening on RC2A, Bamboo Grove was in ORDER. The 30-second CPU sample averaged 47.5% (46–50%). USB audio was effectively silent. Continuous uptime and resets were not verified. Review the RC2 hardware checklist and upstream shift warning. A USB enumeration error before writing V15 from RC2A required a power cycle and reconnect. The [subsequent installations and switch back](RELEASE-1.0.0.md) succeeded. SETUP showed 1.0.0 after both installs.

## GitHub와 허브 · GitHub and Hub

1. 설정을 보존하고 정식 파일로 V15 → SANJO-1, 다른 펌웨어 → SANJO-1, SANJO-1 → 다른 펌웨어를 각각 실기에서 확인합니다. 버전과 복귀 경로, 해무와 전환 중 출력 및 CPU를 기록합니다.
2. 검증한 develop을 main에 병합합니다. v1.0.0 태그를 올리면 이 버전은 실기 확인을 위해 검증 후 초안에서 멈춥니다. CI 파일의 출처와 해시를 확인하고 로컬과 다르면 CI 파일로 다시 검사합니다.
3. [릴리스 노트](RELEASE-1.0.0.md)의 상대 링크를 공개 주소로 바꿉니다. 펌웨어, 메타데이터, 체크섬, 설명서, 영상과 음원을 첨부한 뒤 공개합니다. 내려받아 다시 검증합니다. Pages 배포 후 데모를 확인하고 fmhub.json에 play 주소를 추가합니다.
4. [카탈로그](https://thefirmwarehub.com/catalog.json) 조회 시 FM-1_531은 없었습니다. 예약은 아니므로 재확인합니다. main의 카드·영상·PDF를 확인하고 음원 권리와 설치 결과를 확인한 뒤 [등록 양식](https://thefirmwarehub.com/submit/)에 저장소와 실기 결과를 제출합니다. 이메일 링크를 열고 받은 코드를 fmhub.json에 반영해 푸시합니다.

**EN** · Save settings and test installation from V15 and another firmware, then switch away. Log versions, Sea Mist, transitions and CPU. Merge verified develop into main. Tag v1.0.0. This version stays in draft for hardware verification. Verify CI provenance and hashes, retest different bytes and attach the guide, checksums, metadata, firmware and media with public notes links. Recheck downloads and Pages before adding play. FM-1_531 was absent from the catalog, not reserved. Recheck it, the main assets and rights, then submit test results, follow the email link and push the supplied verification code in fmhub.json.

영상은 1.0.0 에뮬레이터의 산문·죽림·월하를 녹화했습니다. 아홉 곡 WAV는 1.0.0과 DSP 및 렌더러가 동일한 RC2의 시드 101 출력에 마지막 6초 페이드만 적용했습니다. 참고 MP3는 사용하지 않았습니다.

**EN** · The film captures the 1.0.0 emulator. The nine five-minute WAVs use RC2 seed 101 with the same DSP and renderer as 1.0.0 and a six-second fade-out. The reference MP3 is excluded.
