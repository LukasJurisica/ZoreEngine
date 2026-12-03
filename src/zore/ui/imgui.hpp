#include "zore/math/vector/vec2.hpp"
#include "zore/math/vector/vec4.hpp"

#define IM_VEC2_CLASS_EXTRA                                                     \
        constexpr ImVec2(const zm::vec2& f) : x(f.x), y(f.y) {}                 \
        operator zm::vec2() const { return zm::vec2(x,y); }

#define IM_VEC4_CLASS_EXTRA                                                     \
        constexpr ImVec4(const zm::vec4& f) : x(f.x), y(f.y), z(f.z), w(f.w) {} \
        operator zm::vec4() const { return zm::vec4(x,y,z,w); }

#include <imgui.h>