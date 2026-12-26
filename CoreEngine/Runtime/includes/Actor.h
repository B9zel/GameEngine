#pragma once
#include <Core/includes/Base.h>
#include <Runtime/CoreObject/Include/Object.h>
#include <Core/includes/UpdateFunction.h>
#include <Core/includes/World.h>
#include <Core/includes/UpdateManager.h>
#include <Math/includes/Transform.h>
#include <Runtime/includes/ActorComponent.h>
#include <Runtime/includes/SceneComponent.h>
#include <Actor.generated.h>

class Actor;
class Level;

namespace CoreEngine
{
	class UpdateFunction;

	namespace Runtime
	{
		class SceneComponent;
		class ActorComponent;
		class Controller;

		class UpdateActorFunction : public UpdateFunction
		{
		public:

			UpdateActorFunction() : UpdateDelegate(nullptr, nullptr)
			{
				CanUpdate = true;
				Interval = 0.0f;
				LastTimeUpdate = 0.0f;
				stage = EStageUpdate::PRE_UPDATE;
			}

		public:

			virtual void ExecuteUpdate(float deltaTime) override
			{
				if (!CanUpdate) return;

				LastTimeUpdate += deltaTime;
				if (LastTimeUpdate >= Interval)
				{
					UpdateDelegate.Invoke(std::move(deltaTime));
					LastTimeUpdate = 0.0f;
				}
			}
			void SetUpdateMethod(void (Actor::*method)(float), Actor* obj)
			{
				UpdateDelegate = MethodPtr<Actor, void(float)>(obj, method);
			}

		private:

			MethodPtr<Actor, void(float)> UpdateDelegate;
		};

	} // namespace Runtime
} // namespace CoreEngine

RCLASS();
class Actor : public Object
{

	GENERATED_BODY()

public:

	friend CoreEngine::UpdateFunction;
	friend Level;

public:

	Actor(const CoreEngine::InitializeObject& Initilize);

public:

	virtual void InitProperties() override;
	virtual void RegisterAll();
	virtual void DispatchBeginPlay();
	virtual void InitComponents();
	virtual void PostSpawnActor();

	void Registered();
	template <class ReturnType> ReturnType* CreateSubObject(const String& Name);

	template <class ReturnType> ReturnType* CreateRuntimeSubObject();
	template <class ReturnType = ActorComponent> ReturnType* CreateSubObject(CoreEngine::Reflection::ClassField* Class, const String& Name);

	SceneComponent* GetRootComponent() const;
	void SetRootComponent(SceneComponent* root);

	FVector GetActorLocation() const;
	FVector GetActorScale() const;
	FVector GetActorRotation() const;
	FTransform GetActorTransform() const;
	FVector GetActorForwardVector() const;
	FVector GetActorRightVector() const;
	Actor* GetOwner() const;
	Level* GetLevel() const
	{
		return m_Level;
	}
	bool GetIsRegister() const;

	void SetActorLocation(const FVector& newLocation);
	void SetActorScale(const FVector& newScale);
	void SetActorRotation(const FVector& newRotation);
	void SetActorTransform(const FTransform& newTransform);
	void SetOwner(Actor* newOwner);

	void AddActorLocation(const FVector& AddValue);
	void AddActorRotation(const FVector& AddValue);

	bool RemoveComponent(ActorComponent* Component);

	template <class TClass> TClass* FindComponentByClass();
	template <class TClass> DArray<TClass*> FindComponentsByClass();
	DArray<ActorComponent*> FindComponentsByClass(CoreEngine::Reflection::ClassField* Class);

	const DArray<ActorComponent*>& GetComponents() const;

	virtual void PreSerialize() override;
	virtual void PreDeserialize() override;

	virtual void Destroy();
	virtual void RouteEndPlay();

protected:

	virtual void BeginPlay();
	virtual void EndPlay();
	virtual void Update(float deltaTime);
	virtual void OnRegistered();
	virtual void OnSerialize(CoreEngine::SerializeAchive& Achive) override;
	virtual void OnDeserialize(CoreEngine::SerializeAchive& Achive) override;
	virtual void OnDestroy();
	virtual void Unregister();
	virtual void PreRegistered();
	virtual void PreRegisterAll();

	DArray<ActorComponent*>& GetComponents_Source();

private:

	void NativeUpdate(float deltaTime);
	void UnregisterAllComponents();

protected:

	SceneComponent* RootComponent;
	CoreEngine::Runtime::UpdateActorFunction actorUpdate;

	Actor* Owner;
	RPROPERTY();
	DArray<ActorComponent*> Components;

private:

	Level* m_Level{nullptr};
	bool m_IsDestroying{false};

	bool isBeginedPlay{false};
	bool isRegister{false};

	FVector m_Direction;
};
template <class ReturnType> inline ReturnType* Actor::CreateSubObject(const String& Name)
{
	return CreateSubObject<ReturnType>(ReturnType::GetStaticClass(), Name);
}
template <class ReturnType> inline ReturnType* Actor::CreateRuntimeSubObject()
{
	ReturnType* newComponent = CreateSubObject<ReturnType>();
	newComponent->RegistredComponent();

	return newComponent;
}
template <class ReturnType> inline ReturnType* Actor::CreateSubObject(CoreEngine::Reflection::ClassField* Class, const String& Name)
{
	if (!Class->IsChildClassOf(ActorComponent::GetStaticClass())) return nullptr;

	ReturnType* obj = CreateObject<ReturnType>(Class);
	if (obj)
	{
		obj->SetOwner(this);
		obj->SetOuter(this);
	}

	obj->SetName(Name);
	if (GetIsRegister())
	{
		obj->PreRegisterComponent();
		obj->NotifyRegisteredComponent();
	}

	if (Class->IsChildClassOf(SceneComponent::GetStaticClass()))
	{
		auto* newClass = reinterpret_cast<SceneComponent*>(obj);
		if (RootComponent)
		{
			newClass->SetupToAttachment(RootComponent);
			newClass->SetTransform(FTransform(FVector(0.0f), FVector(0.0f), FVector(1.0f)));
		}
	}

	if (isBeginedPlay)
	{
		obj->BeginPlay();
	}

	Components.emplace_back(obj);
	// ComponentsGC.emplace_back(obj);
	return obj;
}
template <class TClass> inline TClass* Actor::FindComponentByClass()
{
	if (!IsParentClass<ActorComponent, TClass>()) return nullptr;
	for (ActorComponent* i : Components)
	{
		// auto* res = dynamic_cast<TClass*>(i)
		if (i->GetClass()->IsChildClassOf(TClass::GetStaticClass()))
		{
			return dynamic_cast<TClass*>(i);
		}
	}
	return nullptr;
}
template <class TClass> inline DArray<TClass*> Actor::FindComponentsByClass()
{
	if (!IsParentClass<ActorComponent, TClass>()) return DArray<TClass*>();
	DArray<TClass*> Res;
	for (ActorComponent* i : Components)
	{
		// auto* res = dynamic_cast<TClass*>(i)
		if (i->GetClass()->IsChildClassOf(TClass::GetStaticClass()))
		{
			Res.emplace_back(dynamic_cast<TClass*>(i));
		}
	}
	return Res;
}
