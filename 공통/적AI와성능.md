# 적 AI와 성능·저장

[색인](../README.md) · [검색 화면](https://jungang11.github.io/gamedev-reference/#S01) · 2027-01-01

수치는 비교용 시작값입니다. 각 항목은 원리, 적용 요청, 검증 절차 순입니다. 엔진과 버전에 맞춰 조정하세요.

## S01 · 행동 트리와 공유 상태 (Behavior Tree · Blackboard · Decorator)

- **증상** 적이 순찰과 추격을 반복하거나 목표를 잃은 뒤에도 공격한다
- **원리** 블랙보드는 현재 목표와 관찰 사실을 보관하고, 조건 노드는 어떤 행동을 시작하거나 중단할지 정한다. 시야가 사라진 순간과 목표가 무효화된 순간을 구별한다.
- **요청문** Unreal에서 순찰·조사·추격·공격 가지와 우선순위를 제시해 줘. 마지막 목격 위치와 현재 시야를 분리하고 공격 시작·해제 거리에 차이를 둬서 경계의 반복 전환을 줄여 줘.
- **검증** 사거리 경계 왕복, 기둥 뒤 숨기, 대상 파괴를 차례로 실행한다. 분기 전환과 취소된 이동 요청을 함께 기록한다.
- **근거** [Epic 행동 트리](https://dev.epicgames.com/documentation/unreal-engine/behavior-tree-in-unreal-engine-overview?lang=en-US)
- **연관** [S02](https://jungang11.github.io/gamedev-reference/#S02) · [F02](https://jungang11.github.io/gamedev-reference/#F02) · [G10](https://jungang11.github.io/gamedev-reference/#G10)

## S02 · 이동 가능 영역과 위치 평가 (Navigation Mesh · Environment Query System)

- **증상** 적이 엄폐물 너머에 서거나 일직선으로 몰려온다
- **원리** NavMesh는 이동할 수 있는 영역을 표현하고 EQS는 후보 위치를 생성·검사·점수화한다. 보이는 위치도 경로가 없을 수 있다.
- **요청문** Unreal에서 플레이어 둘레의 후보 중 걸어갈 수 없는 지점부터 제외해 줘. 시야·희망 거리·다른 적과의 간격으로 점수를 매기고 후보가 없을 때 사용할 행동을 정해 줘.
- **검증** 좁은 다리, 막힌 문, 서로 다른 층, 모든 후보 탈락을 재현한다. 쿼리 빈도와 경로 재요청 횟수도 측정한다.
- **근거** [Epic 내비게이션](https://dev.epicgames.com/documentation/unreal-engine/basic-navigation-in-unreal-engine?lang=en-US) · [Epic 환경 쿼리](https://dev.epicgames.com/documentation/unreal-engine/environment-query-system-quick-start-in-unreal-engine)
- **연관** [S01](https://jungang11.github.io/gamedev-reference/#S01) · [S04](https://jungang11.github.io/gamedev-reference/#S04)

## S03 · 오브젝트 풀링 (Object Pooling · Reuse)

- **증상** 발사체가 많아질 때 프레임이 끊기고 재사용한 적에게 이전 체력이 남는다
- **원리** 반복 생성·해제 부담이 큰 객체를 재사용한다. 이벤트 구독이나 타이머를 초기화하지 않으면 다음 사용자에게 상태가 새고 지나친 선할당은 메모리를 차지한다.
- **요청문** Unity ObjectPool에서 꺼낼 때 소유자·속도·피해·수명을 설정하고 반환 시 이벤트·잔상·진행 중인 작업을 정리해 줘. 풀의 보관 한도와 동시 활성 한도를 구별해 줘.
- **검증** 같은 인스턴스를 반복 사용해 중복 반환과 이전 공격의 늦은 콜백을 검사한다. 같은 부하에서 프레임별 할당량과 최대 보관량을 비교한다.
- **근거** [Unity 오브젝트 풀](https://docs.unity3d.com/kr/current/ScriptReference/Pool.ObjectPool_1.html) · [Unity 풀 반환](https://docs.unity3d.com/kr/6000.0/ScriptReference/Pool.ObjectPool_1.Release.html)
- **연관** [S04](https://jungang11.github.io/gamedev-reference/#S04) · [F04](https://jungang11.github.io/gamedev-reference/#F04)

## S04 · 프레임 시간 진단 (Frame Timing · CPU/GPU Bound · Profiling)

- **증상** FPS만 보고 무엇부터 줄여야 할지 모르겠다
- **원리** 프레임 간격과 각 스레드의 작업·대기 시간을 구분한다. CPU와 GPU 작업은 겹칠 수 있다. 60fps의 프레임 간격은 약 16.67ms다.
- **요청문** 목표 기기에서 워밍업 후 같은 카메라 경로로 프레임 시간의 중앙값과 95백분위를 기록해 줘. 해상도만 바꾸는 시험과 객체 수만 바꾸는 시험을 분리하고 메인·렌더·GPU 시간을 비교해 줘. Unreal이면 Unreal Insights로 기록하고 에디터가 아닌 실행에서도 비교해 줘.
- **검증** 프레임 제한과 동기화 설정을 기록한다. 지표를 지원하지 않는 기기는 미측정으로 두고 병목의 원인과 단순 상관을 구분한다.
- **근거** [Unity 프레임 시간](https://docs.unity3d.com/kr/6000.0/ScriptReference/FrameTiming.html) · [Unity 표시 대기](https://docs.unity3d.com/kr/6000.0/ScriptReference/FrameTiming-cpuMainThreadPresentWaitTime.html) · [Epic Timing Insights](https://dev.epicgames.com/documentation/unreal-engine/timing-insights-in-unreal-engine)
- **연관** [S03](https://jungang11.github.io/gamedev-reference/#S03) · [S05](https://jungang11.github.io/gamedev-reference/#S05) · [F05](https://jungang11.github.io/gamedev-reference/#F05)

## S05 · 반복 메시 렌더링 (GPU Instancing · SRP Batcher)

- **증상** 같은 풀과 바위를 많이 배치했더니 그리기 비용이 커진다
- **원리** 인스턴싱은 호환되는 동일 메시와 재질의 인스턴스를 묶는다. SRP Batcher는 호환 셰이더의 상태 변경 비용을 줄인다. 실제 적용 경로는 파이프라인에 따라 달라진다.
- **요청문** Unity에서 같은 바위 500개의 메시와 공유 재질을 확인해 줘. 재질 복제 여부를 먼저 조사하고 Frame Debugger에서 실제 일괄 처리 경로를 확인한 다음 한 가지 변경씩 비교해 줘. Unreal이면 인스턴스드 스태틱 메시를 비교하고 개별로 상호작용할 물체는 구분해 줘.
- **검증** 같은 카메라에서 배치 수, 렌더 스레드 시간, GPU 시간, 그림자 패스와 가려진 영역의 제거 여부를 비교한다.
- **근거** [Unity 배치 방식](https://docs.unity3d.com/kr/current/Manual/optimizing-draw-calls-choose-method.html) · [Unity 인스턴싱](https://docs.unity3d.com/kr/current/Manual/GPUInstancing.html) · [Epic 인스턴스드 메시](https://dev.epicgames.com/documentation/en-us/unreal-engine/instanced-static-mesh-component-in-unreal-engine)
- **연관** [M03](https://jungang11.github.io/gamedev-reference/#M03) · [S04](https://jungang11.github.io/gamedev-reference/#S04)

## S06 · 비동기 저장과 중복 적용 방지 (Async Save Game · Idempotency)

- **증상** 저장 직후 이동하면 진행도가 되돌아가거나 보상이 중복된다
- **원리** 저장 요청 시점과 쓰기 완료 시점을 나눈다. 같은 기록을 다시 불러와도 값이 같도록 복원과 보상 지급을 분리하는 설계가 필요하다.
- **요청문** Unreal에서 테스트 슬롯의 저장 완료·실패를 구분해 줘. 저장 직후 장면 전환과 연속 상호작용을 모의하고 가장 최근의 유효한 진행도와 지급 완료 정보를 대조해 줘. 실제 사용자 슬롯은 사용하지 마.
- **검증** 저장 중 즉시 이동한 뒤 같은 슬롯을 세 번 불러온다. 보상 합계가 유지되고, 전환 실패 시 카메라와 조작이 복구되며 연속 입력이 중복 처리되지 않아야 한다.
- **근거** [Epic 저장과 불러오기](https://dev.epicgames.com/documentation/en-us/unreal-engine/saving-and-loading-your-game-in-unreal-engine)
- **연관** [J05](https://jungang11.github.io/gamedev-reference/#J05) · [S01](https://jungang11.github.io/gamedev-reference/#S01) · [G05](https://jungang11.github.io/gamedev-reference/#G05)
