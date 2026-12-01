using System.Text.Json;
using MCP.Server.McpTools.Converters;
using MCP.Server.Tests.TestHelpers;

namespace MCP.Server.Tests.McpTools.Converters
{
  /// <summary>
  /// Addresses as JSON numbers, in both directions: always the unsigned value, also for an address at or above
  /// 2 GB in a 32-bit build; a number that cannot be an address is rejected.
  /// </summary>
  public class IntPtrConverterTests
  {
    /// <summary>Serializer settings with the converter under test as the only converter.</summary>
    private JsonSerializerOptions _options;

    /// <summary>Creates the serializer settings for a test.</summary>
    [SetUp]
    public void CreateOptions()
    {
      _options = new JsonSerializerOptions();
      _options.Converters.Add(new IntPtrConverter());
    }

    [Test]
    public void Write_Value_WritesItAsNumber()
    {
      // Act
      string json = JsonSerializer.Serialize(new IntPtr(42), _options);

      // Assert
      Assert.That(json, Is.EqualTo("42"));
    }

    [Test]
    public void Write_AddressAtOrAbove2GB_WritesItUnsigned()
    {
      // Act
      string json = JsonSerializer.Serialize(TestAddresses.High, _options);

      // Assert
      Assert.That(json, Is.EqualTo("2147483648"));
    }

    [Test]
    public void Read_Number_ReturnsItsValue()
    {
      // Act
      IntPtr value = JsonSerializer.Deserialize<IntPtr>("42", _options);

      // Assert
      Assert.That(value, Is.EqualTo(new IntPtr(42)));
    }

    [Test]
    public void Read_AddressAtOrAbove2GB_ReturnsItsBits()
    {
      // Act
      IntPtr value = JsonSerializer.Deserialize<IntPtr>("2147483648", _options);

      // Assert
      Assert.That(value, Is.EqualTo(TestAddresses.High));
    }

    [TestCase("-1")]
    [TestCase("1.5")]
#if !X64
    [TestCase("4294967296")]
#endif
    public void Read_NumberThatIsNoAddress_ThrowsJsonException(string json)
    {
      // Act
      JsonException caught = Assert.Throws<JsonException>(() => JsonSerializer.Deserialize<IntPtr>(json, _options));

      // Assert
      Assert.That(caught.Message, Does.Contain($"The number {json} is not a valid address"));
    }
  }
}
