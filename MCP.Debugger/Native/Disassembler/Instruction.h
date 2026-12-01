#pragma once
#include <Windows.h>
#include <string>

namespace MCP::Native::Disassembler
{
  struct Instruction
  {
    DWORD_PTR VA;
    DWORD InstructionLength;
    std::string Disassembly;
  };
}