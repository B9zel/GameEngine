#include <Physics/Include/PhysRigidBody.h>
#include <btBulletDynamicsCommon.h>
#include <Core/includes/Base.h>
#include <Math/includes/Matrix.h>
#include <BulletDynamics/Dynamics/btRigidBody.h>
#include <Physics/Include/PhysScene.h>
#include <Core/includes/Engine.h>
#include <Core/includes/World.h>

namespace CoreEngine::Physic
{

	PhysRigidBody::PhysRigidBody(const PhysInitializationRigidBodySettings& settings)
	{
		m_RigidBody = MakeUniquePtr<btRigidBody>(0, nullptr, settings.CollisionShape.get());
		m_CollisionShape = std::move(settings.CollisionShape);

		SetSettings(settings.Data);
		m_RigidBody->setUserPointer(this);
	}

	void PhysRigidBody::SetSettings(const PhysDataSettings& data)
	{
		btTransform bulletTransform;
		bulletTransform.setFromOpenGLMatrix(Math::GetValuePtr(data.transform));
		GetRigidBody()->setWorldTransform(bulletTransform);

		GetRigidBody()->setLinearVelocity(btVector3(data.velocity.GetX(), data.velocity.GetY(), data.velocity.GetZ()));

		SetMass(data.mass);

		GetRigidBody()->setCollisionFlags(data.Mobility == EMotionType::STATIC ? btCollisionObject::CF_STATIC_OBJECT : 0);

		SetSimulatePhysics(data.IsSimulatePhysics);
	}

	void PhysRigidBody::SetMass(const float Mass)
	{
		if (!IsValidMass(Mass)) return;

		m_Mass = Mass;
		// Keep the requested mass for when simulation is enabled again.
		if (GetRigidBody()->isKinematicObject()) return;

		btVector3 inertia(0, 0, 0);
		if (Mass > 0.0f)
		{
			m_CollisionShape->calculateLocalInertia(Mass, inertia);
		}
		GetRigidBody()->setMassProps(Mass, inertia);
		GetRigidBody()->updateInertiaTensor();
		if (Mass > 0.0f)
		{
			Activate(true);
		}
	}

	void PhysRigidBody::SetTransform(const FMatrix4x4 transform)
	{
		btTransform bulletTransform;
		bulletTransform.setFromOpenGLMatrix(Math::GetValuePtr(transform));
		GetRigidBody()->setWorldTransform(bulletTransform);
	}

	void PhysRigidBody::SetVelocity(const FVector velocity)
	{
		GetRigidBody()->setLinearVelocity(btVector3(velocity.GetX(), velocity.GetY(), velocity.GetZ()));
	}

	void PhysRigidBody::SetSimulatePhysics(const bool IsSimulate)
	{
		int Flags = GetRigidBody()->getCollisionFlags();

		if (IsSimulate)
		{
			Flags &= ~btCollisionObject::CF_KINEMATIC_OBJECT;
			Flags &= ~btCollisionObject::CF_STATIC_OBJECT;

			GetRigidBody()->setCollisionFlags(Flags);

			SetMass(m_Mass);

			GetRigidBody()->setLinearVelocity(btVector3(0, 0, 0));
			GetRigidBody()->setAngularVelocity(btVector3(0, 0, 0));
			GetRigidBody()->clearForces();

			GetRigidBody()->forceActivationState(ACTIVE_TAG);
		}
		else
		{
			GetRigidBody()->setMassProps(0.0f, btVector3(0, 0, 0));
			GetRigidBody()->updateInertiaTensor();
			Flags &= ~btCollisionObject::CF_STATIC_OBJECT;
			Flags |= btCollisionObject::CF_KINEMATIC_OBJECT;

			GetRigidBody()->setCollisionFlags(Flags);
			GetRigidBody()->setLinearVelocity(btVector3(0, 0, 0));
			GetRigidBody()->setAngularVelocity(btVector3(0, 0, 0));
			GetRigidBody()->clearForces();

			GetRigidBody()->setActivationState(DISABLE_DEACTIVATION);
		}

		Activate(true);
	}

	void PhysRigidBody::SetCollisionResponce(const ECollisonChannel channel, const ECollisionResponce newResponce)
	{
		if (btBroadphaseProxy* Proxy = GetRigidBody()->getBroadphaseHandle())
		{
			Proxy->m_collisionFilterMask = MakeCollisionMask(Proxy->m_collisionFilterMask, channel, newResponce);
		}

		Responses[channel] = newResponce;
	}

	void PhysRigidBody::Activate(const bool ForceActivate)
	{
		GetRigidBody()->activate(ForceActivate);
	}

	int32 PhysRigidBody::MakeCollisionMask(const int32 SourceMask, const ECollisonChannel channel, const ECollisionResponce newResponce)
	{
		int32 ResMask = SourceMask;
		if (newResponce == ECollisionResponce::Ignore)
		{
			RemoveFlag(ResMask, static_cast<int32>(channel));
		}
		else
		{
			SetFlag(ResMask, static_cast<int32>(channel));
		}

		return ResMask;
	}

	const UniquePtr<btRigidBody>& PhysRigidBody::GetRigidBody() const
	{
		return m_RigidBody;
	}

	btCollisionShape* PhysRigidBody::GetCollisionShape() const
	{
		return m_CollisionShape.get();
	}

} // namespace CoreEngine::Physic
