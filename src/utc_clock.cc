#include "utc_clock/utc_clock.hh"

#include <ctime>

namespace utc_clock {

// UTC has no DST, so gmtime_r/timegm are exact and the result does not depend on the device time zone.
void format_utc(std::int64_t millis, char *out, std::size_t out_size) {
    time_t seconds = static_cast<time_t>(millis / 1000);
    struct tm utc{};
    gmtime_r(&seconds, &utc);
    strftime(out, out_size, "%H:%M UTC", &utc);
}

std::int64_t next_utc_alarm(int hour, int minute, std::int64_t now_millis) {
    time_t now = static_cast<time_t>(now_millis / 1000);
    struct tm alarm{};
    gmtime_r(&now, &alarm);
    alarm.tm_hour = hour;
    alarm.tm_min = minute;
    alarm.tm_sec = 0;

    time_t alarm_seconds = timegm(&alarm);
    if (alarm_seconds <= now) {
        // timegm() normalizes tm_mday overflow (month/year rollover).
        alarm.tm_mday += 1;
        alarm_seconds = timegm(&alarm);
    }
    return static_cast<std::int64_t>(alarm_seconds) * 1000;
}

}  // namespace utc_clock
