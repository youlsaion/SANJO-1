# SANJO-1 문서 작성 원칙 · Documentation policy

이 저장소의 모든 새 문서와 기존 문서 수정에 적용합니다. README, 사용자 설명서, 빌드·설계·테스트 기록, 로드맵, 변경 이력, 릴리스 노트와 문서 생성 템플릿도 포함합니다. 생성물은 원본 템플릿을 고치고 다시 만드세요. 외부 서브모듈과 라이선스 원문은 보존합니다.

**EN** · Apply these rules to all new and updated project documentation, including guides, design and test notes, roadmaps, changelogs, release notes and documentation templates. Regenerate derived pages from their source. Preserve third-party submodules and verbatim licenses.

## 작성과 갱신 · Writing and updates

- 한국어로 먼저 작성하고 각 문단이나 짧은 절 바로 아래에 `**EN** ·`으로 시작하는 자연스러운 영어 요약을 한두 문장 붙입니다. 긴 절은 주제별로 나눕니다.
- 표는 한·영 열을 나란히 두거나 표 가까이에 영어로 핵심 내용을 설명합니다. 명령, 경로, 코드와 수치는 한 번만 적어도 됩니다.
- 설치, 초기화, 저장, 복구 같은 절차는 두 언어 모두에서 순서와 주의점을 알 수 있게 씁니다. 버전, 단위, 버튼 이름, 검증 범위를 맞춥니다. 한국어를 고칠 때 영어도 함께 갱신합니다.
- 원작의 영어 설명을 보존할 때에는 가까이에 한국어로 요점을 덧붙이고 원작과 SANJO-1의 차이를 명시합니다.

**EN** · Write Korean first, then add a brief English summary beside each paragraph or short section. Use bilingual tables or summarize them nearby. Share commands and paths. Preserve operating steps, risks, version numbers, units and test limits in both languages. Update both together. Pair retained upstream English with Korean context.

## 예시 · Example

SAVE를 짧게 눌러 설정을 저장합니다. 1.5초 동안 누르면 현재 곡이 초기화됩니다.

**EN** · Tap SAVE to store settings. Holding it for 1.5 seconds resets the current piece.

## 검토 · Review

저장소 루트에서 `python3 tools/check_docs.py`를 실행하세요. 자동 검사는 Markdown의 언어 누락을 찾습니다. 요약이 원문의 의미를 전달하는지, 링크와 명령이 유효한지는 직접 확인하세요.

**EN** · Run `python3 tools/check_docs.py` at the repository root. It checks for missing languages in Markdown. Review meaning, links and commands separately.
