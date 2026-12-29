# SANJO-1 v1.0.0-RC1E · 아홉 작품의 영문 제목 · Nine English titles

[FM-1 펌웨어](../firmware/sanjo-1.0.0-RC1E.fwsc) · [SHA-256](../firmware/sanjo-1.0.0-RC1E.fwsc.sha256) · [한영 설명서 / PDF](SANJO-1-1.0.0-RC1E.pdf)

RC1E는 [RC1D](RC1D.md)의 연주와 설정을 유지하고 작품명의 영문 표기를 바꿉니다. 한글 명패와 낙관 오른쪽에 제목을 표시하며, 눈과 나뭇잎처럼 밝은 배경에서도 글자가 보이도록 외곽선을 넣었습니다. 화면 읽기와 웹 데모에도 같은 제목을 사용합니다.

**EN** · RC1E retains RC1D playback and settings. English titles appear beside the Korean nameplates and seals. Outlines improve contrast on bright backgrounds. Spoken prompts and the web demo use the same titles.

![아홉 작품의 HOME 화면 · Nine emulator HOME screens](img/rc1e/Scenes.png)

| 순서 · Order | 작품 | English title |
|---|---|---|
| 1 | 산문 | Mountain Temple |
| 2 | 강산 | Winding River |
| 3 | 설경 | Winter Lights |
| 4 | 해무 | Sea Mist |
| 5 | 궁 | Royal Palace |
| 6 | 우중 | Night Rain |
| 7 | 월하 | Moonlight |
| 8 | 죽림 | Bamboo Grove |
| 9 | 서울 | Seoul |

## 실기 점검 · Hardware checklist

설치 전에 필요한 설정을 저장하고 [설치·복구 절차](GUIDE.md)를 읽으세요. 위 파일의 SHA-256을 대조하고 RC1E 한 파일만 설치합니다. USB 식별자는 앞선 후보판과 같으므로 재시작 후 SETUP에서 `1.0.0-RC1E`를 확인하세요. 빌드 번호는 `CA2DFF4F`입니다.

**EN** · Save wanted settings, read the installation and recovery guide, verify the checksum and install only RC1E. Earlier candidates share the USB identifier. Confirm the version in SETUP after reboot. The build ID is shown above.

HOME에서 OCT+로 한 곡씩 이동해 한글과 영어가 일치하는지 확인합니다. 특히 설경의 지붕과 죽림의 달 가까이에서 끝 글자가 잘 보이는지 살펴보세요. 서울에서 한 번 더 누르면 산문으로 돌아옵니다.

**EN** · Step through HOME with OCT+ and compare each pair of titles. Check the last letters near the snowy roof and the moon in Bamboo Grove. One more press after Seoul returns to Mountain Temple.

PC에서 로더와 패키지, 화면 읽기를 포함한 호스트 검사와 웹 에뮬레이터 조작을 확인했습니다. 실기 설치와 화면 확인은 남아 있습니다.

**EN** · PC checks cover the loader, package, host scenarios including spoken prompts, and web emulator controls. Installation and display checks on the FM-1 remain pending.
