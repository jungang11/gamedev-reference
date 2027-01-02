# 게임 개발 참고서

증상으로 찾는 게임 개발 기법 모음입니다. **[웹에서 검색하기](https://jungang11.github.io/gamedev-reference/)** · 2027-01-02 · 18개 문서 · 148개 항목 · [새로 추가된 20개](https://jungang11.github.io/gamedev-reference/#new). **AI에게는 이 표의 문서 대신 [언리얼 5.9 C++ 메모](AI/unreal-5.9.md) 하나만 주세요.** 아래 문서는 사람이 용어와 확인 방법을 찾는 용도입니다.

| 분야 | 문서와 검색어 | 문서와 검색어 |
| --- | --- | --- |
| 생존 제작 | [G01~13](공통/채집제작건설.md) 채집·가방·도구·제작·건설·배고픔·낮밤·부활·드롭 | [C01~08](공통/멀티플레이.md) 서버 권한·동기화·동시 줍기·재접속 |
| 2D | [J01~06](2D/조작과카메라.md) 코요테 타임·점프 버퍼·카메라·패럴랙스 | [B01~10](2D/물리와충돌.md) 충돌·발판·경사·스프링·깊이 정렬 |
| 픽셀 | [L01~05](픽셀/조명과노멀맵.md) 노멀맵·조명·반사광 | [P01~04](픽셀/도트와타일.md) 픽셀 퍼펙트·덩어리·팔레트·타일 |
| 원화와 모델 | [D01~11](픽셀/스프라이트와동작.md) 발 미끄러짐·피벗·마스크·외곽선·2D 그림자 | [M01~05](3D/로우폴리.md) 로우폴리·LOD·베이킹·충돌체 |
| 3D | [R01~04](3D/실사재질.md) PBR·피부·거칠기·프레넬 | [V01~13](3D/환경과조명.md) 지형·데칼·라이트맵·안개·툰·외곽선·바람 |
| 캐릭터 | [A01~05](3D/천과애니메이션.md) 천·블렌딩·IK·루트 모션 | [K01~10](3D/캐릭터와카메라.md) 카메라·조준·보폭·리타기팅 |
| 연출 | [F01~06](공통/전투와이펙트.md) 타격감·판정·흔들림·궤적·무적 시간 | [T01~10](공통/사운드.md) 공간음·차폐·더킹·발소리·동시 발음 |
| 시스템 | [S01~08](공통/적AI와성능.md) 행동 트리·감지·출현·풀링·성능·저장 | [N01~10](공통/절차생성과길찾기.md) 시드·던전·WFC·경로·군중 회피 |
| 화면과 팀 개발 | [U01~14](공통/인터페이스와현지화.md) 패드·자막·현지화·설명창·안내·목표·로딩 | [E01~06](공통/팀개발과출시.md) 결합·참조·잠금·세이브 버전·빌드·테스트 |

## AI에게 줄 때

[`AI/unreal-5.9.md`](AI/unreal-5.9.md)는 최신 AI가 언리얼 5.9 코드에서 실제로 틀린 것과 바뀐 함수만 모은 파일 하나입니다. 프로젝트 `docs`에 이 파일만 복사하고, `CLAUDE.md`나 `AGENTS.md`에 아래 한 줄을 넣으세요. 저장소 전체를 넣으면 토큰만 늘어납니다.

> 언리얼 C++ 코드를 쓰거나 고치기 전에 `docs/unreal-5.9.md`를 읽는다. 예외 상황과 확인 방법도 함께 챙긴다.

2027-01-02에 여섯 모델(Sonnet 5.6, Opus 5.6, Fable 5.2, GPT Astra 6.3, GPT Sol 6.2, Gemini Neon 4)이 쓴 코드를 실제 5.9로 컴파일해 비교했습니다. 메모를 만들 때 쓰지 않은 과제 22개, 모두 132건씩입니다.

| | 메모 없이 | 메모 주고 |
| --- | --- | --- |
| 오류와 사용 중단 경고가 없는 코드 | 97건 (73%) | 115건 (87%) |
| 사용 중단 경고 | 49개 | 1개 |
| 컴파일 오류가 난 코드 | 15건 | 16건 |

- 추가 입력은 약 3,500토큰입니다. **바뀐 함수를 쓰는 실수는 거의 없애지만 일반 컴파일 오류는 줄이지 못했습니다.** 실제 빌드는 꼭 하세요.
- 과제는 바뀐 함수가 있는 분야를 중심으로 골랐고, 게임이 의도대로 움직이는지는 재지 않았습니다. 시험 뒤 반복된 오류 몇 가지를 더 적었고, 추가한 코드도 컴파일해 확인했습니다.
- Unity 6.3은 메모 없이도 72건 중 69건이 깨끗해서 만들지 않았습니다.
- 아래 표의 기법 문서는 AI에게 주었을 때 답이 좋아지지 않았습니다. 사람이 읽는 용도로 쓰세요.

새 엔진 버전이 나오면 [`tools/ue59`](tools/ue59)의 두 파일을 임시 프로젝트에 넣고 빌드해 권하는 코드가 여전히 맞는지 확인합니다.

## 필요한 부분만 찾기

예를 들어 발판에서 떨어진 뒤 반응이 늦으면 J01, 착지 직전 입력이 사라지면 J02를 사용합니다. 횃불에 반응하는 갑옷은 L01, 빛을 가리는 벽은 D11, 탄환의 벽 관통은 B02, 번역 후 잘리는 문장은 U09, 동굴 출구가 막히는 문제는 N04에서 시작합니다. 자동으로 전체 문서나 검색 화면의 HTML을 대화에 붙이지 않습니다.

```powershell
$root = (Get-Location).Path   # 이 폴더에서 실행
Get-Content -LiteralPath (Join-Path $root 'README.md') -Encoding UTF8 -TotalCount 16
Select-String -LiteralPath (Join-Path $root '2D\물리와충돌.md') -Pattern '^## ' -Encoding UTF8 | ForEach-Object { $_.Line }
Select-String -LiteralPath (Join-Path $root '픽셀\조명과노멀맵.md') -Pattern '^## L01 ' -Context 0,7 -Encoding UTF8
```

ID가 떠오르지 않으면 아래처럼 제목과 증상만 검색해 후보 3개를 얻습니다. 첫 번째 결과를 자동 확정하지 않습니다.

```powershell
Get-ChildItem -LiteralPath $root -Directory | Get-ChildItem -File -Filter '*.md' |
  Select-String -Encoding UTF8 -Pattern '^(## |\- \*\*증상\*\* ).*(망토|관통|Cloth)' |
  Select-Object -First 3 -Property Path, LineNumber, Line
```

## 자주 같이 쓰는 조합

| 처음 관찰한 증상 | 첫 검사 | 함께 확인할 항목 |
| --- | --- | --- |
| 절벽에서 점프가 가끔 빠진다 | [J01 접지 유예](https://jungang11.github.io/gamedev-reference/#J01) | [J02 미리 누른 입력](https://jungang11.github.io/gamedev-reference/#J02) · [B05 발판 속도](https://jungang11.github.io/gamedev-reference/#B05) |
| 도트 조명이 걷는 동안 흔들린다 | [L03 보조 텍스처](https://jungang11.github.io/gamedev-reference/#L03) | [D04 피벗](https://jungang11.github.io/gamedev-reference/#D04) · [D06 아틀라스](https://jungang11.github.io/gamedev-reference/#D06) |
| 걷기 중 공격하면 발이 미끄러진다 | [K05 상하체 혼합](https://jungang11.github.io/gamedev-reference/#K05) | [K08 보폭](https://jungang11.github.io/gamedev-reference/#K08) · [A04 발 접지](https://jungang11.github.io/gamedev-reference/#A04) |
| 전투 중 대사를 놓친다 | [T05 더킹](https://jungang11.github.io/gamedev-reference/#T05) | [U07 자막](https://jungang11.github.io/gamedev-reference/#U07) · [T07 동시 재생](https://jungang11.github.io/gamedev-reference/#T07) |
| 맵 생성이 가끔 실패한다 | [N01 시드](https://jungang11.github.io/gamedev-reference/#N01) | [N05 후보 모순](https://jungang11.github.io/gamedev-reference/#N05) · [N07 경로 검증](https://jungang11.github.io/gamedev-reference/#N07) |

## AI에 적용할 때

> [엔진과 버전]에서 [관찰한 문제]를 재현하고, [기법 ID와 명칭]이 현재 코드에 맞는지 확인해 줘. [유지할 동작과 파일 범위]를 지켜 최소 변경을 적용해 줘. [통과 조건]과 [반례]를 같은 조건에서 전후 비교하고 실행하지 못한 검사는 구분해 줘.

- 기법의 원리는 연결한 출처를 참고했습니다. 요청문과 시험 수치는 이 자료에서 제시한 비교용 예시입니다. 프롬프트에 기법 이름을 쓰는 것만으로 기능 구현이나 검증이 끝나지는 않습니다.
- [Unity 픽셀 노멀맵 실습](https://learn.unity.com/course/2d-lighting-for-pixel-art-kr/tutorial/make-normal-maps-affect-the-scene-kr?version=6.0)에서 조명 반응을 확인할 수 있습니다. 유튜브 원본 채널과 ‘클로스 디퓨저닝’의 정확한 표기는 미확인입니다.
- 프로젝트 지침을 우선합니다. 검색 화면은 입력값을 외부에 보내지 않으며 비용이 발생하는 API를 쓰지 않습니다. 출처 링크만 웹에서 열립니다.

## 추가와 유지

1. 기존 문서에 같은 형식으로 다음 ID를 추가합니다. 제목 한 줄, 빈 줄, 증상·원리·요청문·검증·근거·연관 여섯 줄입니다. 근거에는 해당 기술을 직접 설명하는 `https` 링크를 넣습니다.
2. 새 문서를 만들면 위 표에 경로를 추가하고, 맨 위의 문서 수와 항목 수를 고칩니다.
3. 아래 명령을 실행합니다. 형식 오류, 중복 ID, 없는 연관 항목을 찾아 주고 `찾아보기.html`을 갱신합니다.

```powershell
python tools/build.py
```

`main`에 올리면 GitHub Actions가 다시 검사하고 웹 페이지를 갱신합니다. 화면을 고칠 때는 `찾아보기.html`이 아니라 `tools/template.html`을 수정하세요. 인터넷이 없을 때는 `찾아보기.html`을 바로 열어도 검색됩니다.

틀린 내용이나 추가할 기법은 [이슈](https://github.com/jungang11/gamedev-reference/issues)로 알려 주세요. 이 자료는 AI의 도움을 받아 정리했습니다. 적용하기 전에 근거 링크와 사용하는 엔진 버전을 확인하세요.
