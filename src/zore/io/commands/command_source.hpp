#pragma once

#include "zore/debug/log_level.hpp"
#include <string>
#include <set>

namespace zore::Command {

	//========================================================================
	//	Command Source
	//========================================================================
	
	class Source {
	public:
		using MessageCallback = bool(*)(std::string_view, LogLevel);

	public:
		Source(MessageCallback message_callback);

	public:
		static Source& Default();
		bool Message(LogLevel level, std::string_view message) const;
		bool Error(std::string_view message) const;

		void Add(std::string_view permission);
		void Remove(std::string_view permission);
		bool Has(const std::set<std::string>& required) const;

	private:
		MessageCallback m_message_callback;
		std::set<std::string> m_permissions;
	};
}