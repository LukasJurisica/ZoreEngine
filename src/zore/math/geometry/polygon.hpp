#pragma once

#include "zore/math/aabb.hpp"
#include <vector>

namespace zm {

	struct Polygon {
	public:
		struct Segment {
			zm::vec2 a, b;
		
			bool Crosses(const zm::vec2& point) const {
				if (point.y < a.y || point.y >= b.y)
					return false;
				return (b.x - a.x) * (point.y - a.y) > (b.y - a.y) * (point.x - a.x);
			}
		};

	public:
		Polygon(const std::vector<zm::vec2>& points) {
			if (points.size() < 3)
				return;

			bounds = points.front();
			segments.reserve(points.size());
			zm::vec2 previous = points.back();

			for (const zm::vec2& point : points) {
				bounds.Extend(point);
				if (previous.y < point.y)
					segments.push_back({ previous, point });
				else if (previous.y > point.y)
					segments.push_back({ point, previous });
				previous = point;
			}
		}

		const zm::aabb<2>& GetBounds() {
			return bounds;
		}

		bool Contains(const zm::vec2& point) {
			if (!bounds.Contains(point))
				return false;
			bool inside = false;
			for (const Segment& segment : segments)
				if (segment.Crosses(point))
					inside = !inside;
			return inside;
		}

	public:
		std::vector<Segment> segments;
		zm::aabb<2> bounds;
	};
}