#pragma once
#include <windows.h>
#include "DebuggeeWindow.h"

namespace MCP::Native::Debugger
{
  /// <summary>
  /// Creates the startup information that launches a debuggee with its console window shown as requested.
  /// </summary>
  /// <param name="window">How the debuggee's console window is shown.</param>
  /// <returns>
  /// Startup information with only the size set for Normal, so Windows applies its defaults; with the show
  /// window flag and minimized-without-activation for MinimizedWithoutFocus.
  /// </returns>
  [[nodiscard]] STARTUPINFOA CreateDebuggeeStartupInfo(DebuggeeWindow window);
}
