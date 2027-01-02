# Unreal Engine 5.9 C++ 메모 (AI용)

최신 AI도 5.9 코드에서 실제로 틀린 것과, 5.9 소스에서 확인한 바뀐 API만 적었다. 여기 없는 것은 아는 대로 쓴다. `→` 오른쪽은 모두 5.9.0에서 컴파일해 확인했다. 다른 버전이면 엔진 헤더를 먼저 확인한다.

## 오류가 나는 것

- **이름 가리기는 오류다.** 지역 변수·매개변수·멤버 이름이 부모 클래스 멤버와 같으면 컴파일되지 않는다. 자주 걸리는 이름: UGameInstance의 `WorldContext`, AController의 `Character`·`Pawn`·`OldPawn`, UWidget의 `Slot`, AActor의 `Owner`·`Role`·`Tags`·`Children`, ACharacter의 `Mesh`, AVolume의 `Brush`. UPROPERTY와 UFUNCTION 매개변수는 더 엄격해 AActor의 `DataLayers`처럼 에디터에만 있는 멤버와 겹쳐도 막힌다. 전역 로그 이름 `LogActor`도 다시 선언하지 않는다. `InPawn`, `NewSlotIndex`처럼 다르게 짓는다.
- **GameplayEffect 중첩 종류.** `SetStackingType()`은 에디터 빌드에만 있어 에디터에서는 되고 패키징에서 깨진다. `StackingType = ...` 직접 대입은 5.7부터 사용 중단이다. 중첩은 GE 블루프린트 에셋에서 정하는 것이 기본이다. 꼭 C++ 생성자에서 정해야 하면 → 대입 한 줄만 `PRAGMA_DISABLE_DEPRECATION_WARNINGS` / `PRAGMA_ENABLE_DEPRECATION_WARNINGS`로 감싼다. 읽을 때는 `GetStackingType()`.
- `GetObjectsOfClass`의 세 번째 인자는 여전히 `bool`이다(아래의 enum으로 바뀐 함수와 다르다).
- `FCollisionQueryParams::AddIgnoredComponent`에 `TObjectPtr` 멤버를 그대로 넘기면 모호하다는 오류가 난다 → `Params.AddIgnoredComponent(Ghost.Get())`
- EQS 실행 방식의 C++ 이름은 `EEnvQueryRunMode::SingleResult`다(`SingleBestItem`은 화면에 보이는 이름).
- `UGameUserSettings::GetWindowPosition()`은 const가 아니다. `const UGameUserSettings*`로 부르지 않는다.
- MassEntity는 엔진 모듈로 옮겨졌다. Build.cs에는 `"MassEntity"`를 쓰고, .uproject의 Plugins에 `MassEntity`를 넣으면 빌드가 멈춘다. `MassGameplay` 플러그인은 그대로 켠다.

## 경고 없이 조용히 안 되는 것

- Cascade 플러그인이 꺼져 있으면 `UGameplayStatics::SpawnEmitter...`는 아무것도 만들지 않고 `nullptr`을 돌려준다.
- `USplineComponent::SetFloatPropertyAtSplineInputKey`는 아무 일도 하지 않는다 → `AddFloatPropertyAtSplineInputKey(Key, Value, Name)`
- `ScanPathsForPrimaryAssets`에 타입 정보를 `nullptr`로 주면, 등록되지 않은 타입은 스캔하지 않고 0을 돌려준다.
- `BeginReplication`/`EndReplication` 재정의는 이제 엔진 어디에서도 불리지 않는다(Iris를 켜도 꺼도 같다) → 아래 표.

## 바뀐 API

