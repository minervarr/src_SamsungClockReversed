// The only portable logic of the reconstructed clock: UTC formatting and the next alarm instant.
#pragma once

#include <cstddef>
#include <cstdint>

namespace utc_clock {

// Writes "HH:mm UTC" for the instant (milliseconds since the Unix epoch).
void format_utc(std::int64_t millis, char *out, std::size_t out_size);

// The next instant, strictly after now_millis, at hour:minute UTC (milliseconds since the Unix epoch).
std::int64_t next_utc_alarm(int hour, int minute, std::int64_t now_millis);

}  // namespace utc_clock
