#include <Windows.h>
#include "DebuggeeWindowStartupInfo.h"

namespace MCP::Native::Debugger
{
  STARTUPINFOA CreateDebuggeeStartupInfo(DebuggeeWindow window)
  {
    STARTUPINFOA startInfo = {};
    startInfo.cb = sizeof(STARTUPINFOA);

    if (window == DebuggeeWindow::MinimizedWithoutFocus)
    {
      // The console host takes the show mode of a new console window from the startup information. "Minimized
      // without activation" keeps the keyboard focus where it is; the plain "minimized" modes would activate
      // the new window or the next one in the z-order.
      startInfo.dwFlags = STARTF_USESHOWWINDOW;
      startInfo.wShowWindow = SW_SHOWMINNOACTIVE;
    }

    return startInfo;
  }
}
