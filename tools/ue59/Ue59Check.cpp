#include "Ue59Check.h"
#include "CascadeFunctionLibrary.h"
#include "Particles/ParticleSystemComponent.h"
#include "Engine/AssetManager.h"
#include "Engine/DataAsset.h"
#include "InputMappingContext.h"
#include "EnhancedPlayerInput.h"
#include "Components/SplineComponent.h"
#include "UObject/UObjectIterator.h"
#include "UObject/UObjectHash.h"
#include "AudioDevice.h"
#include "Sound/SoundAttenuation.h"
#include "Components/PostProcessComponent.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "StateTreeConditionBase.h"
#include "Conditions/StateTreeCommonConditions.h"
#include "EnvironmentQuery/Generators/EnvQueryGenerator_Donut.h"
#include "MassEntitySubsystem.h"
#include "Misc/CoreDelegates.h"
#include "Internationalization/TextChar.h"
#include <type_traits>
UE_STATETREE_ZEROED_TRIVIALLY_COPIED_NO_DESTRUCTOR_INSTANCEDATA(FZqData);
UZqGE::UZqGE()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	PRAGMA_DISABLE_DEPRECATION_WARNINGS
	StackingType = EGameplayEffectStackingType::AggregateByTarget;
	PRAGMA_ENABLE_DEPRECATION_WARNINGS
	StackLimitCount = 5; check(GetStackingType() == EGameplayEffectStackingType::AggregateByTarget);
}
void AZqPC::SetupInputComponent() { Super::SetupInputComponent(); InputComponent->BindTouch(IE_Pressed, this, &AZqPC::OnT); float X, Y; bool b; GetInputTouchState(ETouchIndex::Touch1, X, Y, b); if (PlayerInput) { for (const auto& S : PlayerInput->GetTouchStates()) { (void)S.Pressure; } } }
EStateTreeRunStatus FZqTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& T) const
{
	FStateTreeWeakExecutionContext Weak = Context.MakeWeakExecutionContext();
	TFunction<void()> Later = [Weak]() { Weak.FinishTask(EStateTreeFinishTaskType::Succeeded); };
	return EStateTreeRunStatus::Running;
}
class FZqRef : public FRefCountedObject {};
template<typename T> void ZqKind() { static_assert(!UE::CArray<T>); static_assert(!std::is_const_v<T>); static_assert(!std::is_member_pointer_v<T>); }
void AZqChar::Use()
{
	UCascadeFunctionLibrary::SpawnEmitterAtLocation(GetWorld(), nullptr, FVector::ZeroVector);
	UCascadeFunctionLibrary::SpawnEmitterAttached(nullptr, GetMesh(), TEXT("S"));
	UPrimitiveComponent* P = Cast<UPrimitiveComponent>(GetMovementBaseObject()); UObject* Q = GetCharacterMovement()->GetMovementBaseObject(); (void)P; (void)Q;
	const FVector V = MovementBaseUtility::GetMovementBaseVelocity(GetMovementBaseInterfaceData(), NAME_None); (void)V;
	const FPrimaryAssetType Type(TEXT("Recipe")); FPrimaryAssetTypeInfo Info(Type.GetName(), UPrimaryDataAsset::StaticClass(), false, false);
	UAssetManager::Get().ScanPathsForPrimaryAssets(Type, { TEXT("/Game/Recipes") }, &Info);
	UInputMappingContext* C = NewObject<UInputMappingContext>(this); (void)C->GetMappings().Num(); C->MapKey(nullptr, EKeys::E);
	StaticFindObject(UObject::StaticClass(), nullptr, TEXT("X"), EFindObjectFlags::ExactClass);
	TArray<UObject*> R; GetObjectsWithOuter(this, R, EGetObjectsFlags::None); ForEachObjectWithOuter(this, [](UObject*) {}, EGetObjectsFlags::IncludeNestedObjects); GetObjectsWithPackage(GetPackage(), R, EGetObjectsFlags::None); GetObjectsOfClass(AActor::StaticClass(), R, false);
	for (TObjectIterator<UDataAsset> It(RF_ClassDefaultObject, EInternalObjectFlags::None, EObjectIteratorFlags::ExactClass); It; ++It) {}
	FCoreDelegates::GetOnPostEngineInit().AddLambda([] {});
	UE::StateTree::EComparisonOperator Op = UE::StateTree::EComparisonOperator::Less; FStateTreeCompareIntCondition Cond(Op); (void)Cond;
	(void)FCollisionQueryFlag::Get().GetAllDynamicObjectsQueryFlag64(); FCollisionObjectQueryParams O(FCollisionObjectQueryParams::AllDynamicObjects); O.SetObjectTypesToQuery(O.GetObjectTypesToQuery());
	if (FAudioDeviceHandle D = GetWorld()->GetAudioDevice()) { float A, B; const FAttenuationListenerData L = FAttenuationListenerData::Create(*D.GetAudioDevice(), 0, GetActorTransform(), FSoundAttenuationSettings()); D->GetListenerRelativeAngles(L, A, B); }
	TRefCountPtr<FZqRef> Ref = new FZqRef; ZqKind<int32>(); const int32 UE_JOIN(Zq, Name) = FTextChar::IsWhitespace(TEXT(' ')); (void)ZqName;
	NewObject<USplineComponent>(this)->AddFloatPropertyAtSplineInputKey(0.f, 1.f, TEXT("W"));
	EEnvQueryPointSpacingMethod M = EEnvQueryPointSpacingMethod::BySpaceBetween; (void)M;
	TObjectPtr<UPrimitiveComponent> Ghost = GetMesh(); FCollisionQueryParams Params; Params.AddIgnoredComponent(Ghost.Get());
	EEnvQueryRunMode::Type Run = EEnvQueryRunMode::SingleResult; (void)Run;
	GetWorld()->AddPostProcessVolume(TWeakInterfacePtr<IInterface_PostProcessVolume>(NewObject<UPostProcessComponent>(this)));
	if (UMassEntitySubsystem* S = GetWorld()->GetSubsystem<UMassEntitySubsystem>()) { (void)S; }
}
