//#pragma once
//
//#include "zore/networking/http/enums.hpp"
//#include "zore/structures/string_unordered_map.hpp"
//#include <string>
//
//namespace zore::net::http {
//
//    //========================================================================
//    //	HTTP Response
//    //========================================================================
//
//    class Response {
//    public:
//        enum class State { HEADER, FIXED_BODY, CLOSE_BODY, CHUNK_SIZE, CHUNK_DATA, CHUNK_END, TRAILERS, COMPLETE, ERROR };
//
//    public:
//        Response(Method request_method);
//        ~Response() = default;
//
//		bool Append(const char* data, size_t size);
//        bool Finish();
//
//		State GetState() const { return m_state; }
//        Status GetStatus() const { return m_status; }
//        int GetStatusClass() const { return static_cast<int>(m_status) / 100; }
//        const std::string& GetField(const std::string& key) const;
//        const std::string& GetBody() const { return m_body; }
//
//    private:
//        bool ParseHeader(std::string_view header);
//        void Fail();
//
//    private:
//        zore::string_unordered_map<std::string> m_fields;
//        std::string m_body;
//        std::string m_pending;
//        size_t m_remaining = 0;
//		State m_state = State::HEADER;
//        Status m_status = Status::INVALID_RESPONSE;
//        Method m_request_method;
//    };
//}


#pragma once

#include "zore/networking/http/enums.hpp"
#include "zore/structures/string_unordered_map.hpp"
#include <string>

namespace zore::net::http {

    //========================================================================
    //	HTTP Response
    //========================================================================

    class Response {
    public:
        enum class State { HEADER, FIXED_BODY, CHUNKS, TRAILERS, COMPLETE, ERROR };

    public:
        Response(Method request_method);
        ~Response() = default;

        State Append(const char* data, size_t size);
        State GetState() const { return m_state; }
        Status GetStatus() const { return m_status; }
        int GetStatusClass() const { return static_cast<int>(m_status) / 100; }
        const std::string& GetField(const std::string& key) const;
        const std::string& GetBody() const { return m_body; }

    private:
        bool ParseSize(std::string_view value, size_t& size, int base = 10);
        void ParseFields();
        void ParseHeader();
		void ParseFixedBody();
		void ParseChunks();
		void ParseTrailers();
        void Fail(std::string_view message = "");

    private:
        zore::string_unordered_map<std::string> m_fields;
        std::string m_body;
        std::string m_pending;
        size_t m_remaining = 0;
        State m_state = State::HEADER;
        Status m_status = Status::INTERNAL_SERVER_ERROR;
        Method m_request_method;
    };
}

