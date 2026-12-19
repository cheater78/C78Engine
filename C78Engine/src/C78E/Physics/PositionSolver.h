#pragma once
#include "CollisionSolver.h"

namespace C78E::Physics {

	template <Math::Dimension dim>
	class PositionSolver : public CollisionSolver<dim> {
	public:
		using vecd = Math::vec<dim>;
		using Point = Math::Point<dim>;
		using Vector = Math::Vector<dim>;
		using Transform = Math::Transform<dim>;
		using CollisionObject = ::C78E::Physics::CollisionObject<dim>;
		using RigidBody = ::C78E::Physics::RigidBody<dim>;
		virtual ~PositionSolver() = default;

		virtual void solve(std::vector<Collision<dim>>& collisions, Timestep deltaTime) override {
			for(Collision<dim>& collision : collisions) {
				CollisionObject* aBody = collision.objA;
				CollisionObject* bBody = collision.objB;

				Transform& aTransform = aBody->getTransform();
				Transform& bTransform = bBody->getTransform();

				const Math::scalar aIsStatic = static_cast<Math::scalar>(aBody->isStatic());
				const Math::scalar bIsStatic = static_cast<Math::scalar>(bBody->isStatic());

				vecd resolution = collision.points.normal * collision.points.depth / glm::max(1.f, aIsStatic + bIsStatic);

				aTransform.setTranslation(aTransform.getTranslation() + Vector(resolution * (1.f - aIsStatic)));
				bTransform.setTranslation(bTransform.getTranslation() - Vector(resolution * (1.f - bIsStatic)));
			}
		}

	};

}