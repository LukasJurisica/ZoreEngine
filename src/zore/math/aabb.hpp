#pragma once

#include "zore/math/vector.hpp"

namespace zm {

	template <int DIMS, typename TYPE = float>
	class aabb {
	public:
		aabb() : min(0), max(0) {}
		aabb(const zm::vec_base<TYPE, DIMS>& min, const zm::vec_base<TYPE, DIMS>& max) : min(min), max(max) {}

		bool contains(const zm::vec_base<TYPE, DIMS>& point) const {
			for (int i = 0; i < DIMS; i++)
				if (point[i] < min[i] || point[i] > max[i])
					return false;
			return true;
		}

		bool contains(const aabb& other) const {
			for (int i = 0; i < DIMS; i++)
				if (other.min[i] < min[i] || other.max[i] > max[i])
					return false;
			return true;
		}

		bool intersects(const aabb& other) const {
			for (int i = 0; i < DIMS; i++)
				if (max[i] < other.min[i] || min[i] > other.max[i])
					return false;
			return true;
		}

	private:
		zm::vec_base <TYPE, DIMS> min;
		zm::vec_base <TYPE, DIMS> max;
	};

	template <int DIMS, typename TYPE = float>
	aabb<DIMS, TYPE> intersection(const aabb<DIMS, TYPE>& a, const aabb<DIMS, TYPE>& b) {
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