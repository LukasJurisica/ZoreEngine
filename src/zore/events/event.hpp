#pragma once

#include <concepts>

namespace zore::event {

	//========================================================================
	//	Event Base
	//========================================================================

	struct Base {
	public:
		virtual ~Base() = default;

		void Consume(bool value = true) const {
			consumed = value;
		}

	public:
		mutable bool consumed = false;
	};

	template <typename T>
	concept Derivative = std::derived_from<T, event::Base>;
}