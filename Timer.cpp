//
// Created by erikz on 27.11.2026.
//

#include "Timer.hh"

namespace SR
{
    void Timer::start() {
        startTime = Clock::now();
    }

    void Timer::stop() {
        endTime = Clock::now();
    }

    void Timer::reset() {
        startTime = Clock::time_point{};
        endTime = Clock::time_point{};
    }

    double Timer::elapsedMilliseconds() const {
        return std::chrono::duration<double, std::milli>(
            endTime - startTime
        ).count();
    }

    double Timer::elapsedSeconds() const {
        return std::chrono::duration<double>(
            endTime - startTime
        ).count();
    }
}