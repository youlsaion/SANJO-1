# SANJO-1 v1.0.0-RC1F · 풍경과 전환 · Chime and scene changes

[FM-1 펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC1F.fwsc) · [SHA-256](../firmware/sanjo-1.0.0-RC1F.fwsc.sha256) · [한영 설명서 · PDF](SANJO-1-1.0.0-RC1F.pdf)

빌드 번호는 `581F338B`입니다. 필요한 설정을 저장하고 [설치와 복구 절차](GUIDE.md)를 읽은 다음 체크섬을 확인합니다. 재시작이 끝날 때까지 USB와 전원을 유지합니다. 후보판끼리 USB 식별자가 같으므로 HOME에서 GLO를 세 번 눌러 SETUP의 버전이 `1.0.0-RC1F`인지 확인하세요.

**EN** · Save wanted changes, read the installation and recovery guide and check the file hash. Keep USB and power connected through reboot. The USB identity is shared across candidates. From HOME press GLO three times to verify the version in SETUP.

## 작은 종소리 · Wind chime

산문과 설경에서 들리는 작은 종소리는 NATURE의 처마 풍경입니다. 소리가 날 때마다 물고기가 달린 풍경 그림과 Chime이 밝아집니다. 다른 악기가 바로 들어와도 약 0.42초는 보이며 다음 타격이 없으면 약 1.6초 동안 흐려집니다. HOME에서 GLO를 두 번 누르면 K1은 풍경, K4는 전체 자연음입니다.

**EN** · The NATURE wind chime now lights up its own fish-shaped icon and label. The indication lasts at least about 0.42 seconds during playback and fades over 1.6 seconds if no other strike takes over. From HOME press GLO twice. K1 controls Chime and K4 controls all ambience.

| 산문 · Mountain Temple | 설경 · Winter Lights |
|---|---|
| ![산문 풍경 · Chime](img/rc1f/Chime0.png) | ![설경 풍경 · Chime](img/rc1f/Chime2.png) |

## 우중 전후 · Before and after Night Rain

궁에서 우중으로, 다시 월하로 이동해 보세요. 물소리의 음색과 물방울 간격, 바람과 풍경의 음량이 약 5초간 섞입니다. 수동 전환은 악기 소리가 160ms 동안 작아지고 새 곡은 240ms 동안 커집니다. 연속 이동이나 재생 조작이 들어오면 대기 시간을 줄입니다. TOUR의 6초 감쇠와 4초 상승은 유지됩니다.

**EN** · Try Royal Palace → Night Rain → Moonlight. Water tone, droplet spacing and ambience levels blend for about five seconds. Manual changes use 160 ms out and 240 ms in, with a shorter wait for further skips or transport input. Automatic TOUR retains six seconds out and four in.

아홉 배경은 160ms 간격으로 움직이며 곡이 바뀌면 1.28초 동안 두 그림이 겹칩니다. 정지, REC 고정, 감광 중에는 배경 움직임이 멈춥니다.

**EN** · All nine scenes animate at 160 ms intervals and dissolve over 1.28 seconds. Motion pauses while stopped, frozen or dimmed.

![아홉 작품의 에뮬레이터 화면 · Nine emulated scenes](img/rc1f/Scenes.png)

## 확인 범위 · Verification

호스트 검사 31개와 별도 웹 에뮬레이터 검사를 통과했습니다. 산문·설경의 풍경 그림, 아홉 배경의 움직임, 전환 중간 화면, 빠른 곡 이동 직후 PLAY 응답을 확인했습니다. 궁·우중·월하의 변경 전후 소리는 에뮬레이터에서 비교했습니다.

**EN** · All 31 host checks and separate web emulator tests passed. Checks covered the chime indicator, motion in nine scenes, intermediate frames and PLAY after rapid skips. Audio comparisons used the emulator.

FM-1에 설치한 뒤 재부팅과 USB 재연결, SETUP의 RC1F 버전과 산문 재생 상태를 확인했습니다. 실기에서 화면 전환 중 CPU 부하와 우중 전후의 USB 오디오는 아직 측정하지 않았습니다.

**EN** · Verified installation, reboot, USB reconnection, SETUP version and Mountain Temple playback status on FM-1. Transition CPU load and USB audio around Night Rain still need hardware measurement.
