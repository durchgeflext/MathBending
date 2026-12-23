#pragma once

#define DO_NOT_OPTIMIZE(value) asm volatile ("" : : "r,m"(value) : "memory")

#if PROFILE
#define SLEEP(value)
#else
#define SLEEP(value)     std::cout << "Sleeping..." << std::endl; \
    std::this_thread::sleep_for(std::chrono::seconds(value))
#endif

using Clock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<Clock>;
using Nanoseconds = std::chrono::nanoseconds;
#define NOW Clock::now()

static inline Nanoseconds nsCount(const TimePoint& start, const TimePoint& end) {
    return end - start;
}

static inline std::string toHumanReadable(const Nanoseconds value) {
    double elapsed;
    std::string suffix;
    if (std::chrono::duration_cast<std::chrono::seconds>(value).count() > 0) {
        elapsed = static_cast<double>(std::chrono::duration_cast<std::chrono::milliseconds>(value).count()) / 1'000;
        suffix = "s";
    } else if(std::chrono::duration_cast<std::chrono::milliseconds>(value).count() > 0) {
        elapsed = static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(value).count()) / 1'000;
        suffix = "ms";
    } else if (std::chrono::duration_cast<std::chrono::microseconds>(value).count() > 0) {
        elapsed = static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(value).count()) / 1'000;
        suffix = "µs";
    } else {
        elapsed = static_cast<double>(value.count());
        suffix = "ns";
    }
    std::ostringstream o;
    o << std::fixed << std::setprecision(3) << elapsed << " " << suffix;
    return o.str();
}
