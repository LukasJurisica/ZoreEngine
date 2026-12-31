#pragma once

#include "zore/io/commands/command_source.hpp"
#include "zore/io/commands/argument_parser.hpp"
#include "zore/structures/string_unordered_map.hpp"

namespace zore::Command {

	//========================================================================
	//	Command Context
	//========================================================================
	
	class Context {
	public:
		Context(const Source& source = Source::Default()) : m_source(source) {}

		const Source& Source() const {
			return m_source;
		}

		void Set(std::string_view key, std::string_view value) {
			m_values.emplace(std::string(key), value);
		}

		template <Parsable T>
		T Get(std::string_view key) const {
			auto iter = m_values.find(key);
			if (iter == m_values.end())
				throw ParseException("Missing context argument: " + std::string(key));
			return ArgumentParser<T>::Parse(iter->second);
		}

		template <Parsable T>
		T Get(std::string_view key, T default_value) const {
			auto iter = m_values.find(key);
			if (iter == m_values.end())
				return default_value;
			return ArgumentParser<T>::Parse(iter->second);
		}

		bool Has(std::string_view key) const {
			return m_values.contains(key);
		}

		inline void Fail(const std::string& message = "") {
			throw std::runtime_error(message);
		}

	private:
		zore::string_unordered_map<std::string_view> m_values;
		const Command::Source& m_source;
	};
}