#pragma once
#include "CollisionObject.h"

namespace C78E::Physics {

	template <Math::Dimension dim>
	class CollisionSolver {
	public:
		using vecd = Math::vec<dim>;
		virtual ~CollisionSolver() = default;

		virtual void solve(std::vector<Collision<dim>>& collisions, Timestep deltaTime) = 0;

	};

}