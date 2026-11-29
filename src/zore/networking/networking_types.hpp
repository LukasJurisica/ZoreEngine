#pragma once

#include "zore/utils/sized_integer.hpp"
#include "zore/platform.hpp"

#if defined(PLATFORM_WINDOWS)
using socket_t = uintptr_t;
using sockaddr_length_t = int;
#elif defined(PLATFORM_LINUX)
#include <sys/socket.h>
using socket_t = int;
using sockaddr_length_t = socklen_t;
#endif

struct sockaddr_storage;
struct sockaddr;

namespace zore::net {
	enum class Protocol : uint8_t { TCP, UDP };
}
