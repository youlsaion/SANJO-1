# SANJO-1 v1.0.1-D1 · 장시간 진단 / Long-run diagnostics

FM-1 장시간 청취용 개발판입니다. 정식 v1.0.0과 설정 형식은 같습니다. SEL을 누른 채 PLAY를 한 번 누르고 TOUR가 켜졌는지 확인합니다. 아홉 작품을 모두 들으려면 SEL을 누른 채 K1으로 ORDER 또는 SHUFFLE을 선택합니다. 취침 예약은 꺼 두세요.

**EN** · This FM-1 test build keeps the v1.0.0 settings format. Hold SEL and tap PLAY once to enable TOUR. Use SEL and K1 to choose ORDER or SHUFFLE for all nine pieces. Leave the sleep timer off.

8시간 이상 연주한 뒤 전원을 끄거나 재부팅하기 전에 USB로 연결하고 아래 명령으로 결과를 읽습니다. Python에 mido와 python-rtmidi가 필요합니다. USB 조회는 설정이나 카운터를 바꾸지 않습니다. 별도 전원이 없는 경우 USB를 계속 연결하세요.

**EN** · After at least eight hours, read the results over USB before powering off or rebooting. The command requires mido and python-rtmidi and leaves settings and counters intact. Keep USB connected if it supplies power.

```sh
python tools/diagnostics.py
```

| 항목 / Field | 한국어 | English |
|---|---|---|
| uptime_s / session | 앱 초기화 후 초와 시작 시각 표식. 재부팅 시 모든 RAM 기록이 사라지며 표식은 고유 ID가 아닙니다. | Seconds since app initialization and a start tick hint. Reboot clears RAM. The hint is not unique. |
| tour_s / automatic_turns | 멈춤과 동결을 뺀 투어 누적 초와 자동 진행 횟수. SINGLE 재시작도 포함합니다. | Active tour seconds excluding pause and freeze. Automatic advances include SINGLE restarts. |
| render_avg_pct / render_max_pct | 부팅 후 정지 구간 포함 전체 256프레임 합성 블록의 시간 예산 대비 평균·최대 비율 | Mean and maximum DSP time as a percentage of the 256-frame budget, including stopped transport since boot |
| current_cpu_pct | 플랫폼의 최근 오디오 부하 평활값 | Recent smoothed platform audio load |
| late_blocks / xruns | 합성 예산 초과와 플랫폼 DMA 기한 초과. 같은 사건이 양쪽에 잡힐 수 있습니다. | DSP budget misses and platform DMA overruns may overlap. |
| protection_events | 비정상 수치 또는 과출력으로 보호 기능이 켜진 횟수 | Output guard activations for invalid or excessive signal levels |

누적값은 플래시에 저장되지 않습니다. 전후의 경과 시간과 표식을 함께 비교하세요. 카운터만으로 모든 가청 잡음이나 재부팅을 검출할 수 없으므로 이상이 들리면 작품과 시각을 기록하세요.

**EN** · Counters are never saved to flash. Compare elapsed times and start ticks before and after listening. These counters cannot detect every audible glitch or restart. Note the piece and time if anything sounds wrong.
