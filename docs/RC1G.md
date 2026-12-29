# SANJO-1 v1.0.0-RC1G · 악대와 풍경 · Ensemble and wind chime

[펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC1G.fwsc) · [SHA-256](../firmware/sanjo-1.0.0-RC1G.fwsc.sha256) · [설치와 복구 · Installation and recovery](GUIDE.md) · [PDF](SANJO-1-1.0.0-RC1G.pdf)

필요한 설정은 설치 전에 SAVE로 저장하세요. 재부팅까지 전원과 USB를 유지하세요. HOME에서 GLO를 세 번 누르면 SETUP에서 버전을 확인할 수 있습니다.

**EN** · Press SAVE to keep edits before installing. Keep USB and power connected through restart. From HOME tap GLO three times to check the version in SETUP.

## 조작 · Controls

![악대 · AKDAE](img/rc1g/Akdae.png) ![자연음 · Nature](img/rc1g/Punggyeong.png)

HOME에서 GLO를 한 번 눌러 악대를 엽니다. K1 Soom은 관악기, K2 Jul(줄)은 가야금과 거문고, K3 Mit-eum은 저음, K4 Dudeurim은 타악기를 고릅니다. GLO를 한 번 더 눌러 NATURE를 열면 K1 Punggyeong으로 풍경 소리를 조절합니다.

**EN** · Tap GLO from HOME for AKDAE. Soom selects winds, Jul selects gayageum or geomungo, Mit-eum selects the low voice and Dudeurim selects percussion. Tap GLO again to adjust the wind chime with NATURE K1 Punggyeong.

![풍경 · Wind chime](img/rc1g/Bell.png) ![피리 · Piri](img/rc1g/Piri.png)

풍경의 종과 물고기를 가늘게 그리고 줄을 중앙에 맞췄습니다. 아홉 작품에서 안개, 물결, 눈비, 잎사귀와 도시 불빛의 움직임을 키웠습니다. 피리와 대금의 Colour를 제거해 K4만 돌려도 옛 화면으로 전환되지 않습니다. 이전 Colour 값은 불러올 때 SANJO-1 음원으로 복원합니다. SEL+K4는 취침 타이머입니다.

**EN** · The slimmer bell and fish share a centered cord. Motion is more visible across all nine scenes. K4 alone no longer switches Piri or Daegeum to the old Colour engine. Older Colour settings load with SANJO-1. SEL+K4 still controls sleep.

## 확인 결과 · Verification

빌드 `4866DF6A`의 패키지 검사, 자동 테스트 32개와 별도 웹 에뮬레이터 검사를 통과했습니다. FM-1에 설치 후 재부팅하고 USB 화면 판독으로 SETUP의 `1.0.0-RC1G`, 악대의 `Jul Gayageum`, NATURE의 `Punggyeong 70`을 확인했습니다. 위 그림은 에뮬레이터에서 캡처했습니다. 이번에는 실기 장시간 부하 검사와 USB 녹음을 하지 않았습니다.

**EN** · Build `4866DF6A` passed package verification, 32 automated checks and separate web emulator tests. After installation and restart, the FM-1 screen reader confirmed the version, Jul Gayageum and Punggyeong 70. Screenshots are from the emulator. No extended device load test or USB recording was performed.
