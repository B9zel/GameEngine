#include <Runtime/includes/ActorComponent.h>
#include <Core/includes/World.h>

ActorComponent::ActorComponent(const CoreEngine::InitializeObject& InitParam) : Object(InitParam)
{
}

void ActorComponent::BeginPlay()
{
}
void ActorComponent::UpdateComponent(float deltaTime)
{
}

void ActorComponent::DestroyComponent()
{
	EndPlay();

	NotifyUnregisteredComponent();
	MarkGarbage();
}

void ActorComponent::InitProperties()
{
	Object::InitProperties();

	updateFunc.SetUpdateMethod(&ActorComponent::UpdateComponent, this);
}

void ActorComponent::EndPlay()
{


}

void ActorComponent::UnregisterComponent()
{
	GetWorld()->GetUpdateManager()->RemoveFunction(&updateFunc);
	isRegistered = false;
}

void ActorComponent::RegisteredComponent()
{
	GetWorld()->GetUpdateManager()->AddFunction(&updateFunc);
}

void ActorComponent::PreRegisterComponent()
{
	if (!GetOwner()->GetIsRegister())
	{
		IsCreatedNative = true;
	}
}
void ActorComponent::SetOwner(Actor* Owner)
{
	this->Owner = Owner;
}

Actor* ActorComponent::GetOwner() const
{
	return Owner;
}
bool ActorComponent::GetIsActive() const
{
	return isActivate;
}
bool ActorComponent::GetIsCreatedNative() const
{
	return IsCreatedNative;
}

void ActorComponent::NotifyRegisteredComponent()
{
	if (isRegistered) return;

	RegisteredComponent();

	isRegistered = true;
}

void ActorComponent::NotifyUnregisteredComponent()
{
	if (!isRegistered) return;
	
	UnregisterComponent();
	isRegistered = false;
}
