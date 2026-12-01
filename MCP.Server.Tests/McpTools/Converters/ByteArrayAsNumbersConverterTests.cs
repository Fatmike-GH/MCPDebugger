using System.Text.Json;
using MCP.Server.McpTools.Converters;

namespace MCP.Server.Tests.McpTools.Converters
{
  /// <summary>Byte arrays written as JSON arrays of numbers; reading them back is refused.</summary>
  public class ByteArrayAsNumbersConverterTests
  {
    /// <summary>Serializer settings with the converter under test as the only converter.</summary>
    private JsonSerializerOptions _options;

    /// <summary>Creates the serializer settings for a test.</summary>
    [SetUp]
    public void CreateOptions()
    {
      _options = new JsonSerializerOptions();
      _options.Converters.Add(new ByteArrayAsNumbersConverter());
    }

    [Test]
    public void Write_Bytes_WritesArrayOfNumbersOnOneLine()
    {
      // Arrange
      byte[] bytes = { 1, 2, 255 };

      // Act
      string json = JsonSerializer.Serialize(bytes, _options);

      // Assert
      Assert.That(json, Is.EqualTo("[1,2,255]"));
    }

    [Test]
    public void Write_EmptyArray_WritesEmptyArray()
    {
      // Act
      string json = JsonSerializer.Serialize(Array.Empty<byte>(), _options);

      // Assert
      Assert.That(json, Is.EqualTo("[]"));
    }

    [Test]
    public void Write_Null_WritesNull()
    {
      // Act
      string json = JsonSerializer.Serialize<byte[]>(null, _options);

      // Assert
      Assert.That(json, Is.EqualTo("null"));
    }

    [Test]
    public void Read_ArrayOfNumbers_ThrowsNotSupportedException()
    {
      // Act
      NotSupportedException caught = Assert.Throws<NotSupportedException>(
        () => JsonSerializer.Deserialize<byte[]>("[0,7,255]", _options));

      // Assert: the serializer appends the member type and path to the converter's text
      Assert.That(caught.Message,
                  Does.StartWith("ByteArrayAsNumbersConverter only writes byte arrays; reading them is not supported."));
    }

    [Test]
    public void Read_Null_ReturnsNullWithoutCallingTheConverter()
    {
      // Act: the serializer handles a JSON null itself because the converter does not take over null handling
      byte[] bytes = JsonSerializer.Deserialize<byte[]>("null", _options);

      // Assert
      Assert.That(bytes, Is.Null);
    }
  }
}
