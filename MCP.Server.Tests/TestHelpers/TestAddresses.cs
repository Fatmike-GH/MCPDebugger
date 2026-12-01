namespace MCP.Server.Tests.TestHelpers
{
  /// <summary>An address of the debuggee for tests, with the text the tools report it as.</summary>
  internal static class TestAddresses
  {
    /// <summary>
    /// An address below 2 GB: a pointer of either bitness holds it without a sign, so its numeric value is the
    /// same in both builds.
    /// </summary>
    public const int Sample = 0x400000;

    /// <summary>
    /// The address 0x80000000 (2 GB) as a pointer of the build's bitness. A 32-bit build holds it as a negative
    /// number, so a signed widening would report it with the upper 32 bits set.
    /// </summary>
    public static readonly nint High = unchecked((nint)(nuint)0x80000000u);

    /// <summary>The number the tools report for <see cref="High"/> in either build.</summary>
    public const ulong HighValue = 0x80000000;

#if X64
    /// <summary><see cref="Sample"/> as a 64-bit build writes an address: 16 hex digits.</summary>
    public const string SampleFormatted = "0x0000000000400000";

    /// <summary><see cref="High"/> as a 64-bit build writes an address: 16 hex digits.</summary>
    public const string HighFormatted = "0x0000000080000000";
#else
    /// <summary><see cref="Sample"/> as a 32-bit build writes an address: 8 hex digits.</summary>
    public const string SampleFormatted = "0x00400000";

    /// <summary><see cref="High"/> as a 32-bit build writes an address: 8 hex digits.</summary>
    public const string HighFormatted = "0x80000000";
#endif
  }
}
