# SANJO-1 빌드 · Building SANJO-1

**한국어** · SANJO-1 빌드에는 `base/`와 그 안의 하위 모듈이 필요합니다. 처음에는 `git clone --recursive`로 받고 기존 체크아웃에서는 아래 명령을 실행합니다. `app/fm1.toml`에 기기 설정이 있고 `app/build/`에 본체, 업데이트 로더, 두 파일을 합친 설치 패키지(`.fwsc`)가 생성됩니다.

SANJO-1 is an app on [fm1-base](https://github.com/charlesvestal/fm1-base) (`base/`, a git submodule, with
felucca-bsp inside it). Clone with `--recursive`, or after cloning:

```
git submodule update --init --recursive
```

`./build.sh` runs fm1-base's build (`base/tools/build.py`) on `app/`, whose settings are in `app/fm1.toml`. It
makes, in `app/build/`:

| File | What |
| --- | --- |
| `sanjo.bin` | the firmware app |
| `loader/ota.bin` | the update loader (felucca-bsp's) |
| `sanjo.fwsc` | the installable package (app + loader) |

## macOS 준비 사항 · Prerequisites (macOS)

**한국어** · macOS에서는 Python 3와 Pillow, Docker 또는 호환 실행 환경, JieLi Linux 툴체인과 AC79 SDK를 준비하세요. 소스 폴더를 컨테이너와 공유해야 합니다. Linux x86-64에서는 네이티브 빌드가 가능합니다. 브라우저용 빌드와 테스트에는 각각 Emscripten과 Node.js가 필요합니다.

- Python 3 with Pillow: `pip3 install Pillow` (Homebrew's Python, with libraqm, for the fonts).
- Docker Desktop, or podman with a `docker` script that runs `exec podman "$@"` first on your PATH. The JieLi
  toolchain is Linux x86-64 only; the build runs it in a `linux/amd64` `debian:bookworm-slim` container
  (Rosetta on Apple silicon). Keep the source tree in a folder the container can share, e.g. under `/Users`.
- The JieLi Linux toolchain (clang 4.0.1 for pi32v2, from JieLi's package server): see fm1-base's README.
- The JieLi AC79 SDK (Apache-2.0). The package uses three of its files (`cpu/wl82/tools/uboot.boot`,
  `cfg_tool.bin`, `cfg/eq_cfg_hw.bin`); none of it is part of this tree or of git.

  ```
  git clone --depth 1 --branch AC79NN_SDK_V1.2.1_2023-12-13 \
      https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git ~/fw-AC79_AIoT_SDK
  ```

- Emscripten (optional, for the browser builds) and Node.js (optional, for their tests).

On Linux x86-64 the toolchain runs natively and no container is needed.

## 빌드 명령 · Build

**한국어** · 기본 명령은 기기 패키지를 만들며 `--release`는 버전, `--host`는 시뮬레이터, `--web`은 브라우저 빌드를 지정합니다. 다른 설치 경로를 쓴다면 `JIELI_TOOLCHAIN`, `AC79_SDK`, `PYTHON`을 설정하세요. 빌드 중 이미지·메모리 크기와 연산 코드를 검사합니다.

```
./build.sh                    # app/build/sanjo.fwsc
./build.sh --release X.Y      # app/build/sanjo-X.Y.fwsc, identity FM-1_531XXYYZZ
./build.sh --host             # the simulator: app/build/host/sanjo_host
./build.sh --web              # the browser emulator: app/build/emu/
web/app/build.sh              # the web app (the engine alone, for phone and desktop): app/build/app/
```

`JIELI_TOOLCHAIN` and `AC79_SDK` override the default locations (`~/.jieli/toolchain`, `~/fw-AC79_AIoT_SDK`),
`PYTHON` the Python that runs the build. The build also checks the image, RAM and pool sizes, that register access
stays in felucca-bsp, and that no double-precision code is linked.

## 정식판 빌드 · SANJO-1 v1.0.0 release build

**한국어** · 하위 모듈이 있는 Linux 체크아웃에서 줄 끝을 LF로 맞추고 아래 두 명령으로 v1.0.0 패키지를 빌드하고 검사합니다. OTA와 로더 테스트는 시뮬레이션으로 진행하며 실제 FM-1에 쓰지 않습니다.

**EN** · With a recursive checkout, the compiler and SDK above, run on Linux with LF endings. These tests simulate OTA and the loader without writing to a device.

```
sh build.sh --release 1.0.0
SANJO_PACKAGE=app/build/sanjo-1.0.0.fwsc sh tests/run_tests.sh
```

정식판 v0.8.23 태그에서 아홉 작품의 WAV를 다시 만들려면 Linux에서 NumPy를 설치한 뒤 아래 명령을 실행하세요. 각 90초의 스테레오 파일, 20초씩 연결한 3분 미리 듣기와 ZIP이 `build/v089/`에 생깁니다. 작품 간 상대 음량을 유지합니다.

**EN** · On tag v0.8.23 with NumPy installed on Linux, these commands write nine 90-second WAVs, a three-minute preview and a ZIP under `build/v089/`, preserving relative levels.

```sh
sh tools/render_collection.sh
python3 tools/collection.py
```

**한국어** · v0.7 비교 음원은 NumPy와 기준 커밋 `71d25f1`이 필요합니다. 아래 두 스크립트를 순서대로 실행하면 `build/v07/`에 생성됩니다. 현재 체크아웃의 DSP를 사용하므로 과거 버전 재현 시 해당 커밋에서 실행하세요.

For the host WAV comparisons, run `sh tools/render_dialogue.sh` then `python3 tools/dialogue.py` with NumPy installed and commit `71d25f1` available locally. Outputs are in `build/v07`.

**한국어** · 실제 설치는 실행 중인 펌웨어를 교체합니다. 다른 펌웨어가 같은 저장 영역을 쓸 수 있으므로 필요한 데이터를 백업하고 복구용 패키지를 준비하세요.

The OTA and loader checks simulate writing the package. No device is required. The device installer replaces the running firmware. Back up any data you need and keep a known working recovery package before installing. The new project uses its own signature and flash offset. Other firmware may use the same sectors.

## 테스트 · Tests

**한국어** · 프로젝트와 플랫폼 테스트는 분리되어 있습니다. 전자는 DSP, 업데이트 경로, 패널과 스크린 리더를 확인하고 `app/build/scenarios/`에 캡처와 음원을 남깁니다. Emscripten이 없으면 웹 검사는 건너뜁니다.

```
sh tests/run_tests.sh             # SANJO-1
sh base/tests/run_tests.sh        # fm1-base's own
```

**EN** · SANJO-1 tests cover the instrument (`tests/host/amb_test.c`); the update path against `app/build/sanjo.fwsc`; the browser
builds in Node; and the whole app in the simulator (`tests/scenarios/*.amb`: the pieces, the scale, Motion, the
help cards, the screen reader, an AMB-1 0.9 project carried over), with audio and screenshots in
`app/build/scenarios/`.

`app/build/host/sanjo_host SCRIPT OUTDIR` runs one script. The commands are listed at the top of
`base/host/plat_host.c`, and AMB-1's own checks and commands at the top of `app/host.c`.

## 설치 · Install

[릴리스](https://github.com/youlsaion/SANJO-1/releases/tag/v0.8.23)에서 `sanjo-0.8.23.fwsc`와 `SHA256SUMS.txt`를 받으세요. 설치 파일을 `app/build/`에 두고 SHA-256을 대조하세요. 아래 설치 명령은 저장소 루트에서 실행합니다. 전원과 USB는 재시작이 끝날 때까지 연결합니다. 설치 후 `--info`로 `FM-1_531000823`를 확인합니다.

**EN** · Download the .fwsc and checksum list from the release. Put the package in `app/build/`, verify its SHA-256, and run the install command from the repository root. Keep power and USB connected until reboot completes. Check for `FM-1_531000823` using `--info`.

업데이트 전 필요한 설정을 기록하고 SAVE를 짧게 눌러 저장하세요. 1.5초간 누르면 현재 곡이 초기화됩니다. v0.8.9는 이전 형식 9·10의 서울과 죽림을 새 위치로 옮기고 16곡을 형식 11로 저장합니다. 이전 펌웨어는 형식 11을 읽지 못합니다.

**EN** · Record important settings and tap SAVE before updating. Holding SAVE for 1.5 seconds resets the current piece. v0.8.9 migrates Seoul and, where present, Bamboo from formats 9 and 10. It saves all 16 pieces in format 11, which older firmware cannot read.

실기에는 정상 부팅을 확인한 정식판 v0.8.23을 권장합니다. 개발판 v1.0.0-RC2A는 에뮬레이터 검사 후 FM-1 설치와 재부팅을 확인했습니다.

**EN** · Stable v0.8.23 was installed and booted on the FM-1. RC2A passed emulator checks and was installed and booted on FM-1.

**한국어** · 아래 명령은 기기에 실제로 씁니다. `pip3 install mido python-rtmidi`로 의존성을 설치하고 빌드한 파일 이름을 확인하세요. 버전 빌드는 `app/build/sanjo-0.8.23.fwsc`처럼 버전이 붙은 파일 경로를 사용합니다. 업데이트 모드 진입은 OCT−와 OCT+를 5초간 함께 누릅니다.

For a versioned package, replace the filename below with the actual build output, for example `app/build/sanjo-0.8.23.fwsc`. From the command line (needs `pip3 install mido python-rtmidi`):

```
python3 base/tools/fm1_install.py app/build/sanjo-0.8.23.fwsc
python3 base/tools/fm1_install.py --info
```

펌웨어 설치에는 위험이 따릅니다. 기기가 시작하지 않아도 칩 업데이트 모드(USB 4C4A:8057)에 들어간다면 Mac에서 `base/bsp/tools/fm1_rescue.sh`로 순정 펌웨어를 복구할 수 있습니다.

**EN** · Installing firmware is at your own risk. Hold OCT− and OCT+ for 5 seconds for the update mode. If the FM-1 no
longer starts but reaches the chip's update mode (4C4A:8057 on USB), `base/bsp/tools/fm1_rescue.sh` puts stock
firmware back from a Mac.

## v1.0.0 · 사이트와 패키지 · Site and package

저장소 루트에서 서브모듈을 준비하고 아래 검사를 실행합니다. FM-1 식별자는 FM-1_531010000이며 지원 플래시는 856014와 B36014입니다. USB 식별자에는 RC 접미사가 없으므로 설정 화면의 버전과 배포 파일의 SHA-256을 확인합니다.

**EN** · Initialize submodules and run the check from the project root. The USB identity above omits the RC suffix. Verify the SETUP version and the package digest as well as the two supported flash IDs.

```sh
python3 tools/verify_release.py firmware/sanjo-1.0.0.fwsc 1.0.0
```

[안내서 원본](docs/GUIDE.md)을 바꾸면 ReportLab과 한글 글꼴 두 개로 PDF를 다시 생성합니다. 사이트는 Emscripten, Node.js와 기본 웹 빌드 환경이 필요합니다. 아래 예시에서 글꼴 경로를 환경에 맞추고 로컬 주소를 엽니다. HTTPS 또는 localhost에서만 웹 오디오를 사용합니다.

**EN** · After editing GUIDE.md regenerate the PDF with ReportLab and two Korean TTFs. Set the font paths for your machine. With Emscripten, Node.js and the base web build dependencies installed, build locally and open http://localhost:8000 for Web Audio.

```sh
python3 tools/manual_pdf.py /path/to/regular.ttf /path/to/bold.ttf
sh tools/publish_pages.sh 1.0.0
python3 -m http.server 8000 --bind 127.0.0.1 --directory build/pages
```

정식 태그를 만들기 전에 같은 버전의 안내서 PDF를 생성하고 커밋합니다. 릴리스 작업은 출처 검증 후 정식 초안에 PDF를 첨부하고 공개합니다. Pages 작업은 최신 정식 태그의 웹 에뮬레이터를 빌드하고 GitHub Release의 펌웨어와 안내서를 배포합니다. 개발 브랜치와 시험판은 공개 사이트를 바꾸지 않습니다.

**EN** · Generate and commit the matching PDF before tagging. After provenance checks, the release job uploads the PDF to the stable draft and publishes it. Pages builds the latest stable tag’s emulator and uses the firmware and guide from that release. Development pushes and prereleases do not update the site.

기본 실행은 로컬 미리보기입니다. 배포는 GitHub Pages의 소스를 GitHub Actions로 설정합니다. 다시 배포하려면 main에서 Publish and verify Pages를 실행하거나 최신 정식 버전으로 위 명령에 `--publish`를 붙입니다. 배포 전 WASM 버전과 릴리스 파일의 SHA-256을 검사하고 배포 뒤 실제 사이트 파일을 대조합니다. 실패하면 Actions 로그에서 불일치한 경로를 확인하고 같은 작업을 다시 실행합니다. Hub의 고정 안내서 주소는 `SANJO-1.pdf`입니다.

**EN** · Preview locally by default. Set the Pages source to GitHub Actions. To redeploy, run Publish and verify Pages on main or append `--publish` to the command above for the latest stable version. Staging checks the WASM version and release SHA-256 digests. After deployment all public files are compared. Inspect mismatched paths in Actions before retrying. Hub uses the stable `SANJO-1.pdf` alias.

[RC2A 실기 점검표](docs/RC2A.md)에 빌드 번호와 검증 범위를 기록했습니다. 아래 RC1 결과는 이전 빌드의 기록입니다.

**EN** · The [RC2A test sheet](docs/RC2A.md) identifies the earlier candidate and checks. The RC1 results below are historical.

<a id="rc1-checks"></a>

### RC1 검증 범위 · Test coverage

[웹 연주 화면](docs/img/rc1/Web.png)은 브라우저에서 서울을 선택하고 새 연주를 시작한 모습입니다. 호스트에서 업데이트 진입과 로더, 설정 이전, 순회, 장면 전환을 검사했습니다. 별도로 WebAssembly에서 아홉 작품을 바꾸며 각 작품의 약 7초 구간에서 좌우 채널을 합쳐 최대 절댓값을 검사했습니다. 이 검사는 장시간 안정성이나 실기 출력 음량을 보증하지 않습니다.

**EN** · The screenshot shows a new take in Seoul. Host tests covered update entry, the loader, migration, tours and scene changes. The WebAssembly test measured the maximum absolute sample across stereo channels over about seven seconds per scene. It does not establish long-run stability or hardware output levels.

Edge에서 아홉 작품과 여섯 슬라이더, 새 연주, 순회 전환, 일시 정지와 재개를 확인하고 375픽셀 너비에서 가로 넘침을 검사했습니다. 배포 스크립트는 로컬 생성 단계까지만 실행했습니다. 태그 발행, 원격 서명과 공개 사이트 배포는 진행하지 않았습니다.

**EN** · Headless Edge exercised all nine choices, six sliders, new take, tour, pause and resume. A 375 px viewport was checked for horizontal overflow. Only local staging ran. No tag, remote attestation or public site deployment was performed.

## 원작 배포 절차 · Historical AMB-1 release procedure (disabled on this fork)

**한국어** · 이 절은 원작 AMB-1의 과거 배포 기록입니다. 아래 태그, 서명, 파일명과 사이트 주소는 원작에 해당합니다. SANJO-1의 현재 빌드에는 위의 로컬 빌드 절차를 사용하세요.

A release is built on GitHub from its tag, so anyone can check that the package came from this source:
`.github/workflows/release.yml` calls the shared FM-1 builder,
[`zvenson/fm1-build` at `v1`](https://github.com/zvenson/fm1-build/tree/v1) (as LOOM-8, MONK-1, X0X and Melodee do).
The builder checks out the tagged commit, installs JieLi's Linux toolchain and the AC79 SDK at its fixed tag, runs
`./build.sh --release X.Y` (with fm1-base and felucca-bsp at the commits this one links) and `tests/run_tests.sh` (a
failing test stops the release; the browser builds' tests need Emscripten, which the builder does not have, and are
skipped there), then signs build provenance for `amb-X.Y.fwsc` and `amb-X.Y-app.bin`. The Firmware Hub shows such
packages as built from source.

**한국어** · 원작은 초안 작성, 태그 푸시, 빌드 및 테스트, 출처 증명 검증, 공개, 사이트 배포 순으로 진행합니다. 같은 공개 버전을 다시 빌드하지 않고 새 태그를 만듭니다.

1. Write the notes first, as a draft: `gh release create vX.Y --draft --title "AMB-1 X.Y" --notes-file NOTES.md`
   (the workflow keeps a draft's notes; without one it makes a draft from the commits).
2. Push the tag: `git tag vX.Y && git push origin vX.Y`. The workflow builds, tests, attests, checks the SHA-256 sums
   and the signatures against the builder, the tag and the commit, then publishes the draft. A tag with a suffix
   (`v1.4-beta`) is a prerelease. A published release is never rebuilt: a new build needs a new tag. A manual run
   on a branch (Actions, Run workflow) builds and attests a development package, in the run's `packages` artifact.
3. The site from that package: `gh release download vX.Y --pattern '*.fwsc' --dir app/build --clobber`, then
   `tools/publish_pages.sh X.Y`: it builds the browser emulator and the site (landing page, emulator, fm1-base's web
   installer, manual, the words files, the firmware) with `tools/make_pages.py` from `app/build/amb-X.Y.fwsc`, and
   pushes it to the `gh-pages` branch, which GitHub Pages serves at <https://charlesvestal.github.io/fm1-amb/>.

**한국어** · 원작 패키지는 GitHub CLI로 서명한 워크플로와 태그, 소스 커밋을 대조합니다. 체크섬은 파일 일치 여부를 확인하며 빌드 출처 확인에는 별도 증명이 필요합니다.

To check a downloaded package yourself (GitHub CLI, signed in):

```sh
tag=vX.Y repo=charlesvestal/fm1-amb
gh release download "$tag" --repo "$repo" --dir build/verify --pattern '*.fwsc'
git fetch origin "refs/tags/$tag:refs/tags/$tag"
gh attestation verify "build/verify/amb-${tag#v}.fwsc" --repo "$repo" \
  --signer-workflow zvenson/fm1-build/.github/workflows/build.yml \
  --source-ref "refs/tags/$tag" --source-digest "$(git rev-parse "$tag^{commit}")"
```

The same checks the `-app.bin`. `SHA256SUMS` comes with the downloads; a checksum alone proves nothing about where a
package was built.

A local release build (`./build.sh --release X.Y`, package `app/build/amb-X.Y.fwsc`; its identity FM-1_7XXYYZZ is
what the installer checks) is still how to try one on the FM-1 before tagging.