| 쓰지 않는다 | 5.9에서 쓴다 |
| --- | --- |
| `UGameplayStatics::SpawnEmitterAtLocation`, `SpawnEmitterAttached` | `UCascadeFunctionLibrary::`의 같은 이름 함수, 인자도 같다. `#include "CascadeFunctionLibrary.h"`, 모듈 `CascadeRuntime`, 플러그인 `Cascade` |
| `GetMovementBase()` (캐릭터, CMC) | `GetMovementBaseObject()`는 `UObject*`를 준다. 컴포넌트가 필요하면 `Cast<UPrimitiveComponent>(...)` |
| `MovementBaseUtility::함수(UPrimitiveComponent*, ...)` | 첫 인자를 `GetMovementBaseInterfaceData()`로. 예: `MovementBaseUtility::GetMovementBaseVelocity(GetMovementBaseInterfaceData(), NAME_None)` |
| CMC의 `SetBase`, `ServerCheckClientError`, `ServerExceedsAllowablePositionError`, `ServerShouldUseAuthoritativePosition`, `ClientAdjustPosition_Implementation` 재정의에서 `UPrimitiveComponent*` | 그 인자를 `FMovementBaseInterfaceData*`로 바꿔 재정의 |
| `ScanPathsForPrimaryAssets(Type, Paths, Class, bBP)`, `ScanPathForPrimaryAssets` | `FPrimaryAssetTypeInfo Info(Type.GetName(), Class, bBP, false); Manager.ScanPathsForPrimaryAssets(Type, Paths, &Info);` |
| `BeginReplication()` / `EndReplication()` 재정의 | `OnReplicationStartedForIris(const FOnReplicationStartedParams&)` / `OnStopReplicationForIris(const FOnStopReplicationParams&)`. AActor와 UActorComponent 모두. Iris에서만 불리므로 공통 초기화는 `BeginPlay`/`EndPlay`에 둔다 |
| UUserWidget의 `InitializeInputComponent()` | `virtual bool ShouldAutomaticallyRegisterInputOnConstruction() const override { return true; }` 뒤 `NativeConstruct`에서 `InputComponent` 사용 |
| `UInputTriggerCombo` | 대체 클래스 없음. 눌린 순서와 시간을 직접 센다 |
| `UInputMappingContext::Mappings` | 읽기 `GetMappings()`, 추가 `MapKey()` |
| `UEnhancedInputUserSettings::OnKeyMappingRegistered` 재정의 | `OnKeyMappingRegisteredToProfile(Profile, Registered, Source)` |
| APlayerController `InputTouch(DeviceId, Handle, ...)` 재정의, `PlayerInput->Touches` | `InputTouch(const FTouchId, ETouchType::Type, const FVector2D&, float, uint64)`, `PlayerInput->GetTouchStates()`. `BindTouch`와 `GetInputTouchState`는 그대로다 |
| `StaticFindObject(..., true)` 등 이름으로 찾는 함수의 `bool` | `EFindObjectFlags::ExactClass` |
| `GetObjectsWithOuter`, `ForEachObjectWithOuter`, `GetObjectsWithPackage`의 `bool` | `EGetObjectsFlags::IncludeNestedObjects` 또는 `None` |
| `TObjectIterator`의 `bool` | `TObjectIterator<T>(RF_ClassDefaultObject, EInternalObjectFlags::None, EObjectIteratorFlags::ExactClass)` |
| `FCoreDelegates::OnPostEngineInit` | `FCoreDelegates::GetOnPostEngineInit()` |
| StateTree `MakeWeakTaskRef`, `FinishTask(TaskRef, ...)` | `FStateTreeWeakExecutionContext Weak = Context.MakeWeakExecutionContext();` 뒤 `Weak.FinishTask(EStateTreeFinishTaskType::Succeeded)`. `#include "StateTreeAsyncExecutionContext.h"` |
| StateTree 비교 조건의 `EGenericAICheck`, `STATETREE_POD_INSTANCEDATA` | `UE::StateTree::EComparisonOperator`, `UE_STATETREE_ZEROED_TRIVIALLY_COPIED_NO_DESTRUCTOR_INSTANCEDATA` |
| `UPathFollowingComponent::MovementComp` | `NavMovementInterface` |
| `FCollisionQueryFlag::GetAll...QueryFlag()`, `FCollisionObjectQueryParams::ObjectTypesToQuery` | 이름 끝에 `64`, `Get/SetObjectTypesToQuery()`. `FCollisionObjectQueryParams(FCollisionObjectQueryParams::AllDynamicObjects)`는 그대로다 |
| `FAudioDevice::GetAzimuth` | `GetListenerRelativeAngles(Listener, OutAngleFromForward, OutAzimuth)`. 첫 값은 정면에서 벌어진 각도(0~180), 둘째가 방위각(0~360, 오른쪽 90). Listener는 `FAttenuationListenerData::Create(*Device, 0, SoundTransform, Settings)` |
| `FThreadSafeRefCountedObject`, `FRefCountBase` | `FRefCountedObject`(이제 스레드 안전). 참조 수를 읽어 판단하지 않는다 |
| `TIsArray`, `TIsConst`, `TIsMemberPointer`, `PREPROCESSOR_JOIN`, `FText::IsWhitespace` | `UE::CArray`, `std::is_const_v`, `std::is_member_pointer_v`, `UE_JOIN`, `FTextChar::IsWhitespace` |
| `UWorld::InsertPostProcessVolume` | `AddPostProcessVolume(볼륨 UObject)` |
| `EPointOnCircleSpacingMethod` (EQS) | `EEnvQueryPointSpacingMethod` |

## 새로 생긴 것

- 만화풍 셰이딩은 포스트 프로세스로만 흉내 내지 않아도 된다. 조명을 받는 Substrate Toon BSDF가 있다(실험 기능, Substrate를 켜야 함).
