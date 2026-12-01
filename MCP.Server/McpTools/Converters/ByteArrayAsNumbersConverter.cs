using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;

namespace MCP.Server.McpTools.Converters
{
  /// <summary>
  /// Writes a byte array as a JSON array of numbers on one line (<c>[77,90]</c>) instead of the serializer's
  /// Base64 string. Write only: the server formats memory content with it and never reads such JSON back.
  /// </summary>
  public class ByteArrayAsNumbersConverter : JsonConverter<byte[]>
  {
    /// <summary>Not supported: the converter only writes byte arrays.</summary>
    /// <param name="reader">Not read.</param>
    /// <param name="typeToConvert">Not used.</param>
    /// <param name="options">Not used.</param>
    /// <returns>Never returns.</returns>
    /// <exception cref="NotSupportedException">Always.</exception>
    public override byte[] Read(ref Utf8JsonReader reader, Type typeToConvert, JsonSerializerOptions options)
    {
      throw new NotSupportedException(
        $"{nameof(ByteArrayAsNumbersConverter)} only writes byte arrays; reading them is not supported.");
    }

    /// <inheritdoc/>
    public override void Write(Utf8JsonWriter writer, byte[] value, JsonSerializerOptions options)
    {
      if (value == null)
      {
        writer.WriteNullValue();
        return;
      }

      // Use CompactWriter to write array in a single row
      using var buffer = new MemoryStream();
      using (var compactWriter = new Utf8JsonWriter(buffer, new JsonWriterOptions { Indented = false }))
      {
        compactWriter.WriteStartArray();
        foreach (var b in value)
          compactWriter.WriteNumberValue(b);
        compactWriter.WriteEndArray();
      }

      writer.WriteRawValue(Encoding.UTF8.GetString(buffer.ToArray()));
    }
  }
}
