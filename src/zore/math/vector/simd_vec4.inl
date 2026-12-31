#pragma once

#ifdef __INTELLISENSE__
#include "zore/math/vector/vec4.hpp"
#endif

#include "zore/math/simd/simd_float32_4.hpp"
#include "zore/math/simd/simd_int32_4.hpp"
#include "zore/math/simd/simd_uint32_4.hpp"
#include <type_traits>

namespace zm {

	//========================================================================
	//  Vector 4 with SIMD backing
	//========================================================================

	template <zore::numeric T>
		requires simd_enabled<T, 4>
	struct alignas(sizeof(T) * 4) vec_base<T, 4> {
	public:
		// Constructors -------------------
		ALWAYS_INLINE constexpr vec_base() : x(), y(), z(), w() {}
		template <zore::numeric U>
		ALWAYS_INLINE constexpr vec_base(U s) : vec_base(s, s, s, s) {}
		template <zore::numeric U, zore::numeric V, zore::numeric W, zore::numeric X>
		ALWAYS_INLINE constexpr vec_base(U x, V y, W z, X w) : x(static_cast<T>(x)), y(static_cast<T>(y)), z(static_cast<T>(z)), w(static_cast<T>(w)) {}
		template <zore::numeric U, zore::numeric V>
		ALWAYS_INLINE constexpr vec_base(U x, const vec_base<V, 3>& yzw) : vec_base(x, yzw.x, yzw.y, yzw.z) {}
		template <zore::numeric U, zore::numeric V>
		ALWAYS_INLINE constexpr vec_base(const vec_base<V, 3>& xyz, U w) : vec_base(xyz.x, xyz.y, xyz.z, w) {}
		template <zore::numeric U, zore::numeric V, zore::numeric W>
		ALWAYS_INLINE constexpr vec_base(const vec_base<U, 2>& xy, V z, W w) : vec_base(xy.x, xy.y, z, w) {}
		template <zore::numeric U, zore::numeric V, zore::numeric W>
		ALWAYS_INLINE constexpr vec_base(U x, const vec_base<V, 2>& yz, W w) : vec_base(x, yz.x, yz.y, w) {}
		template <zore::numeric U, zore::numeric V, zore::numeric W>
		ALWAYS_INLINE constexpr vec_base(U x, V y, const vec_base<W, 2>& zw) : vec_base(x, y, zw.x, zw.y) {}
		template <zore::numeric U, zore::numeric V>
		ALWAYS_INLINE constexpr vec_base(const vec_base<U, 2>& xy, const vec_base<V, 2>& zw) : vec_base(xy.x, xy.y, zw.x, zw.y) {}
		template <zore::numeric U>
		ALWAYS_INLINE constexpr vec_base(const vec_base<U, 4>& o) {
			if constexpr (simd_enabled<U, 4>) {
				if (!std::is_constant_evaluated()) {
					v = simd<T, 4>(o.v);
					return;
				}
			}
			*this = vec_base(o.x, o.y, o.z, o.w);
		}
		ALWAYS_INLINE vec_base(const simd<T, 4>& o) : v(o) {}

