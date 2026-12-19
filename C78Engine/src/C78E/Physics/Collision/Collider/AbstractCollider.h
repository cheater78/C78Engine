#pragma once
#include <C78E/Math/Math.h>

namespace C78E::Physics {
	
	/**
	 * @brief abstract Collider, implementations describe the shapes on which Collisions can be tested
	 * @tparam dim 2D or 2D
	 */
	template<Math::Dimension dim>
	struct Collider {
	public:
		using vecd = Math::vec<dim>;
		using Point = Math::Point<dim>;
		using Vector = Math::Vector<dim>;
		using AABB = Math::AABB<dim>;
		using Transform = Math::Transform<dim>;

		enum class Type {
			None = 0, Plane, Sphere, AABB, Capsule, Cylinder, Hull, Mesh, TYPE_SIZE
		};
	public:
		static Vector calculateColliderDistanceVec(const Collider<dim>& colliderA, Transform& transformA, const Collider<dim>& colliderB, Transform& transformB, const Vector& direction) {
			return colliderB.nearSurfacePoint(transformB, -direction) - colliderA.nearSurfacePoint(transformA, +direction);
		}

	public:
		Collider() = default;
		Collider(Collider&) = default;
		Collider(const Collider&) = default;
		virtual ~Collider() = default;

		virtual Point nearSurfacePoint(Transform& transformToPointSpace, const Point& point) const = 0;
		virtual Point nearSurfacePoint(Transform& transformToVectorSpace, const Vector& direction) const = 0;
		virtual AABB getBounds() const = 0;
		virtual Type getType() const { return Type::None; }

		template<typename ColliderType>
		ColliderType* asPtr() {
			C78E_CORE_STATIC_ASSERT(C78E_EXPANDALL_MACRO(std::is_base_of<Collider<dim>, ColliderType>::value), "Collider::as: ColliderType incompatible(does not have Base Collider<dim>)!");
			ColliderType* collider = dynamic_cast<ColliderType*>(this);
			C78E_CORE_ASSERT(collider, "Collider::asPtr: ColliderType* incompatible!");
			return collider;
		}

		template<typename ColliderType>
		const ColliderType* asPtr() const {
			C78E_CORE_STATIC_ASSERT(C78E_EXPANDALL_MACRO(std::is_base_of<Collider<dim>, ColliderType>::value), "Collider::as: ColliderType incompatible(does not have Base Collider<dim>)!");
			const ColliderType* collider = dynamic_cast<const ColliderType*>(this);
			C78E_CORE_ASSERT(collider, "Collider::asPtr: ColliderType* incompatible!");
			return collider;
		}

		template<typename ColliderType>
		ColliderType& as() {
			C78E_CORE_STATIC_ASSERT(C78E_EXPANDALL_MACRO(std::is_base_of<Collider<dim>, ColliderType>::value), "Collider::as: ColliderType incompatible(does not have Base Collider<dim>)!");
			ColliderType* collider = dynamic_cast<ColliderType*>(this);
			C78E_CORE_ASSERT(collider, "Collider::as: ColliderType& incompatible!");
			return *collider;
		}

		template<typename ColliderType>
		const ColliderType& as() const {
			C78E_CORE_STATIC_ASSERT(C78E_EXPANDALL_MACRO(std::is_base_of<Collider<dim>, ColliderType>::value), "Collider::as: ColliderType incompatible(does not have Base Collider<dim>)!");
			const ColliderType* collider = dynamic_cast<const ColliderType*>(this);
			C78E_CORE_ASSERT(collider, "Collider::as: ColliderType& incompatible!");
			return *collider;
		}

	protected:
	};

}