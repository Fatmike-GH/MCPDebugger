namespace MCP.Server.McpTools.Results
{
  /// <summary>
  /// Turns an address of the debuggee into the number the tools report. Every address leaves the server through
  /// this class.
  /// </summary>
  /// <remarks>
  /// An address is unsigned. A pointer-sized value must not be widened as a signed number: in a 32-bit build an
  /// address at or above 2 GB is a negative <see cref="nint"/>, and <c>ToInt64()</c> or a cast to <c>ulong</c>
  /// would report it with the upper 32 bits set.
  /// Threading: pure functions without state; callable from any thread.
  /// </remarks>
  public static class AddressValue
  {
    /// <summary>Returns the unsigned value of an address, zero-extended to 64 bits.</summary>
    /// <param name="address">The address as a pointer of the build's bitness.</param>
    /// <returns>The address as a number: 0 to 4294967295 in a 32-bit build, the full value in a 64-bit build.</returns>
    public static ulong ToUnsigned(nint address)
    {
      return (ulong)(nuint)address;
    }
  }
}
