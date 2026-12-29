# v0.9.7 · 너울과 생황 · Neoul and saenghwang

너울(Neoul)은 기존 Drone의 이름을 바꾼 저역 지속음입니다. 해무에서는 파도 사이로 생황이 두 번씩 짝을 지어 들어옵니다. 나머지 여덟 작품은 너울을 선택하며, 레벨 0인 세 곡에서는 들리지 않습니다.

**EN** · Neoul is the original sustained low voice, formerly called Drone. In Sea, saenghwang enters in pairs between waves. The other eight pieces select Neoul, silent at level zero in three of them.

| 작품 · Piece | AKDAE K3 Mit-eum | LFO K1 |
|---|---|---:|
| 산문 Sanmun | Neoul | 45 |
| 강산 River | Neoul | 16 |
| 설경 Snow | Neoul | 0 |
| 해무 Sea | Saeng | 71 |
| 궁 Palace | Neoul | 23 |
| 우중 Rain | Neoul | 31 |
| 월하 Moon | Neoul | 0 |
| 죽림 Bamboo | Neoul | 0 |
| 서울 Seoul | Neoul | 36 |

저장 번호는 Neoul 0, Ajaeng 1, Saeng 2입니다. 이전 기본 음색과 레벨이 모두 일치하는 경우에만 새 편성을 불러옵니다. 직접 같은 조합을 저장한 경우도 포함됩니다. 이후 SAVE를 짧게 누르면 다음 부팅부터 사용자가 고른 음색이 유지됩니다.

**EN** · Stored IDs are Neoul 0, Ajaeng 1 and Saeng 2. Loading older saves updates matching factory voice and level pairs, including manually saved exact matches. Tap SAVE to retain subsequent choices across restarts.

## 초기 개발판 기록 · Original development build

아래 편성과 측정값은 너울 수정 전 v0.9.7의 기록입니다. 현재 기본값은 위 표를 참고하세요.

**EN** · The following arrangements and measurements describe the earlier v0.9.7 build before the Neoul revision. Use the table above for current defaults.

산문과 서울에서는 악구를 여닫는 여백에 아쟁이 들어옵니다. 해무에서는 두 번 활을 쓴 다음 한 번 쉬고 다시 두 번 연주합니다. 활을 뗀 뒤에도 파도와 잔향은 이어집니다. 궁에서는 여섯 타격 중 첫째·셋째·여섯째 뒤에 생황이 응답합니다.

**EN** · Ajaeng frames the phrases in Sanmun and Seoul. Sea leaves a wave between two pairs of strokes while the surf and room decay continue. In Palace, saenghwang answers strikes one, three and six.

HOME에서 GLO를 누른 뒤 AKDAE K3 Mit-eum으로 음색을 고르고 LFO K1으로 레벨을 조절합니다. 저장 번호는 Drone 0, Ajaeng 1, Saeng 2입니다. 기존 저장값을 불러오면 아래 기본 편성과 다를 수 있습니다. 저음이 꺼진 작품에는 아쟁이 선택되어 있습니다.

**EN** · From HOME tap GLO, select a voice with AKDAE K3 Mit-eum and adjust LFO K1. Stored IDs are Drone 0, Ajaeng 1 and Saeng 2. Existing saves can override the factory settings below. Muted presets have Ajaeng selected.

## 비교 청취 · Listening comparison

아홉 작품마다 시드 101, 2849, 17912로 두 버전을 각각 90초씩 렌더링했습니다. 표의 두 LUFS 열은 세 연주의 통합 음량 평균입니다. 마지막 두 열은 v0.9.7에서 3초 구간 최대 음량 추정치와 4배 오버샘플링 피크 추정치입니다. 수치는 페이드 처리 전 원본 기준입니다.

**EN** · Each version uses three 90-second renders per piece with seeds 101, 2849 and 17912. The two integrated columns average those takes. The final columns estimate maximum three-second loudness and 4× oversampled peak for v0.9.7 before fades.

| 작품 · Piece | Low v0.9.6 → v0.9.7 | v0.9.6 LUFS | v0.9.7 LUFS | 3 s LUFS | dBTP |
|---|---|---:|---:|---:|---:|
| 산문 Sanmun | Drone 45 → Ajaeng 35 | −20.09 | −19.68 | −15.63 | −4.06 |
| 강산 River | Drone 16 → 0 | −19.15 | −19.16 | −16.80 | −8.19 |
| 설경 Snow | 0 → 0 | −24.39 | −24.39 | −18.88 | −4.08 |
| 해무 Sea | Ajaeng 71 → 71 | −20.02 | −22.28 | −18.27 | −10.05 |
| 궁 Palace | Drone 23 → Saeng 52 | −19.33 | −19.27 | −15.45 | −5.73 |
| 우중 Rain | Drone 31 → 0 | −19.17 | −18.76 | −16.19 | −1.72 |
| 월하 Moon | 0 → 0 | −16.29 | −16.29 | −13.71 | −2.41 |
| 죽림 Bamboo | 0 → 0 | −15.95 | −15.95 | −12.15 | −4.11 |
| 서울 Seoul | Ajaeng 36 → 36 | −19.51 | −19.34 | −15.29 | −2.37 |

산문은 시드 17912, 다른 곡은 101로 비교합니다. A/B 파일은 앞 30초가 v0.9.6, 뒤 30초가 v0.9.7입니다. 44.1 kHz 스테레오 16비트 WAV에 같은 출력 배율을 적용했습니다. 독주 두 파일은 자연음과 다른 악기를 끄고 도입부 일부를 잘랐습니다.

**EN** · Compare seed 17912 for Sanmun and 101 elsewhere. Each stereo 44.1 kHz 16-bit A/B WAV plays 30 seconds of v0.9.6 followed by 30 seconds of v0.9.7 at the same gain. Solos mute other layers and trim initial silence.

## 검증 범위 · Validation

PC에서 36가지 편성, 아홉 작품별 128개 시드, 최대 에코·리버브에서 빠른 음색 전환과 연속 타격, 저장 복원, 웹 앱과 에뮬레이터를 검사했습니다. 1시간 TOUR의 분당 피크는 −22.8~−10.0 dBFS였고 저장 쓰기는 없었습니다. [이전 검사](TAKES.md)와 같이 외부 수학 헤더의 시프트를 임시 사본에서만 바꿔 ASan·UBSan 검사를 진행했고 아홉 곡 시드 101의 PCM이 일치했습니다.

**EN** · PC tests covered 36 ensembles, 128 seeds per piece, rapid voice changes and repeated strikes at maximum echo and reverb, saves, web app and emulator. An hour of simulated TOUR showed minute peaks of −22.8 to −10.0 dBFS with no writes. As in the previous tests, sanitizer runs used a temporary unsigned-shift fix in the external math header. Seed 101 PCM matched across all nine pieces.

해무는 쉼이 늘어 평균 음량이 2.26 LU 낮아졌습니다. 설경과 죽림의 음량 차이는 여전히 약 8.4 LU입니다. 작품별 최종 음량 조정, FM-1 CPU와 USB 출력은 실기 검증 대상으로 남깁니다.

**EN** · Sea averages 2.26 LU lower with the extra rests. Snow and Bamboo still differ by about 8.4 LU. Final balancing, FM-1 CPU load and USB levels await hardware tests.
