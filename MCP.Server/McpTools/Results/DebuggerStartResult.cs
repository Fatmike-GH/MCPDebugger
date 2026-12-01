namespace MCP.Server.McpTools.Results
{
  public class DebuggerStartResult
  {
    public DebuggerStartResult(uint processId,
                               uint threadId,
                               ulong imageBase,
                               ulong entryPoint,
                               MCP.Debugger.Types.Interop.CONTEXT context)
    {
      ProcessId = processId;
      ThreadId = threadId;
      ImageBase = imageBase;
      EntryPoint = entryPoint;
      Context = new ContextResult(context);
    }

    public uint ProcessId { get; private set; }
    public uint ThreadId { get; private set; }
    public ulong ImageBase { get; private set; }
    public ulong EntryPoint { get; private set; }
    public ContextResult Context { get; private set; }
  }
}
