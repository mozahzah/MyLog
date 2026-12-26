// SPDX-License-Identifier: GPL-2.0-only
// Copyright © mozahzah. All rights reserved.
// Author: mozahzah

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