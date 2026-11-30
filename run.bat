@echo off
setlocal
cd /d "%~dp0"
if not exist build mkdir build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Isrc ^
  src\instruction.cpp src\assembler.cpp src\files.cpp src\asm_main.cpp ^
  -o build\uvm_asm.exe
if errorlevel 1 exit /b 1
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Isrc ^
  src\instruction.cpp src\assembler.cpp src\machine.cpp src\files.cpp ^
  src\vm_main.cpp -o build\uvm_vm.exe
if errorlevel 1 exit /b 1
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Isrc ^
  src\instruction.cpp src\assembler.cpp src\machine.cpp src\files.cpp ^
  tests\test_main.cpp -o build\uvm_tests.exe
if errorlevel 1 exit /b 1
if "%~1"=="test" (
  build\uvm_tests.exe
  exit /b %errorlevel%
)
echo Сборка завершена: build\uvm_asm.exe и build\uvm_vm.exe
exit /b 0
