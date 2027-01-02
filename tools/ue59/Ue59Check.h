// AI/unreal-5.9.md의 대체 코드가 실제로 컴파일되는지 확인하는 파일. 게임에는 넣지 않는다.
// 사용법: 임시 C++ 프로젝트에 두 파일을 넣고 아래 모듈과 플러그인을 켠 뒤 빌드한다. 오류와 C4996 경고가 모두 0개여야 한다.
// 모듈: EnhancedInput UMG AIModule NavigationSystem GameplayTags GameplayTasks GameplayAbilities StateTreeModule
//       PropertyBindingUtils CascadeRuntime MassEntity AudioMixer PhysicsCore InputCore Slate SlateCore NetCore
// 플러그인: EnhancedInput GameplayAbilities StateTree Cascade
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Blueprint/UserWidget.h"
#include "GameplayEffect.h"
#include "StateTreeTaskBase.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeAsyncExecutionContext.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "Navigation/PathFollowingComponent.h"
#include "Ue59Check.generated.h"
UCLASS() class UZqMove : public UCharacterMovementComponent { GENERATED_BODY()
public:
	virtual void SetBase(FMovementBaseInterfaceData* D, const FName Bone = NAME_None, bool bNotify = true) override { Super::SetBase(D, Bone, bNotify); }
	virtual bool ServerCheckClientError(float T, float Dt, const FVector& A, const FVector& W, const FVector& R, FMovementBaseInterfaceData* B, FName Bone, uint8 M) override { return Super::ServerCheckClientError(T, Dt, A, W, R, B, Bone, M); }
	virtual bool ServerExceedsAllowablePositionError(float T, float Dt, const FVector& A, const FVector& W, const FVector& R, FMovementBaseInterfaceData* B, FName Bone, uint8 M) override { return Super::ServerExceedsAllowablePositionError(T, Dt, A, W, R, B, Bone, M); }
	virtual bool ServerShouldUseAuthoritativePosition(float T, float Dt, const FVector& A, const FVector& W, const FVector& R, FMovementBaseInterfaceData* B, FName Bone, uint8 M) override { return Super::ServerShouldUseAuthoritativePosition(T, Dt, A, W, R, B, Bone, M); }
	virtual void ClientAdjustPosition_Implementation(float T, FVector L, FVector V, FMovementBaseInterfaceData* B, FName Bone, bool H, bool Rel, uint8 M, TOptional<FRotator> O = TOptional<FRotator>()) override { Super::ClientAdjustPosition_Implementation(T, L, V, B, Bone, H, Rel, M, O); }
};
UCLASS() class AZqChar : public ACharacter { GENERATED_BODY()
public:
	void Use();
	virtual void OnReplicationStartedForIris(const FOnReplicationStartedParams& P) override { Super::OnReplicationStartedForIris(P); }
	virtual void OnStopReplicationForIris(const FOnStopReplicationParams& P) override { Super::OnStopReplicationForIris(P); }
};
UCLASS() class UZqComp : public UActorComponent { GENERATED_BODY()
public:
	virtual void OnReplicationStartedForIris(const FOnReplicationStartedParams& P) override { Super::OnReplicationStartedForIris(P); }
	virtual void OnStopReplicationForIris(const FOnStopReplicationParams& P) override { Super::OnStopReplicationForIris(P); }
};
UCLASS() class AZqPC : public APlayerController { GENERATED_BODY()
public:
	virtual bool InputTouch(const FTouchId Id, const ETouchType::Type Type, const FVector2D& L, const float F, const uint64 Ts) override { return Super::InputTouch(Id, Type, L, F, Ts); }
	virtual void SetupInputComponent() override; void OnT(ETouchIndex::Type I, FVector L) {}
};
UCLASS() class UZqWidget : public UUserWidget { GENERATED_BODY()
public:
	virtual bool ShouldAutomaticallyRegisterInputOnConstruction() const override { return true; }
	virtual void NativeConstruct() override { Super::NativeConstruct(); if (InputComponent) { InputComponent->Priority = 1; } }
};
UCLASS() class UZqGE : public UGameplayEffect { GENERATED_BODY() public: UZqGE(); };
UCLASS() class UZqSettings : public UEnhancedInputUserSettings { GENERATED_BODY()
public:
	virtual void OnKeyMappingRegisteredToProfile(UEnhancedPlayerMappableKeyProfile* P, FPlayerKeyMapping& R, const FEnhancedActionKeyMapping& S) override { Super::OnKeyMappingRegisteredToProfile(P, R, S); }
};
UCLASS() class UZqPath : public UPathFollowingComponent { GENERATED_BODY() public: bool Has() const { return NavMovementInterface != nullptr; } };
USTRUCT() struct FZqData { GENERATED_BODY() UPROPERTY() int32 V = 0; };
USTRUCT() struct FZqTask : public FStateTreeTaskCommonBase { GENERATED_BODY()
	using FInstanceDataType = FZqData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& T) const override;
};
