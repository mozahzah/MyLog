<div align="center">

# MyLog

</div>

MyLog is a lightweight, header-only logging utility for C++20 applications.

## Included Utilities

- **Logging Macros (`MyLog_INFO`, `MyLog_SUCCESS`, `MyLog_WARNING`, `MyLog_ERROR`):**  
  Color-coded `printf`-style console logging with automatic caller function names (`std::source_location`).

- **Result Handling (`MyResult`):**  
  Structured return type with `MyResult::Type` status codes, optional messages, and automatic `std::source_location` logging (`ENABLE_MYLOG_RESULT_LOGGING`, enabled by default).

### Options
```cpp
// Suppress result logging before including MyLog.h (defaults to true)
#define ENABLE_MYLOG_RESULT_LOGGING false
#include "MyLog.h"
```

> [!NOTE]
> **Automatic Boolean Evaluation (`MyResult`):** Using a `MyResult` in a boolean context (e.g., `if (DoWork())`) automatically logs and responds based on its `MyResult::Type`:
> - **`Success` (`1`):** Logs success and evaluates to `true`.
> - **Non-fatal (`> 1` — `InvalidArgument`, `Unimplemented`):** Logs a warning and evaluates to `false`.
> - **Fatal (`<= 0` — `Fail`, `OutOfMemory`, `NotSupported`, `Unknown`):** Logs an error and calls `abort()`.

## Prerequisites

- A **C++20** compatible compiler
- **CMake 3.20** or higher

## Getting Started

Launch your preferred terminal, navigate to an empty working directory, and clone MyLog:
```sh
git clone https://github.com/mozahzah/MyLog.git
cd MyLog
```

MyLog uses CMake as its build system. To build the included examples:

1. **Generate Build Files:**
   ```sh
   cmake -S . -B ./build
   ```

2. **Build:**
   ```sh
   cmake --build ./build
   ```

3. **Run the Example:**
   Run the compiled example executable from your `./build` output directory.

## Integrating MyLog

To integrate MyLog into your application:

1. **Include MyLog in Your Project:**
   Copy the MyLog directory into your application's project directory, or if your application uses Git, simply run:
   ```sh
   git submodule add https://github.com/mozahzah/MyLog.git ThirdParty/MyLog
   ```

2. **Update `CMakeLists.txt`:**
   In your application's `CMakeLists.txt`, include MyLog by adding:
   ```cmake
   add_subdirectory(<path_to_MyLog>)
   # Example: add_subdirectory(ThirdParty/MyLog)
   target_link_libraries(<your-target> PUBLIC MyLog)
   ```

3. **Build MyLog:**
   No separate build is needed—MyLog is a header-only `INTERFACE` library that integrates directly into your project during the build process.

4. **Verify Integration:**
   Include `MyLog.h` in your application and verify the integration.

## Code Example

You can view the full example code in the [Examples](./Examples) directory.

```cpp
#include "MyLog.h"

MyResult DoWork(bool bShouldSucceed)
{
    if (!bShouldSucceed)
    {
        return MyResult(MyResult::Type::InvalidArgument, "Invalid input passed to DoWork.");
    }
    return MyResult(MyResult::Type::Success, "Work completed.");
}

int main()
{
    MyLog_INFO("Application started (v%d)", 1);
    MyLog_SUCCESS("Initialization complete.");
    MyLog_WARNING("Example warning message.");
    MyLog_ERROR("Example error message.");

    // Automatically logs the result status on boolean evaluation
    if (DoWork(true))
    {
        MyLog_INFO("DoWork returned success.");
    }

    return 0;
}
```

## Contribution

Contributors are welcome to this open-source project. Any feedback or assistance, whether in coding, packaging, documentation, design, or testing, is greatly appreciated.

## License

This work is licensed under the [SPDX-License-Identifier: GPL-2.0-only](./LICENSE).