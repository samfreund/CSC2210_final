#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace annex_b {

struct Nal {
	std::size_t begin; // offset of NAL header byte in the stream buffer
	std::size_t end;   // offset one past the last payload byte
};

// Appends offsets of complete NALs and returns the number of bytes the caller
// can erase after using them. Retains any partial NAL for the next read.
std::size_t extractNals(const std::vector<std::uint8_t> &buf, std::vector<Nal> &nals);

} // namespace annex_b
