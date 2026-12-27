#pragma once

#include "zore/math/vector.hpp"

namespace zm {

	template <int DIMS, typename TYPE = float>
	class aabb {
	public:
		aabb() : min(0), max(0) {}
		aabb(const zm::vec_base<TYPE, DIMS>& point) : min(point), max(point) {}
		aabb(const zm::vec_base<TYPE, DIMS>& a, const zm::vec_base<TYPE, DIMS>& b) : min(zm::Min(a, b)), max(zm::Max(a, b)) {}

		bool Contains(const zm::vec_base<TYPE, DIMS>& point) const {
			for (int i = 0; i < DIMS; i++)
				if (point[i] < min[i] || point[i] > max[i])
					return false;
			return true;
		}

		bool Contains(const aabb& other) const {
			for (int i = 0; i < DIMS; i++)
				if (other.min[i] < min[i] || other.max[i] > max[i])
					return false;
			return true;
		}

		bool Intersects(const aabb& other) const {
			for (int i = 0; i < DIMS; i++)
				if (max[i] < other.min[i] || min[i] > other.max[i])
					return false;
			return true;
		}

		void Expand(const TYPE amount) {
			min -= amount;
			max += amount;
		}

		void Expand(const zm::vec_base<TYPE, DIMS>& amount) {
			min -= amount;
			max += amount;
		}

		void Extend(const zm::vec_base<TYPE, DIMS>& point) {
			min = zm::Min(min, point);
			max = zm::Max(max, point);
		}

		void Extend(const aabb& other) {
			min = zm::Min(min, other.min);
			max = zm::Max(max, other.max);
		}

		zm::vec_base<TYPE, DIMS> Size() const {
			return max - min;
		}

		zm::vec_base<TYPE, DIMS> Centre() const {
			return (min + max) * 0.5f;
		}

	public:
		zm::vec_base <TYPE, DIMS> min;
		zm::vec_base <TYPE, DIMS> max;
	};

	template <int DIMS, typename TYPE = float>
	aabb<DIMS, TYPE> Intersection(const aabb<DIMS, TYPE>& a, const aabb<DIMS, TYPE>& b) {
		zm::vec_base<TYPE, DIMS> min;
		zm::vec_base<TYPE, DIMS> max;

		for (int i = 0; i < DIMS; i++) {
			min[i] = std::max(a.min[i], b.min[i]);
			max[i] = std::min(a.max[i], b.max[i]);
			if (min[i] > max[i])
				return aabb<DIMS, TYPE>();
		}

		return aabb<DIMS, TYPE>(min, max);
	}
}