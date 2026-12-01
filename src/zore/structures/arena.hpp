#pragma once

#include <vector>
#include <utility>
#include <algorithm>
#include <cstring>

namespace zore {

	//========================================================================
	//	Arena
	//=========================================================================

	template <typename T, typename S = size_t>
	class arena {
	public:
		struct region {
			S offset;
			S size;
		};

	public:
		arena(S size = 0) {
			if (size > 0) {
				m_data.resize(size);
				m_free_regions.emplace_back(0, size);
			}
		}

		arena(arena&& other) noexcept {
			move(other);
		}

		arena& operator=(arena&& other) noexcept {
			if (this != &other)
				move(other);
			return *this;
		}

		void move(arena& other) {
			m_data = std::move(other.m_data);
			m_free_regions = std::move(other.m_free_regions);
		}

		arena(const arena&) = delete;
		arena& operator=(const arena&) = delete;
		~arena() = default;

		S allocate(S size) {
			for (auto it = m_free_regions.rbegin(); it != m_free_regions.rend(); ++it) {
				region r = *it;
				if (r.size >= size) {
					m_free_regions.erase(std::next(it).base());
					if (r.size > size)
						free(r.offset + size, r.size - size);
					return r.offset;
				}
			}
			return grow(size);
		}

		S reallocate(S old_offset, S old_size, S new_size) {
			if (new_size == old_size)
				return old_offset;
			if (new_size < old_size) {
				free(old_offset + new_size, old_size - new_size);
				return old_offset;
			}

			for (auto it = m_free_regions.begin(); it != m_free_regions.end(); ++it) {
				if (it->offset == old_offset + old_size) {
					if (new_size <= it->size + old_size) {
						S grow = new_size - old_size;
						it->offset += grow;
						it->size -= grow;
						if (it->size == 0)
							m_free_regions.erase(it);
						return old_offset;
					}
					break;
				}
			}

			S new_offset = allocate(new_size);
			std::memcpy(&m_data[new_offset], &m_data[old_offset], old_size * sizeof(T));
			free(old_offset, old_size);
			return new_offset;
		}

		void free(S offset, S size) {
			if (size == 0)
				return;
			S begin = offset;
			S end = offset + size;

			for (auto it = m_free_regions.begin(); it != m_free_regions.end(); ) {
				if (it->offset + it->size == begin) {
					begin = it->offset;
					it = m_free_regions.erase(it);
				}
				else if (it->offset == end) {
					end = it->offset + it->size;
					it = m_free_regions.erase(it);
				}
				else {
					++it;
				}
			}
			m_free_regions.push_back({ begin, end - begin });
		}

		T& operator[](S offset) {
			return m_data[offset];
		}

		const T& operator[](S offset) const {
			return m_data[offset];
		}

		void clear() {
			m_data.clear();
			m_free_regions.clear();
		}

		T* data() {
			return m_data.data();
		}

		const T* data() const {
			return m_data.data();
		}

		S size() const {
			return static_cast<S>(m_data.size());
		}
		
		std::vector<T>& raw_vector() {
			return m_data;
		}

		const std::vector<T>& raw_vector() const {
			return m_data;
		}

		std::vector<region>& free_regions() {
			return m_free_regions;
		}

		const std::vector<region>& free_regions() const {
			return m_free_regions;
		}

	private:
		S grow(S size) {
			S offset = static_cast<S>(m_data.size());
			m_data.resize(offset + size);
			return offset;
		}

	private:
		std::vector<T> m_data;
		std::vector<region> m_free_regions;
	};
}
