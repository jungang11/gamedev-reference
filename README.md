# 게임 개발 기법 색인

[기법 검색과 요청문 복사](찾아보기.html) · 2027-01-01 · 15개 문서 · 110개 항목

문제에 맞는 문서 하나에서 `##` 제목만 검색하고 원하는 ID의 8줄만 읽으세요. 필요할 때 연관 항목 하나를 더 확인합니다. 적용 전에 엔진 버전, 기존 구현, 수정 권한과 목표 기기를 확인하세요.

| 분야 | 문서와 검색어 | 문서와 검색어 |
| --- | --- | --- |
| 2D | [J01~06](2D/조작과카메라.md) 코요테 타임·점프 버퍼·카메라·패럴랙스 | [B01~10](2D/물리와충돌.md) 충돌·발판·경사·스프링·깊이 정렬 |
| 픽셀 | [L01~05](픽셀/조명과노멀맵.md) 노멀맵·조명·반사광 | [P01~04](픽셀/도트와타일.md) 픽셀 퍼펙트·덩어리·팔레트·타일 |
| 원화와 모델 | [D01~11](픽셀/스프라이트와동작.md) 발 미끄러짐·피벗·마스크·외곽선·2D 그림자 | [M01~04](3D/로우폴리.md) 로우폴리·LOD·베이킹 |
| 3D | [R01~04](3D/실사재질.md) PBR·피부·거칠기·프레넬 | [V01~10](3D/환경과조명.md) 지형·데칼·라이트맵·안개·트림 |
| 캐릭터 | [A01~05](3D/천과애니메이션.md) 천·블렌딩·IK·루트 모션 | [K01~10](3D/캐릭터와카메라.md) 카메라·조준·보폭·리타기팅 |
| 연출 | [F01~05](공통/전투와이펙트.md) 타격감·판정·흔들림·궤적 | [T01~10](공통/사운드.md) 공간음·차폐·더킹·발소리·동시 발음 |
| 시스템 | [S01~06](공통/적AI와성능.md) 행동 트리·풀링·성능·저장 | [N01~10](공통/절차생성과길찾기.md) 시드·던전·WFC·경로·군중 회피 |
| 화면과 대사 | [U01~10](공통/인터페이스와현지화.md) 패드·접근성·자막·현지화·글꼴 | 브라우저에서 [신규 71개](찾아보기.html#new) 보기 |

## 필요한 부분만 읽기

예를 들어 발판에서 떨어진 뒤 반응이 늦으면 J01, 착지 직전 입력이 사라지면 J02를 사용합니다. 횃불에 반응하는 갑옷은 L01, 빛을 가리는 벽은 D11, 탄환의 벽 관통은 B02, 번역 후 잘리는 문장은 U09, 동굴 출구가 막히는 문제는 N04에서 시작합니다. 자동으로 전체 문서나 검색 화면의 HTML을 대화에 붙이지 않습니다.

```powershell
$root = 'D:\게임개발_참고'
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
| 절벽에서 점프가 가끔 빠진다 | [J01 접지 유예](찾아보기.html#J01) | [J02 미리 누른 입력](찾아보기.html#J02) · [B05 발판 속도](찾아보기.html#B05) |
| 도트 조명이 걷는 동안 흔들린다 | [L03 보조 텍스처](찾아보기.html#L03) | [D04 피벗](찾아보기.html#D04) · [D06 아틀라스](찾아보기.html#D06) |
| 걷기 중 공격하면 발이 미끄러진다 | [K05 상하체 혼합](찾아보기.html#K05) | [K08 보폭](찾아보기.html#K08) · [A04 발 접지](찾아보기.html#A04) |
| 전투 중 대사를 놓친다 | [T05 더킹](찾아보기.html#T05) | [U07 자막](찾아보기.html#U07) · [T07 동시 재생](찾아보기.html#T07) |
| 맵 생성이 가끔 실패한다 | [N01 시드](찾아보기.html#N01) | [N05 후보 모순](찾아보기.html#N05) · [N07 경로 검증](찾아보기.html#N07) |

## AI에 적용할 때

> [엔진과 버전]에서 [관찰한 문제]를 재현하고, [기법 ID와 명칭]이 현재 코드에 맞는지 확인해 줘. [유지할 동작과 파일 범위]를 지켜 최소 변경을 적용해 줘. [통과 조건]과 [반례]를 같은 조건에서 전후 비교하고 실행하지 못한 검사는 구분해 줘.

- 기법의 원리는 연결한 출처를 참고했습니다. 요청문과 시험 수치는 이 자료에서 제시한 비교용 예시입니다. 프롬프트에 기법 이름을 쓰는 것만으로 기능 구현이나 검증이 끝나지는 않습니다.
- [Unity 픽셀 노멀맵 실습](https://learn.unity.com/course/2d-lighting-for-pixel-art-kr/tutorial/make-normal-maps-affect-the-scene-kr?version=6.0)에서 조명 반응을 확인할 수 있습니다. 유튜브 원본 채널과 ‘클로스 디퓨저닝’의 정확한 표기는 미확인입니다.
- 프로젝트 지침을 우선합니다. 검색 화면은 입력값을 외부에 보내지 않으며 비용이 발생하는 API를 쓰지 않습니다. 출처 링크만 웹에서 열립니다.

## 추가와 유지

기존 문서에 같은 형식으로 다음 ID를 추가합니다. 제목 한 줄, 빈 줄, 증상·원리·요청문·검증·근거·연관 여섯 줄을 유지합니다. 근거는 해당 기술을 직접 설명하는 링크로 연결합니다. 위 표와 항목 수를 고친 뒤 아래 명령으로 HTML의 내장 문서를 갱신합니다. 새 문서를 만들 때는 위 표에도 경로를 하나 추가합니다. PowerShell에서 대상 폴더를 확인하고 실행하세요.

```powershell
$root = 'D:\게임개발_참고'
$index = Join-Path $root 'README.md'
$file = Join-Path $root '찾아보기.html'
$docs = [ordered]@{}
foreach ($m in [regex]::Matches([IO.File]::ReadAllText($index), '\]\(((?:2D|3D|픽셀|공통)/[^/()]+\.md)\)')) {
    $name = $m.Groups[1].Value
    $docs[$name] = [IO.File]::ReadAllText((Join-Path $root $name)).Replace([string][char]13, '')
}
if ($docs.Count -lt 15) { throw '색인 경로를 확인하세요.' }
$payload = ($docs | ConvertTo-Json -Depth 4 -Compress).Replace('<', '\u003c')
$html = [IO.File]::ReadAllText($file)
$pattern = '(?s)(<script type="application/json" id="topics">).*?(</script>)'
if ([regex]::Matches($html, $pattern).Count -ne 1) { throw '내장 문서 위치를 확인하세요.' }
$updated = [regex]::Replace($html, $pattern, { param($m) $m.Groups[1].Value + $payload + $m.Groups[2].Value })
[IO.File]::WriteAllText($file, $updated, (New-Object System.Text.UTF8Encoding($true)))
```
