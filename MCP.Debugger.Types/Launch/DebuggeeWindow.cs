namespace MCP.Debugger.Types.Launch
{
  /// <summary>How the console window of a debuggee is shown when the debugger launches it.</summary>
  public enum DebuggeeWindow
  {
    /// <summary>As Windows shows a new console window by default: normal size, activated.</summary>
    Normal = 0,

    /// <summary>
    /// Minimized and not activated: the window that has the keyboard focus keeps it. Meant for unattended runs
    /// such as automated tests, which must not take the focus from the person working on the machine.
    /// </summary>
    MinimizedWithoutFocus = 1
  }
}
