#pragma once

#include <cstdint>

using std::int8_t;
using std::uint8_t;
using std::int16_t;
using std::uint16_t;
using std::int32_t;
using std::uint32_t;
using std::int64_t;
using std::uint64_t;

namespace zore {

	inline constexpr int8_t int8_max = INT8_MAX;
	inline constexpr int8_t int8_min = INT8_MIN;
	inline constexpr uint8_t uint8_max = UINT8_MAX;

	inline constexpr int16_t int16_max = INT16_MAX;
	inline constexpr int16_t int16_min = INT16_MIN;
	inline constexpr uint16_t uint16_max = UINT16_MAX;

	inline constexpr int32_t int32_max = INT32_MAX;
	inline constexpr int32_t int32_min = INT32_MIN;
	inline constexpr uint32_t uint32_max = UINT32_MAX;

	inline constexpr int64_t int64_max = INT64_MAX;
	inline constexpr int64_t int64_min = INT64_MIN;
	inline constexpr uint64_t uint64_max = UINT64_MAX;
}