#pragma once

#include <zore/ui/console.hpp>
#include <format>
#include <sstream>
#include <concepts>

template<typename T>
concept Loggable = requires(std::ostream& os, const T& value) {
	{ os << value } -> std::same_as<std::ostream&>;
};

namespace zore {

	class Logger {
	public:
		template<Loggable... Args>
		static inline void Print(LogLevel level, Args... args) {
			std::stringstream result;
			((result << args << ' '), ...);
			Console::Print(result.str(), level);
		}

		template<Loggable... Args>
		static inline void Log(Args... args) {
			Print(LogLevel::LOG, args...);
		}

		template<Loggable... Args>
		static inline void Info(Args... args) {
			Print(LogLevel::INFO, args...);
		}

		template<Loggable... Args>
		static inline void Warn(Args... args) {
			Print(LogLevel::WARN, args...);
		}

		template<Loggable... Args>
		static inline void Error(Args... args) {
			Print(LogLevel::ERR, args...);
		}
	};
}