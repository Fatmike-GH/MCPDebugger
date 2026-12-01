using MCP.Debugger.Types.Disassembler;

namespace MCP.Server.McpTools.Results
{
  public class InstructionResult
  {
    public InstructionResult(Instruction instruction)
    {
      this.VirtualAdress = AddressValue.ToUnsigned(instruction.VirtualAdress);
      this.InstructionLength = instruction.InstructionLength;
      this.Disassembly = instruction.Disassembly;
    }

    public ulong VirtualAdress { get; private set; }

    /// <summary>
    /// Size of the entry in bytes: the decoded instruction, or 1 for a byte that is no instruction. The next entry
    /// starts at <see cref="VirtualAdress"/> plus this length.
    /// </summary>
    public uint InstructionLength { get; private set; }

    public string Disassembly { get; private set; }
  }
}
