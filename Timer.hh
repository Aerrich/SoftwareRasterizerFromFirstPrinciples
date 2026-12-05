//
// Created by erikz on 27.11.2026.
//

#pragma once
#include <chrono>
namespace SR
{
    class Timer {

    public:
        void start();
        void stop();
        void reset();

        double elapsedMilliseconds() const;
        double elapsedSeconds() const;

    private:
        using Clock = std::chrono::steady_clock;

        Clock::time_point startTime;
        Clock::time_point endTime;

    };
}