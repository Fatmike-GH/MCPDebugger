#include <Windows.h>
#include "Native/Debugger/DebuggeeWindowStartupInfo.h"
#include <gtest/gtest.h>

namespace MCP::Native::Tests::Debugger
{
  using MCP::Native::Debugger::CreateDebuggeeStartupInfo;
  using MCP::Native::Debugger::DebuggeeWindow;

  TEST(DebuggeeWindowStartupInfoTests, NormalSetsOnlyTheSizeSoWindowsShowsTheConsoleAsByDefault)
  {
    // Act
    STARTUPINFOA startInfo = CreateDebuggeeStartupInfo(DebuggeeWindow::Normal);

    // Assert
    EXPECT_EQ(sizeof(STARTUPINFOA), startInfo.cb);
    EXPECT_EQ(0u, startInfo.dwFlags);
    EXPECT_EQ(0, startInfo.wShowWindow);
  }

  TEST(DebuggeeWindowStartupInfoTests, MinimizedWithoutFocusShowsTheConsoleMinimizedWithoutActivatingIt)
  {
    // Act
    STARTUPINFOA startInfo = CreateDebuggeeStartupInfo(DebuggeeWindow::MinimizedWithoutFocus);

    // Assert
    EXPECT_EQ(sizeof(STARTUPINFOA), startInfo.cb);
    EXPECT_EQ(static_cast<DWORD>(STARTF_USESHOWWINDOW), startInfo.dwFlags);
    EXPECT_EQ(SW_SHOWMINNOACTIVE, startInfo.wShowWindow);
  }
}
