#include "annex_b.h"

#include <optional>

namespace annex_b {

std::size_t extractNals(const std::vector<std::uint8_t> &buf, std::vector<Nal> &nals) {
	std::size_t i = 0;
	std::optional<std::size_t> nalStart;
	while (i + 2 < buf.size()) {
		if (buf[i] == 0 && buf[i + 1] == 0 && buf[i + 2] == 1) {
			std::size_t prefix = (i > 0 && buf[i - 1] == 0) ? i - 1 : i;
			if (nalStart)
				nals.push_back({*nalStart, prefix});
			nalStart = i + 3;
			i += 3;
		} else {
			++i;
		}
	}
	if (!nalStart) {
		// Keep up to three trailing zeroes: they may be the start of a
		// four-byte prefix split across two pipe reads.
		std::size_t zeros = 0;
		while (zeros < buf.size() && zeros < 3 && buf[buf.size() - 1 - zeros] == 0)
			++zeros;
		return buf.size() - zeros;
	}
	return *nalStart >= 4 ? *nalStart - 4 : 0;
}

} // namespace annex_b
