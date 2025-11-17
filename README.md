# ExponentialBackoff

A C++ header-only library implementing exponential backoff with optional jitter for retry mechanisms.

## Overview

The `ExponentialBackoff` class provides a robust retry mechanism with exponential delay increase between attempts. This is particularly useful for handling transient failures in network operations, API calls, database connections, and other potentially unreliable operations.

## Features

- **Exponential Delay**: Base delay multiplied by 2^(attempt-1)
- **Maximum Delay Cap**: Configurable maximum delay to prevent excessively long waits
- **Jitter Support**: Optional randomization to prevent thundering herd problems
- **Flexible Configuration**: Customizable base delay, max delay, and max attempts
- **Header-Only**: Easy to integrate, no separate compilation required
- **Thread-Safe**: Uses thread-local random number generation

## Usage

### Basic Example

```cpp
#include "ExponentialBackoff.h"
#include <iostream>

bool try_operation() {
    // Your potentially failing operation here
    // Return true on success, false on failure
    return false; // Simulate failure
}

int main() {
    ExponentialBackoff backoff(
        std::chrono::milliseconds(100),   // base delay: 100ms
        std::chrono::seconds(30),         // max delay: 30s
        5,                                // max attempts: 5
        true                              // enable jitter
    );

    for (int attempt = 1; attempt <= 5; ++attempt) {
        if (try_operation()) {
            std::cout << "Success!\n";
            break;
        }

        if (!backoff.should_retry(attempt)) {
            std::cerr << "Max retries exceeded!\n";
            break;
        }

        std::cout << "Attempt " << attempt << " failed, retrying...\n";
        backoff.wait(attempt);  // Sleep with exponential backoff
    }

    return 0;
}
```

### Constructor Parameters

```cpp
ExponentialBackoff(
    Duration base_delay = std::chrono::milliseconds(100),  // Initial delay
    Duration max_delay = std::chrono::minutes(5),          // Maximum delay cap
    int max_attempts = 10,                                 // Maximum retry attempts
    bool use_jitter = true                                 // Enable/disable jitter
)
```

### API Methods

- **`wait(int attempt)`**: Sleep for the calculated delay for the given attempt number
- **`get_delay(int attempt)`**: Get the delay duration without sleeping (useful for async operations)
- **`should_retry(int attempt)`**: Check if more retries are allowed based on max attempts

## Delay Calculation

The delay for each attempt is calculated as:

1. **Base Calculation**: `base_delay * 2^(attempt-1)`
2. **Cap Application**: `min(calculated_delay, max_delay)`
3. **Jitter (if enabled)**: Random value between 0 and the capped delay

### Example Delay Progression

With `base_delay = 100ms`, `max_delay = 30s`, and jitter enabled:

| Attempt | Base Delay | With Jitter Range |
|---------|------------|-------------------|
| 1       | 100ms      | 0-100ms          |
| 2       | 200ms      | 0-200ms          |
| 3       | 400ms      | 0-400ms          |
| 4       | 800ms      | 0-800ms          |
| 5       | 1.6s       | 0-1.6s           |
| 10      | 51.2s      | 0-30s (capped)   |

## Building with Bazel

This project uses modern Bazel with Bzlmod for dependency management (no WORKSPACE file required).

### Prerequisites

- Bazel 6.0+ with Bzlmod support (tested with version 8.4.2)
- C++17 compatible compiler
- pthread library

### Build Commands

```bash
# Build all targets
bazel build //...

# Build the main example
bazel build //:main

# Run the example
bazel run //:main

# Build just the library (header validation)
bazel build //:exponential_backoff
```

### Build Configuration

The project uses Bzlmod (MODULE.bazel) and defines two Bazel targets:

- **`exponential_backoff`**: Header-only library target
- **`main`**: Example application demonstrating usage

## Integration

Since this is a header-only library, you can easily integrate it into your project by:

1. **Copy the header**: Include `ExponentialBackoff.h` in your project
2. **Add Bazel dependency** (if using Bazel with Bzlmod):

   ```python
   cc_binary(
       name = "your_app",
       srcs = ["your_app.cpp"],
       deps = ["@exponential_backoff//:exponential_backoff"],
   )
   ```

   Or if including as a local dependency:

   ```python
   cc_binary(
       name = "your_app",  
       srcs = ["your_app.cpp"],
       deps = ["//path/to/exponential_backoff:exponential_backoff"],
   )
   ```

## Use Cases

- **Network Requests**: Retry failed HTTP/TCP connections
- **Database Operations**: Handle temporary database unavailability
- **Microservices**: Resilient inter-service communication
- **File Operations**: Retry file locks or temporary access issues
- **Rate Limiting**: Respect API rate limits with increasing delays

## Thread Safety

The `ExponentialBackoff` class is thread-safe for read operations. Each instance maintains its own random number generator state. For concurrent usage, either:

1. Create separate instances per thread, or
2. Use appropriate synchronization when sharing instances

## Requirements

- C++17 or later
- Standard library with `<chrono>`, `<random>`, `<thread>` support
- pthread library for threading support

## License

This project is available for use under standard open-source practices. Please respect any existing copyright notices.