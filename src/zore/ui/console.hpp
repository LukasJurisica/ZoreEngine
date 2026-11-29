#pragma once

#include "zore/debug/log_level.hpp"
#include <string>
#include <vector>

namespace zore {

	class Console {
	public:
		static void Draw();
		static void Print(const std::string& message, LogLevel level = LogLevel::LOG);
		static void Clear();
		static void Dump();
	};
}