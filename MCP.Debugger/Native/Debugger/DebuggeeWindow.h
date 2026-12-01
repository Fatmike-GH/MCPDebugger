#pragma once

namespace MCP::Native::Debugger
{
  /// <summary>How the console window of a launched debuggee is shown.</summary>
  enum class DebuggeeWindow
  {
    /// <summary>As Windows shows a new console window by default: normal size, activated.</summary>
    Normal,

    /// <summary>
    /// Minimized and not activated: the window that has the keyboard focus keeps it. Meant for unattended
    /// runs such as automated tests, which must not take the focus from the person working on the machine.
    /// </summary>
    MinimizedWithoutFocus
  };
}
