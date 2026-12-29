# SANJO-1 v1.0.0-RC2A · 단축키와 자연음 · Shortcuts and ambience

[펌웨어 · Firmware](../firmware/sanjo-1.0.0-RC2A.fwsc) · [SHA-256](../firmware/sanjo-1.0.0-RC2A.fwsc.sha256) · [설치와 복구 · Installation and recovery](GUIDE.md) · [PDF](SANJO-1-1.0.0-RC2A.pdf)

설치 전 필요한 변경을 SAVE로 저장하고 재부팅까지 전원과 USB를 유지하세요. HOME에서 GLO를 세 번 눌러 SETUP에서 버전을 확인합니다.

**EN** · Press SAVE to keep edits before installing. Keep power and USB connected through restart. From HOME tap GLO three times to check the SETUP version.

## 버튼별 도움말 · Button help

![연주 · SEL](img/rc2a/SEL.png) ![화면 · GLO](img/rc2a/GLO.png) ![악구 · EDIT](img/rc2a/EDIT.png)

SEL을 길게 누르면 연주 단축키 네 줄이 표시됩니다. SEL을 누른 채 PLAY로 투어, EDIT로 새 연주, K1으로 순서, K2로 변주, K3로 자동 감광, K4로 취침 시간을 조절합니다. 템포는 HOME을 누른 채 SELECT를 돌립니다. EDIT만 누르면 다음 마디에 새 악구를 요청합니다.

**EN** · Hold SEL for the four-line card. Keep holding it for PLAY (Tour), EDIT (New Take), K1 (Order), K2 (Evolve), K3 (Dim) or K4 (Sleep). Hold HOME and turn SELECT for tempo. EDIT alone requests a phrase on the next bar.

![관악기 · ENV](img/rc2a/ENV.png) ![저음 · LFO](img/rc2a/LFO.png) ![자연 · Nature](img/rc2a/Nature.png)

HOME에서 GLO 한 번 또는 ENV 두 번으로 악대, GLO 두 번 또는 LFO 두 번으로 자연을 엽니다. 자연 K1은 Punggyeong, K2는 Stream, K3는 Leaves, K4는 전체 음량 Baram입니다. GLO를 누른 채 노브를 돌리는 조합은 없습니다.

**EN** · From HOME tap GLO once or ENV twice for Akdae. Tap GLO or LFO twice for Nature. K1–K3 control Punggyeong, Stream and Leaves. K4 Baram controls the combined level. GLO has no hold-and-turn shortcuts.

![너울 · Neoul](img/rc2a/Neoul.png) ![아쟁 · Ajaeng](img/rc2a/Ajaeng.png) ![생황 · Saenghwang](img/rc2a/Saenghwang.png)

너울·아쟁·생황에서는 K1~K3로 레벨·옥타브·글라이드를 조절합니다. K4 단독 조작은 꺼져 있고 SEL+K4는 취침 타이머로 유지됩니다. 기존 저장값과 음악 엔진은 변경하지 않았습니다.

**EN** · Neoul, Ajaeng and Saenghwang use K1–K3 for level, octave and glide. K4 alone is inactive. SEL+K4 still sets sleep. Stored values and the audio engine are unchanged.

## 확인 결과 · Verification

빌드 `18292707`의 호스트 검사 35개와 별도 웹 에뮬레이터 검사를 통과했습니다. 세 저음 화면에서 K4를 돌려도 Baram이 12로 유지되고 자연 K4에서 16으로 바뀌는 것을 모의 검증했습니다. 위 그림은 에뮬레이터 화면입니다. FM-1 설치와 재부팅 후 USB 화면 판독으로 버전, 너울의 세 항목, 자연의 네 항목과 HOME 복귀를 확인했습니다. [RC2의 장시간 실기 점검 및 외부 라이브러리 경고](RC2.md)는 여전히 확인 대상입니다.

**EN** · Build `18292707` passed 35 host checks and separate web tests. The emulator kept Baram at 12 on all three low pages and changed it to 16 on Nature. Screenshots are from the emulator. After installing and restarting the FM-1, the screen reader confirmed the version, three Neoul controls, four Nature controls and return to HOME. The RC2 hardware soak and upstream warning remain open.
