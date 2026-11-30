# Meteor Run (GameCraft)

C++ + glc2d 로 만든 2D 회피 게임. 기획서는 `docs/기획서.md`.

## 빌드 / 실행

1. `GameCraft.sln` 을 Visual Studio 2022 로 연다.
2. 솔루션 우클릭 → **NuGet 패키지 복원** (glc2d 0.1.0.8, Microsoft.DXSDK.D3DX 9.29.952.8).
3. 구성 `Debug | x64` 로 **F5** 실행.
   - 작업 디렉터리가 프로젝트 폴더(`Texture/`, `sound/` 가 있는 곳)여야 리소스를 찾는다. VS 에서 실행하면 기본으로 맞다.
   - `0.1.0.8` 복원이 안 되면 `packages.config` 와 `GameCraft.vcxproj` 의 `glc2d.0.1.0.8` 두 곳을 `0.1.0.7` 로 바꾼다.

## 조작

방향키 / WASD 이동, Enter 시작·재시작, P 일시정지, ESC 종료

## 리소스

모든 UI(타이틀, 스테이지 배너, HUD 라벨, 숫자, 결과 패널 등)는 `Texture/ui/*.png` 이미지를 불러와 그린다.
점수·시간 같은 숫자는 `digits.png`(0~9 시트)를 한 글자씩 그린다. 같은 이름과 크기의 PNG로 교체하면 디자인이 바뀐다.

```
pip install pillow numpy
python tools/make_assets.py   # 스프라이트, 배경, 사운드
python tools/make_ui.py       # UI 이미지
```

## 제출 (Git)

저장소 이름은 `학번_이름(영문)_GameCraft` 형식이다.

```
git add -A
git commit -m "Final: Meteor Run complete"
git tag fin
git push origin main --tags
```
