using System.Runtime.InteropServices;
using System.Text;

namespace MCP.Debugger.IntegrationTests.TestHelpers
{
  /// <summary>Finds the console window of a debuggee and reads how it is shown.</summary>
  /// <remarks>
  /// Windows reports a console window as belonging to the process that uses the console, not to the console
  /// host, so it can be found by the debuggee's process id. Other windows of the same process (a message box,
  /// hidden helper windows) are told apart by the window class.
  /// </remarks>
  public static class ConsoleWindow
  {
    /// <summary>Window class of the console windows of the Windows console host.</summary>
    private const string ConsoleWindowClassName = "ConsoleWindowClass";

    /// <summary>Length of the buffer a window class name is read into; longer names cannot match.</summary>
    private const int ClassNameBufferLength = 64;

    /// <summary>Called by <c>EnumWindows</c> for every top-level window.</summary>
    /// <param name="window">Handle of the window.</param>
    /// <param name="parameter">Value passed to <c>EnumWindows</c>; unused.</param>
    /// <returns>True to go on with the next window.</returns>
    private delegate bool EnumWindowsProc(IntPtr window, IntPtr parameter);

    /// <summary>Finds the console window of a process.</summary>
    /// <param name="processId">Id of the process that uses the console.</param>
    /// <returns>The window handle; <see cref="IntPtr.Zero"/> when the process has no console window.</returns>
    public static IntPtr Find(int processId)
    {
      IntPtr found = IntPtr.Zero;
      EnumWindows((window, parameter) =>
      {
        if (IsConsoleWindowOf(window, processId))
        {
          found = window;
          return false;
        }

        return true;
      }, IntPtr.Zero);
      return found;
    }

    /// <summary>Tells whether a window is minimized.</summary>
    /// <param name="window">Handle of the window.</param>
    /// <returns>True when the window is minimized.</returns>
    public static bool IsMinimized(IntPtr window)
    {
      return IsIconic(window);
    }

    /// <summary>Tells whether a window is the one that receives the keyboard input of the user.</summary>
    /// <param name="window">Handle of the window.</param>
    /// <returns>True when the window is the foreground window.</returns>
    public static bool IsForeground(IntPtr window)
    {
      return GetForegroundWindow() == window;
    }

    /// <summary>Tells whether a window is a console window used by the given process.</summary>
    /// <param name="window">Handle of the window.</param>
    /// <param name="processId">Id of the process.</param>
    /// <returns>True for the console window of the process.</returns>
    private static bool IsConsoleWindowOf(IntPtr window, int processId)
    {
      GetWindowThreadProcessId(window, out uint windowProcessId);
      if (windowProcessId != (uint)processId)
      {
        return false;
      }

      var className = new StringBuilder(ClassNameBufferLength);
      GetClassName(window, className, className.Capacity);
      return string.Equals(className.ToString(), ConsoleWindowClassName, StringComparison.Ordinal);
    }

    /// <summary>Calls the callback for every top-level window until it returns false.</summary>
    [DllImport("user32.dll")]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool EnumWindows(EnumWindowsProc callback, IntPtr parameter);

    /// <summary>Reads the id of the process a window belongs to.</summary>
    [DllImport("user32.dll")]
    private static extern uint GetWindowThreadProcessId(IntPtr window, out uint processId);

    /// <summary>Reads the class name of a window.</summary>
    [DllImport("user32.dll", EntryPoint = "GetClassNameW", CharSet = CharSet.Unicode)]
    private static extern int GetClassName(IntPtr window, StringBuilder className, int maxCount);

    /// <summary>Tells whether a window is minimized.</summary>
    [DllImport("user32.dll")]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool IsIconic(IntPtr window);

    /// <summary>Returns the window that receives the keyboard input of the user.</summary>
    [DllImport("user32.dll")]
    private static extern IntPtr GetForegroundWindow();
  }
}
