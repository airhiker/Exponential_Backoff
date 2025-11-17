// ExponentialBackoff.h
#pragma once
#include <chrono>
#include <random>
#include <thread>
#include <cmath>
#include <algorithm>

class ExponentialBackoff {
public:
    using Clock = std::chrono::steady_clock;
    using Duration = Clock::duration;

    ExponentialBackoff(
        Duration base_delay = std::chrono::milliseconds(100),
        Duration max_delay = std::chrono::minutes(5),
        int max_attempts = 10,
        bool use_jitter = true)
        : base_delay_(base_delay)
        , max_delay_(max_delay)
        , max_attempts_(max_attempts)
        , use_jitter_(use_jitter)
        , rng_(std::random_device{}())
    {}

    // Wait for the current attempt (call before each retry)
    void wait(int attempt) const {
        if (attempt <= 0) return;

        auto delay = calculate_delay(attempt);
        std::this_thread::sleep_for(delay);
    }

    // Get delay without sleeping (useful for async)
    Duration get_delay(int attempt) const {
        return (attempt <= 0) ? Duration::zero() : calculate_delay(attempt);
    }

    bool should_retry(int attempt) const {
        return attempt < max_attempts_;
    }

private:
    Duration calculate_delay(int attempt) const {
        // Exponential: base * 2^(attempt-1)
        double exp_factor = std::pow(2.0, attempt - 1);
        auto delay = std::chrono::duration_cast<Duration>(
            base_delay_ * exp_factor
        );

        // Cap at max_delay
        delay = std::min(delay, max_delay_);

        if (use_jitter_) {
            // Full jitter: random between 0 and delay
            auto jittered = apply_jitter(delay);
            return jittered;
        }

        return delay;
    }

    Duration apply_jitter(Duration delay) const {
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(delay).count();
        if (ms <= 0) return delay;

        std::uniform_int_distribution<long long> dist(0, ms);
        auto jitter_ms = dist(rng_);
        return std::chrono::milliseconds(jitter_ms);
    }

    const Duration base_delay_;
    const Duration max_delay_;
    const int max_attempts_;
    const bool use_jitter_;
    mutable std::mt19937_64 rng_;
};