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
if "%~1"=="demo" (
  build\uvm_asm.exe examples\vector_temperature.asm build\temperature.bin
  if errorlevel 1 exit /b 1
  build\uvm_vm.exe build\temperature.bin build\temperature.csv 0 11
  if errorlevel 1 exit /b 1
  build\uvm_asm.exe examples\vector_balance.asm build\balance.bin
  if errorlevel 1 exit /b 1
  build\uvm_vm.exe build\balance.bin build\balance.csv 0 11
  if errorlevel 1 exit /b 1
  build\uvm_asm.exe examples\vector_sensor.asm build\sensor.bin
  if errorlevel 1 exit /b 1
  build\uvm_vm.exe build\sensor.bin build\sensor.csv 0 11
  if errorlevel 1 exit /b 1
  echo Дампы векторов записаны в build\
  exit /b 0
)
echo Сборка завершена: build\uvm_asm.exe и build\uvm_vm.exe
exit /b 0
