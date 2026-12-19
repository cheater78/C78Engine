#pragma once
#include <C78E/Math/Math.h>

namespace C78E::Physics {

	struct PhysicsMaterial {
	public:
		PhysicsMaterial() = default;
		PhysicsMaterial(const PhysicsMaterial& other) {
			dynamicFriction = other.dynamicFriction;
			staticFriction = other.staticFriction;
			restitution = other.restitution;
		}
		~PhysicsMaterial() = default;

		Math::scalar dynamicFriction = 0.0f;
		Math::scalar staticFriction = 0.0f;
		Math::scalar restitution = 1.0f;
	};

}