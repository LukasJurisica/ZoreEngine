#include "zore/networking/http/response.hpp"
#include "zore/utils/string.hpp"
#include "zore/debug.hpp"
#include <charconv>

namespace zore::net::http {

	//========================================================================
	//	HTTP Response
	//========================================================================

	Response::Response(Method request_method) : m_request_method(request_method) {}

	Response::State Response::Append(const char* data, size_t size) {
		if (m_state != State::COMPLETE && m_state != State::ERROR) {
			m_pending.append(data, size);
			if (m_state == State::HEADER)
				ParseHeader();
			if (m_state == State::FIXED_BODY)
				ParseFixedBody();
			else if (m_state == State::CHUNKS)
				ParseChunks();
			if (m_state == State::TRAILERS)
				ParseTrailers();
		}
		return m_state;
	}

	const std::string& Response::GetField(const std::string& key) const {
		auto it = m_fields.find(String::Lower(key));
		if (it != m_fields.end())
			return it->second;
		static const std::string EMPTY;
		return EMPTY;
	}

	bool Response::ParseSize(std::string_view value, size_t& size, int base) {
		if (value.empty())
			return false;
		const auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), size, base);
		return error == std::errc() && end == value.data() + value.size();
	}

	void Response::ParseFields() {
		if (m_remaining == 0)
			return;
		std::string_view content(m_pending.begin(), m_pending.begin() + m_remaining);
		std::vector<std::string_view> header_lines = String::SplitV(content, "\r\n");
		std::string_view status_line = header_lines.front();

		for (int i = 0; i < header_lines.size(); i++) {
			size_t colon = header_lines[i].find(':');
			if (colon == 0 || colon == header_lines[i].size() - 1 || colon == std::string::npos)
				return Fail("Invalid header field");
			std::string key = String::Lower(header_lines[i].substr(0, colon));
			std::string_view value = String::TrimV(header_lines[i].substr(colon + 1), " \t");
			auto [it, inserted] = m_fields.try_emplace(key, value);
			if (!inserted)
				it->second += ", " + std::string(value);
		}
		m_remaining = 0;
	}

	void Response::ParseHeader() {
		size_t header_size = m_pending.find("\r\n\r\n");
		if (header_size == std::string::npos)
			return;

		// Parse status line
		size_t status_end = m_pending.find("\r\n");
		std::string_view status_line = std::string_view(m_pending).substr(0, status_end);
		if (!(status_line.starts_with("HTTP/1.0 ") || status_line.starts_with("HTTP/1.1 ")) || (status_line.size() > 12 && status_line[12] != ' '))
			return Fail("Invalid status line");
		size_t code = 0;
		if (!ParseSize(status_line.substr(9, 3), code) || code < 100 || code > 599)
			return Fail("Invalid status code");
		m_status = static_cast<Status>(code);
		m_pending.erase(0, status_end + 2);
		header_size -= status_end + 2;
		m_remaining = header_size;

		ParseFields();
		m_pending.erase(0, header_size + 4);
		if (m_state == State::ERROR)
			return;

		if (m_request_method == Method::HEAD || GetStatusClass() == 1 || m_status == Status::NO_CONTENT || m_status == Status::NOT_MODIFIED || (m_request_method == Method::CONNECT && GetStatusClass() == 2))
			m_state = State::COMPLETE;
		else {
			auto encoding = m_fields.find("transfer-encoding");
			auto length = m_fields.find("content-length");

			if (encoding != m_fields.end() && length != m_fields.end()) {
				return Fail("Ambiguous framing: both Transfer-Encoding and Content-Length headers present");
			}
			else if (encoding != m_fields.end()) {
				if (String::Lower(encoding->second) != "chunked")
					return Fail("Unsupported Transfer-Encoding value");
				m_state = State::CHUNKS;
				Logger::Log("CHUNKED");
			}
			else if (length != m_fields.end()) {
				if (!ParseSize(length->second, m_remaining))
					return Fail("Invalid Content-Length value");
				m_state = m_remaining == 0 ? State::COMPLETE : State::FIXED_BODY;
			}
			else {
				Fail("No framing information: neither Transfer-Encoding nor Content-Length headers present");
			}
		}
	}

	void Response::ParseFixedBody() {
		m_body.append(m_pending.substr(0, m_remaining));
		m_remaining -= m_pending.size();
		m_pending.clear();
		if (m_remaining > 0)
			return;
		m_state = State::COMPLETE;
	}

	void Response::ParseChunks() {
		while(true) {
			if (m_remaining == 0) {
				size_t end = m_pending.find("\r\n");
				if (end == std::string::npos)
					return;
				if (!ParseSize(std::string_view(m_pending).substr(0, end), m_remaining, 16))
					return Fail("Invalid chunk size");
				
				if (m_remaining == 0) {
					m_state = State::TRAILERS;
					m_pending.erase(0, end);
					return;
				}
				else {
					m_pending.erase(0, end + 2);
				}
			}

			if (m_pending.size() < m_remaining + 2)
				return;
			else {
				m_body.append(m_pending.substr(0, m_remaining));
				m_pending.erase(0, m_remaining + 2);
				m_remaining = 0;
			}
		}
	}

	void Response::ParseTrailers() {
		size_t trailer_size = m_pending.find("\r\n\r\n");
		if (trailer_size == std::string::npos)
			return;

		ParseFields();
		if (m_state != State::ERROR) 
			m_state = State::COMPLETE;
		m_pending.clear();
	}

	void Response::Fail(std::string_view message) {
		m_remaining = 0;
		m_state = State::ERROR;
		m_status = Status::INTERNAL_SERVER_ERROR;
		m_body = message;
	}
}