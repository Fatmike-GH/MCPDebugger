using MCP.Server.McpTools.Results;
using MCP.Server.Tests.TestHelpers;

namespace MCP.Server.Tests.McpTools.Results
{
  /// <summary>An address of the debuggee as the number the tools report.</summary>
  public class AddressValueTests
  {
    [Test]
    public void ToUnsigned_AddressBelow2GB_ReturnsItsValue()
    {
      // Act
      ulong value = AddressValue.ToUnsigned(TestAddresses.Sample);

      // Assert
      Assert.That(value, Is.EqualTo((ulong)TestAddresses.Sample));
    }

    [Test]
    public void ToUnsigned_AddressAtOrAbove2GB_ReturnsItWithoutSignExtension()
    {
      // Act
      ulong value = AddressValue.ToUnsigned(TestAddresses.High);

      // Assert
      Assert.That(value, Is.EqualTo(TestAddresses.HighValue));
    }

    [Test]
    public void ToUnsigned_AllBitsSet_ReturnsTheLargestAddressOfThisBitness()
    {
      // Act
      ulong value = AddressValue.ToUnsigned(-1);

      // Assert
#if X64
      Assert.That(value, Is.EqualTo(ulong.MaxValue));
#else
      Assert.That(value, Is.EqualTo((ulong)uint.MaxValue));
#endif
    }
  }
}
