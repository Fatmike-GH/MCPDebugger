#include <Windows.h>
#include <vcclr.h>
#include <malloc.h>
#include <msclr/marshal_cppstd.h>
#include <msclr/lock.h>

#include "DebuggerService.h"
#include ".\Interfaces\IDispatcher.h"
#include ".\Interfaces\IDebuggerEventSource.h"
#include ".\Interfaces\INativeDebuggerHost.h"
#include "..\Native\Debugger\Interfaces\IDebugger.h"

#include "..\Native\ProcessExplorer\Interfaces\IProcessExplorer.h"
#include "..\Native\ProcessExplorer\ModuleInfo.h"

using namespace System;
using namespace System::Runtime::InteropServices;

namespace MCP::Debugger
{
  DebuggerService::DebuggerService(IDispatcher^ dispatcher, INativeDebuggerHost^ host, IDebuggerEventSource^ events,
                                   MCP::Native::Debugger::DebuggeeWindow window)
  {
    _dispatcher = dispatcher;
    _host = host;
    _events = events;
    _window = window;

    _events->ExitProcess += gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::ExitProcessEventArgs^>(this, &DebuggerService::OnExitProcess);
    _events->SystemBreakpoint += gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnSystemBreakpoint);
    _events->EntryPointBreakpoint += gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnEntryPointBreakpoint);
    _events->Breakpoint += gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnBreakpoint);
    _events->SingleStep += gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnSingleStep);
  }

  DebuggerService::~DebuggerService()
  {
    _events->ExitProcess -= gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::ExitProcessEventArgs^>(this, &DebuggerService::OnExitProcess);
    _events->SystemBreakpoint -= gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnSystemBreakpoint);
    _events->EntryPointBreakpoint -= gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnEntryPointBreakpoint);
    _events->Breakpoint -= gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnBreakpoint);
    _events->SingleStep -= gcnew System::EventHandler<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::OnSingleStep);

    _dispatcher->Shutdown();
  }

  bool DebuggerService::Start(String^ path, String^% error, System::UInt32% processId, System::UInt32% threadid, System::IntPtr% imageBase, System::IntPtr% entryPoint, MCP::Debugger::Types::Interop::CONTEXT% context)
  {
    std::string nPath = msclr::interop::marshal_as<std::string>(path);
    std::string nError;

    if (!_host->Debugger->Start(nPath, _window, nError))
    {
      error = msclr::interop::marshal_as<System::String^>(nError);
      return false;
    }

    PROCESS_INFORMATION processInformation = _host->Debugger->GetProcessInformation();
    processId = processInformation.dwProcessId;
    threadid = processInformation.dwThreadId;
    imageBase = System::IntPtr(reinterpret_cast<void*>(_host->Debugger->GetImageBase(processInformation.dwProcessId)));
    entryPoint = System::IntPtr(reinterpret_cast<void*>(_host->Debugger->GetEntryPoint(processInformation.dwProcessId)));
    context = GetThreadContext(processInformation.hThread);

    return true;
  }

  void DebuggerService::Stop()
  {
    _host->Debugger->Stop();
  }

  bool DebuggerService::IsRunning()
  {
    return _host->Debugger->IsRunning();
  }

  bool DebuggerService::Continue()
  {
    return NativeContinue(*_host->Debugger);
  }

  bool DebuggerService::StepInto()
  {
    return NativeStepInto(*_host->Debugger);
  }

  bool DebuggerService::StepOver()
  {
    return NativeStepOver(*_host->Debugger);
  }

  void DebuggerService::SetBreakpoint(System::IntPtr va)
  {
#ifdef _WIN64
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt64());
#else
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt32());
#endif
    _host->Debugger->SetBreakpoint(nVA);
  }

  void DebuggerService::RemoveBreakpoint(System::IntPtr va)
  {
#ifdef _WIN64
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt64());
#else
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt32());
#endif
    _host->Debugger->RemoveBreakpoint(nVA);
  }

  array<System::Byte>^ DebuggerService::ReadMemory(System::IntPtr va, System::UInt32 size)
  {
#ifdef _WIN64
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt64());
#else
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt32());
#endif

    MCP::Native::Debugger::Commands::ReadMemoryResult nresult = _host->Debugger->ReadMemory(nVA, size);
    if (!nresult.IsSuccessful() || !nresult.GetData() || nresult.GetData()->empty())
    {
      return nullptr;
    }

    const uint8_t* nsource = nresult.GetData()->data();
    int length = static_cast<int>(nresult.GetData()->size());

    auto result = gcnew array<System::Byte>(length);
    pin_ptr<System::Byte> target = &result[0];
    std::memcpy(target, nsource, length);

    return result;
  }

  bool DebuggerService::WriteMemory(System::IntPtr va, const array<System::Byte>^ data)
  {
#ifdef _WIN64
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt64());
#else
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt32());
#endif

    size_t length = static_cast<size_t>(data->Length);
    pin_ptr<System::Byte> pdata = &data[0];
    const BYTE* ndata = static_cast<const BYTE*>(pdata);
    MCP::Native::Debugger::Commands::CommandResult result = _host->Debugger->WriteMemory(nVA, ndata, length);

    return result.IsSuccessful();
  }

  IEnumerable<MCP::Debugger::Types::Disassembler::Instruction^>^ DebuggerService::Disassemble(System::IntPtr va, System::UInt32 length)
  {
#ifdef _WIN64
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt64());
#else
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt32());
#endif

    List<MCP::Debugger::Types::Disassembler::Instruction^>^ result = gcnew List<MCP::Debugger::Types::Disassembler::Instruction^>(0);

    MCP::Native::Debugger::Commands::DisassembleResult nresult = _host->Debugger->Disassemble(nVA, length);
    if (!nresult.IsSuccessful() || !nresult.GetInstructions() || nresult.GetInstructions()->empty())
    {
      return result;
    }

    auto instructions = nresult.GetInstructions();
    for (auto& ninstruction : *instructions)
    {
      // The address goes in as a pointer: the Int64 constructor throws in a 32-bit process for addresses at or
      // above 2 GB, the pointer constructor keeps the bits on both platforms. The integer-to-pointer cast only
      // changes the type, the value is never dereferenced here.
      System::IntPtr virtualAdress = System::IntPtr(reinterpret_cast<void*>(ninstruction.VA));
      System::UInt32 instructionLength = ninstruction.InstructionLength;
      System::String^ disassembly = msclr::interop::marshal_as<System::String^>(ninstruction.Disassembly);

      MCP::Debugger::Types::Disassembler::Instruction^ instruction = gcnew MCP::Debugger::Types::Disassembler::Instruction(virtualAdress, instructionLength, disassembly);
      result->Add(instruction);
    }

    return result;
  }

  System::String^ DebuggerService::TryResolveString(System::IntPtr va)
  {
#ifdef _WIN64
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt64());
#else
    DWORD_PTR nVA = static_cast<DWORD_PTR>(va.ToInt32());
