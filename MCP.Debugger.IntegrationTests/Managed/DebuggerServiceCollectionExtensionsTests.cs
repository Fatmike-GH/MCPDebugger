using MCP.Debugger.Types.Launch;
using Microsoft.Extensions.DependencyInjection;

namespace MCP.Debugger.IntegrationTests.Managed
{
  /// <summary>
  /// The registration of the debugger service. Nothing is resolved from the container, so no debugger is created
  /// and no debuggee is started.
  /// </summary>
  public class DebuggerServiceCollectionExtensionsTests
  {
    [Test]
    public void AddDebuggerService_UndefinedDebuggeeWindow_ThrowsAtRegistration()
    {
      // Arrange
      var serviceCollection = new ServiceCollection();
      var undefinedWindow = (DebuggeeWindow)99;

      // Act
      var exception = Assert.Throws<ArgumentOutOfRangeException>(
        () => serviceCollection.AddDebuggerService(undefinedWindow));

      // Assert
      Assert.That(exception.ParamName, Is.EqualTo("window"));
      Assert.That(serviceCollection, Is.Empty);
    }
  }
}
