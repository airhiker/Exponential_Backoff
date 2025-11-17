#include "ExponentialBackoff.h"
#include <iostream>

bool try_connect() {
    static int fail_count = 0;
    if (++fail_count <= 5) {
        std::cout << "Connection failed (attempt " << fail_count << ")\n";
        return false;
    }
    std::cout << "Connected successfully!\n";
    return true;
}

int main() {
    ExponentialBackoff backoff(
        std::chrono::milliseconds(200),   // base
        std::chrono::seconds(30),         // max
        8,                                // max attempts
        true                              // jitter
    );

    for (int attempt = 1; attempt <= 10; ++attempt) {
        if (try_connect()) {
            std::cout << "Success after " << attempt << " attempt(s)\n";
            break;
        }

        if (!backoff.should_retry(attempt)) {
            std::cerr << "Max retries exceeded!\n";
            break;
        }

        auto delay = backoff.get_delay(attempt);
        std::cout << "Retrying in " 
                  << std::chrono::duration_cast<std::chrono::milliseconds>(delay).count()
                  << " ms...\n";

        backoff.wait(attempt);  // sleeps
    }

    return 0;
}