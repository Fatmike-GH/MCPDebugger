using System.Text;
using System.Text.Json;
using System.Text.Json.Serialization;
using MCP.Server.McpTools.Results;

namespace MCP.Server.McpTools.Converters
{
  public class IntPtrConverter : JsonConverter<IntPtr>
  {
    /// <summary>
    /// Reads an address: a whole number from 0 to the largest address of the build's bitness.
    /// </summary>
    /// <exception cref="JsonException">The number is negative, fractional or larger than an address can be.</exception>
    public override IntPtr Read(ref Utf8JsonReader reader, Type typeToConvert, JsonSerializerOptions options)
    {
      if (!reader.TryGetUInt64(out ulong value) || value > nuint.MaxValue)
      {
        string number = reader.HasValueSequence
          ? Encoding.UTF8.GetString(reader.ValueSequence)
          : Encoding.UTF8.GetString(reader.ValueSpan);
        throw new JsonException($"The number {number} is not a valid address: it must be a whole number from 0 to {nuint.MaxValue}.");
      }

      return (nint)(nuint)value;
    }

    /// <summary>Writes an address as its unsigned number.</summary>
    public override void Write(Utf8JsonWriter writer, IntPtr value, JsonSerializerOptions options)
    {
      writer.WriteNumberValue(AddressValue.ToUnsigned(value));
    }
  }
}