	public:
		// Comparison ---------------------
		ALWAYS_INLINE constexpr bool operator== (const vec_base& o) const {
			if (std::is_constant_evaluated())
				return x == o.x && y == o.y && z == o.z && w == o.w;
			constexpr int m = std::floating_point<T> ? 0xF : 0xFFFF;
			return mask(v == o.v) == m;
		}
		ALWAYS_INLINE constexpr bool operator!= (const vec_base& o) const { return !(*this == o); }
		// Bit Operations -----------------
		ALWAYS_INLINE vec_base  operator>> (T s) const requires std::integral<T> { return { v >> s }; }
		ALWAYS_INLINE vec_base& operator>>=(T s)       requires std::integral<T> { v >>= s; return *this; }
		ALWAYS_INLINE vec_base  operator<< (T s) const requires std::integral<T> { return { v << s }; }
		ALWAYS_INLINE vec_base& operator<<=(T s)       requires std::integral<T> { v <<= s; return *this; }
		// Arithmetic ---------------------
		ALWAYS_INLINE constexpr vec_base  operator+  () const { return *this; }
		ALWAYS_INLINE constexpr vec_base  operator+  (const vec_base& o) const {
			if (std::is_constant_evaluated())
				return { x + o.x, y + o.y, z + o.z, w + o.w };
			return v + o.v;
		}
		ALWAYS_INLINE constexpr vec_base& operator+= (const vec_base& o) { return *this = *this + o; }
		ALWAYS_INLINE constexpr vec_base  operator-  () const {
			if (std::is_constant_evaluated())
				return { -x, -y, -z, -w };
			return -v;
		}
		ALWAYS_INLINE constexpr vec_base  operator-  (const vec_base& o) const {
			if (std::is_constant_evaluated())
				return { x - o.x, y - o.y, z - o.z, w - o.w };
			return v - o.v;
		}
		ALWAYS_INLINE constexpr vec_base& operator-= (const vec_base& o) { return *this = *this - o; }
		ALWAYS_INLINE constexpr vec_base  operator*  (const vec_base& o) const {
			if (std::is_constant_evaluated())
				return { x * o.x, y * o.y, z * o.z, w * o.w };
			return v * o.v;
		}
		ALWAYS_INLINE constexpr vec_base& operator*= (const vec_base& o) { return *this = *this * o; }
		ALWAYS_INLINE constexpr vec_base  operator/  (const vec_base& o) const {
			if (std::is_constant_evaluated())
				return { x / o.x, y / o.y, z / o.z, w / o.w };
			return v / o.v;
		}
		ALWAYS_INLINE constexpr vec_base& operator/= (const vec_base& o) { return *this = *this / o; }
		// Other --------------------------
		ALWAYS_INLINE       T& operator[](int index) { return data[index]; }
		ALWAYS_INLINE const T& operator[](int index) const { return data[index]; }
		ALWAYS_INLINE T Sum() const { return v.hsum(); }
		ALWAYS_INLINE T Dot(const vec_base& o) const { return v.dot(o.v); }
		ALWAYS_INLINE float Length() const { return std::sqrtf(static_cast<float>(v.dot(v))); }
		ALWAYS_INLINE vec_base& Normalize() requires std::floating_point<T> { (*this) *= (1.f / Length()); return *this; }

	public:
		// Data ---------------------------
		union {
			struct { T x, y, z, w; };
			struct { T r, g, b, a; };
			T data[4];
			simd<T, 4> v;
		};
	};

	//========================================================================
	// Static Operators
	//========================================================================

	template <zore::numeric T>
	ALWAYS_INLINE vec_base<T, 4> Min(const vec_base<T, 4>& a, const vec_base<T, 4>& b) requires simd_enabled<T, 4> { return min(a.v, b.v); }
	template <zore::numeric T>
	ALWAYS_INLINE vec_base<T, 4> Max(const vec_base<T, 4>& a, const vec_base<T, 4>& b) requires simd_enabled<T, 4> { return max(a.v, b.v); }
	template <std::floating_point T>
	ALWAYS_INLINE vec_base<T, 4> Floor(const vec_base<T, 4>& v) requires simd_enabled<T, 4> { return floor(v.v); }
	template <std::floating_point T>
	ALWAYS_INLINE vec_base<T, 4> Ceil(const vec_base<T, 4>& v) requires simd_enabled<T, 4> { return ceil(v.v); }
	template <std::floating_point T>
	ALWAYS_INLINE vec_base<T, 4> Round(const vec_base<T, 4>& v) requires simd_enabled<T, 4> { return round(v.v); }
	template <std::floating_point T>
	ALWAYS_INLINE vec_base<T, 4> Trunc(const vec_base<T, 4>& v) requires simd_enabled<T, 4> { return trunc(v.v); }
}