namespace MCP.Server.McpTools.Results
{
  public class BreakpointResult
  {
    public BreakpointResult(MCP.Debugger.Types.Interop.CONTEXT context)
    {
      this.Context = new ContextResult(context);
    }

    public ContextResult Context { get; private set; }
  }
}
