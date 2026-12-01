using MCP.Debugger.Types.Launch;

namespace MCP.Server
{
  /// <summary>Reads the settings the server process is started with from its command-line arguments.</summary>
  /// <remarks>
  /// Writes nothing and throws for no argument: the standard output is the protocol channel, and a client may
  /// pass arguments the server does not know. Those are ignored.
  /// </remarks>
  public static class CommandLine
  {
    /// <summary>
    /// The argument that makes every debuggee start with its console window minimized and without taking the
    /// keyboard focus - for unattended runs such as automated tests.
    /// </summary>
    public const string MinimizeDebuggeeArgument = "--minimize-debuggee";

    /// <summary>Tells how the console window of a launched debuggee is shown.</summary>
    /// <param name="args">The command-line arguments of the server process.</param>
    /// <returns>
    /// <see cref="DebuggeeWindow.MinimizedWithoutFocus"/> when one argument is exactly
    /// <see cref="MinimizeDebuggeeArgument"/> (case-sensitive), otherwise <see cref="DebuggeeWindow.Normal"/>.
    /// </returns>
    /// <exception cref="ArgumentNullException"><paramref name="args"/> is null.</exception>
    public static DebuggeeWindow ReadDebuggeeWindow(IReadOnlyList<string> args)
    {
      ArgumentNullException.ThrowIfNull(args);

      bool minimize = args.Any(argument => string.Equals(argument, MinimizeDebuggeeArgument, StringComparison.Ordinal));
      return minimize ? DebuggeeWindow.MinimizedWithoutFocus : DebuggeeWindow.Normal;
    }
  }
}