#endif

    MCP::Native::Debugger::Commands::TryResolveStringResult nresult = _host->Debugger->TryResolveString(nVA);
    if (!nresult.IsSuccessful())
    {
      return System::String::Empty;
    }

    System::String^ result = msclr::interop::marshal_as<System::String^>(nresult.GetResult());
    return result;
  }

  IEnumerable<MCP::Debugger::Types::Modules::Module^>^ DebuggerService::GetModules(System::UInt32 processId)
  {
    List<MCP::Debugger::Types::Modules::Module^>^ result = gcnew List<MCP::Debugger::Types::Modules::Module^>(0);

    auto processExplorer = _host->Debugger->GetProcessExplorer();
    if (processExplorer == nullptr) return result;

    std::vector<MCP::Native::ProcessExplorer::ModuleInfoPtr> modules;
    processExplorer->GetModules(processId, modules);

    for (const auto& module : modules)
    {
      System::String^ moduleName = msclr::interop::marshal_as<System::String^>(module->GetModuleName());
      System::IntPtr moduleHandle = System::IntPtr(static_cast<void*>(module->GetModuleHandle()));
      System::IntPtr baseAddress = System::IntPtr(static_cast<void*>(module->GetBaseAddress()));
      auto sizeOfImage = module->GetSizeOfImage();

      result->Add(gcnew MCP::Debugger::Types::Modules::Module(processId, moduleName, moduleHandle, baseAddress, sizeOfImage));
    }

    return result;
  }

  IEnumerable<MCP::Debugger::Types::Modules::ModuleImport^>^ DebuggerService::GetModuleImports(System::UInt32 processId, System::IntPtr moduleHandle)
  {
    List<MCP::Debugger::Types::Modules::ModuleImport^>^ result = gcnew List<MCP::Debugger::Types::Modules::ModuleImport^>(0);

    auto processExplorer = _host->Debugger->GetProcessExplorer();
    if (processExplorer == nullptr) return result;

    MCP::Native::ProcessExplorer::ModuleInfoPtr module;
    if (!processExplorer->GetModule(processId, static_cast<HMODULE>(moduleHandle.ToPointer()), module))
    {
      return result;
    }

    const auto& nimports = module->GetImports();
    for (const auto& nimport : nimports)
    {
      MCP::Debugger::Types::Modules::ModuleImport^ import = gcnew MCP::Debugger::Types::Modules::ModuleImport();

      import->ModuleName = msclr::interop::marshal_as<System::String^>(nimport.ModuleName);

      for (const auto& nfunction : nimport.Functions)
      {
        MCP::Debugger::Types::Modules::ModuleImportFunction^ function = gcnew MCP::Debugger::Types::Modules::ModuleImportFunction();
        function->Name = msclr::interop::marshal_as<System::String^>(nfunction.Name);
        function->Ordinal = nfunction.Ordinal;
        function->ImportByName = nfunction.ImportByName;
        function->IATEntryAddress = System::IntPtr(nfunction.IATEntryAddress);

        import->Functions->Add(function);
      }

      result->Add(import);
    }

    return result;
  }

  IEnumerable<MCP::Debugger::Types::Modules::ModuleExport^>^ DebuggerService::GetModuleExports(System::UInt32 processId, System::IntPtr moduleHandle)
  {
    List<MCP::Debugger::Types::Modules::ModuleExport^>^ result = gcnew List<MCP::Debugger::Types::Modules::ModuleExport^>(0);

    auto processExplorer = _host->Debugger->GetProcessExplorer();
    if (processExplorer == nullptr) return result;

    MCP::Native::ProcessExplorer::ModuleInfoPtr module;
    if (!processExplorer->GetModule(processId, static_cast<HMODULE>(moduleHandle.ToPointer()), module))
    {
      return result;
    }

    const auto& nexports = module->GetExports();
    for (const auto& nexport : nexports)
    {
      MCP::Debugger::Types::Modules::ModuleExport^ mexport = gcnew MCP::Debugger::Types::Modules::ModuleExport();

      mexport->Name = msclr::interop::marshal_as<System::String^>(nexport.Name);
      mexport->ForwardedName = msclr::interop::marshal_as<System::String^>(nexport.ForwardedName);
      mexport->Ordinal = nexport.Ordinal;
      mexport->VirtualAddress = System::IntPtr(nexport.VirtualAddress);
      result->Add(mexport);
    }

    return result;
  }

  IEnumerable<MCP::Debugger::Types::Modules::ModuleSection^>^ DebuggerService::GetModuleSections(System::UInt32 processId, System::IntPtr moduleHandle)
  {
    List<MCP::Debugger::Types::Modules::ModuleSection^>^ result = gcnew List<MCP::Debugger::Types::Modules::ModuleSection^>(0);

    auto processExplorer = _host->Debugger->GetProcessExplorer();
    if (processExplorer == nullptr) return result;

    MCP::Native::ProcessExplorer::ModuleInfoPtr module;
    if (!processExplorer->GetModule(processId, static_cast<HMODULE>(moduleHandle.ToPointer()), module))
    {
      return result;
    }

    const auto& nsections = module->GetSections();
    for (const auto& nsection : nsections)
    {
      MCP::Debugger::Types::Modules::ModuleSection^ msection = gcnew MCP::Debugger::Types::Modules::ModuleSection();

      msection->Name = msclr::interop::marshal_as<System::String^>(nsection.Name);
      msection->BaseAddress = System::IntPtr(nsection.BaseAddress);
      msection->Characteristics = nsection.Characteristics;
      msection->VirtualSize = nsection.VirtualSize;

      result->Add(msection);
    }

    return result;
  }

  System::IntPtr DebuggerService::GetRemoteModuleHandle(System::UInt32 processId, String^ moduleName)
  {
    auto processExplorer = _host->Debugger->GetProcessExplorer();
    if (processExplorer == nullptr) return System::IntPtr::Zero;

    std::wstring nmoduleName = msclr::interop::marshal_as<std::wstring>(moduleName);

    auto result = processExplorer->GetRemoteModuleHandle(processId, nmoduleName.c_str());

    return System::IntPtr(reinterpret_cast<void*>(result));
  }

  System::IntPtr DebuggerService::GetRemoteProcAddress(System::UInt32 processId, System::IntPtr moduleHandle, String^ procedureName)
  {
    auto processExplorer = _host->Debugger->GetProcessExplorer();
    if (processExplorer == nullptr) return System::IntPtr::Zero;

    std::string nprocedureName = msclr::interop::marshal_as<std::string>(procedureName);

    auto result = processExplorer->GetRemoteProcAddress(processId, static_cast<HMODULE>(moduleHandle.ToPointer()), nprocedureName.c_str());

    return System::IntPtr(reinterpret_cast<void*>(result));
  }

  void DebuggerService::OnExitProcess(System::Object^ sender, MCP::Debugger::Types::EventArgs::ExitProcessEventArgs^ args)
  {
    auto action = gcnew Action<MCP::Debugger::Types::EventArgs::ExitProcessEventArgs^>(this, &DebuggerService::RaiseExitProcessEvent);
    _dispatcher->Dispatch(action, args);
  }

  void DebuggerService::OnSystemBreakpoint(System::Object^ sender, MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    auto action = gcnew Action<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::RaiseSystemBreakpointEvent);
    _dispatcher->Dispatch(action, args);
  }

  void DebuggerService::OnEntryPointBreakpoint(System::Object^ sender, MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    auto action = gcnew Action<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::RaiseEntryPointBreakpointEvent);
    _dispatcher->Dispatch(action, args);
  }

  void DebuggerService::OnBreakpoint(System::Object^ sender, MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    auto action = gcnew Action<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::RaiseBreakpointEvent);
    _dispatcher->Dispatch(action, args);
  }

  void DebuggerService::OnSingleStep(System::Object^ sender, MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    auto action = gcnew Action<MCP::Debugger::Types::EventArgs::BreakpointEventArgs^>(this, &DebuggerService::RaiseSingleStepEvent);
    _dispatcher->Dispatch(action, args);
  }

  MCP::Debugger::Types::Interop::CONTEXT DebuggerService::GetThreadContext(HANDLE threadHandle)
  {
    ::CONTEXT* ncontext = new ::CONTEXT();
    try
    {
      memset(ncontext, 0, sizeof(::CONTEXT));

      ncontext->ContextFlags = CONTEXT_FULL;
      if (::GetThreadContext(threadHandle, ncontext))
      {
        return ConvertThreadContext(*ncontext);
      }
      return MCP::Debugger::Types::Interop::CONTEXT();
    }
    finally
    {
      delete ncontext;
    }
  }

  MCP::Debugger::Types::Interop::CONTEXT DebuggerService::ConvertThreadContext(::CONTEXT& ncontext)
  {
    IntPtr buffer = Marshal::AllocHGlobal(sizeof(::CONTEXT));
    try
    {
      memcpy_s(buffer.ToPointer(), sizeof(::CONTEXT), &ncontext, sizeof(::CONTEXT));
      auto managedContext = safe_cast<MCP::Debugger::Types::Interop::CONTEXT>(Marshal::PtrToStructure(buffer, MCP::Debugger::Types::Interop::CONTEXT::typeid));
      return managedContext;
    }
    finally
    {
      Marshal::FreeHGlobal(buffer);
    }
  }

  void DebuggerService::RaiseExitProcessEvent(MCP::Debugger::Types::EventArgs::ExitProcessEventArgs^ args)
  {
    ExitProcess(this, args);
  }

  void DebuggerService::RaiseSystemBreakpointEvent(MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    SystemBreakpoint(this, args);
  }

  void DebuggerService::RaiseEntryPointBreakpointEvent(MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    EntryPointBreakpoint(this, args);
  }

  void DebuggerService::RaiseBreakpointEvent(MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    Breakpoint(this, args);
  }

  void DebuggerService::RaiseSingleStepEvent(MCP::Debugger::Types::EventArgs::BreakpointEventArgs^ args)
  {
    SingleStep(this, args);
  }

#pragma unmanaged
  bool NativeContinue(MCP::Native::Debugger::Interfaces::IDebugger& debugger)
  {
    MCP::Native::Debugger::Commands::CommandResult nresult = debugger.Continue();
    return nresult.IsSuccessful();
  }

  bool NativeStepInto(MCP::Native::Debugger::Interfaces::IDebugger& debugger)
  {
    MCP::Native::Debugger::Commands::CommandResult nresult = debugger.StepInto();
    return nresult.IsSuccessful();
  }

  bool NativeStepOver(MCP::Native::Debugger::Interfaces::IDebugger& debugger)
  {
    MCP::Native::Debugger::Commands::CommandResult nresult = debugger.StepOver();
    return nresult.IsSuccessful();
  }
#pragma managed

}