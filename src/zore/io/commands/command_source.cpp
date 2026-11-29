#include "zore/io/commands/command_source.hpp"
#include "zore/debug.hpp"

namespace zore::Command {

	//========================================================================
	//	Command Source
	//========================================================================

	Source::Source(MessageCallback message_callback) : m_message_callback(message_callback) {
		ENSURE(m_message_callback, "Command source message callback must not be null.");
	}

	Source& Source::Default() {
		static Source default_source([](std::string_view message, LogLevel level) -> bool {
			Logger::Print(level, std::format("  {}", message));
			return level != LogLevel::ERR;
		});
		return default_source;
	}

	bool Source::Message(LogLevel level, std::string_view message) const {
		return m_message_callback(message, level);
	}

	bool Source::Error(std::string_view message) const {
		return m_message_callback(message, LogLevel::ERR);
	}

	void Source::Add(std::string_view permission) {
		m_permissions.insert(std::string(permission));
	}

	void Source::Remove(std::string_view permission) {
		m_permissions.erase(std::string(permission));
	}

	bool Source::Has(const std::set<std::string>& required) const {
		for (const auto& p : required)
			if (m_permissions.find(p) == m_permissions.end())
				return false;
		return true;
	}
}