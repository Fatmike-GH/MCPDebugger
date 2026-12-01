using MCP.Debugger.Types.Launch;

namespace MCP.Server.Tests
{
  /// <summary>How the command-line arguments of the server process decide the window mode of the debuggees.</summary>
  public class CommandLineTests
  {
    [Test]
    public void ReadDebuggeeWindow_NoArguments_ReturnsNormal()
    {
      // Act
      DebuggeeWindow window = CommandLine.ReadDebuggeeWindow(Array.Empty<string>());

      // Assert
      Assert.That(window, Is.EqualTo(DebuggeeWindow.Normal));
    }

    [Test]
    public void ReadDebuggeeWindow_MinimizeArgument_ReturnsMinimizedWithoutFocus()
    {
      // Act
      DebuggeeWindow window = CommandLine.ReadDebuggeeWindow(new[] { "--minimize-debuggee" });

      // Assert
      Assert.That(window, Is.EqualTo(DebuggeeWindow.MinimizedWithoutFocus));
    }

    [Test]
    public void ReadDebuggeeWindow_MinimizeArgumentAmongUnknownArguments_ReturnsMinimizedWithoutFocus()
    {
      // Act
      DebuggeeWindow window = CommandLine.ReadDebuggeeWindow(new[] { "--unknown", "--minimize-debuggee", "value" });

      // Assert
      Assert.That(window, Is.EqualTo(DebuggeeWindow.MinimizedWithoutFocus));
    }

    [TestCase("--unknown")]
    [TestCase("--MINIMIZE-DEBUGGEE")]
    [TestCase("--minimize-debuggee=true")]
    [TestCase("minimize-debuggee")]
    public void ReadDebuggeeWindow_OnlyOtherArguments_ReturnsNormal(string argument)
    {
      // Act
      DebuggeeWindow window = CommandLine.ReadDebuggeeWindow(new[] { argument });

      // Assert
      Assert.That(window, Is.EqualTo(DebuggeeWindow.Normal));
    }

    [Test]
    public void ReadDebuggeeWindow_Null_Throws()
    {
      // Act + Assert
      Assert.Throws<ArgumentNullException>(() => CommandLine.ReadDebuggeeWindow(null));
    }
  }
}
