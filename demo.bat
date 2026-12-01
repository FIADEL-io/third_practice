@echo off
setlocal EnableExtensions
cd /d "%~dp0"

set "BRANCH=unknown"
for /f %%b in ('git rev-parse --abbrev-ref HEAD 2^>nul') do set "BRANCH=%%b"

echo.
echo ========================================
echo  Практика 3, вариант 11. Ветка: %BRANCH%
echo ========================================
echo.

if /i "%~1"=="help" goto help
if /i "%1"=="stage-1" set "BRANCH=stage-1" & shift
if /i "%1"=="stage-2" set "BRANCH=stage-2" & shift
if /i "%1"=="stage-3" set "BRANCH=stage-3" & shift
if /i "%1"=="stage-4" set "BRANCH=stage-4" & shift
if /i "%1"=="stage-5" set "BRANCH=stage-5" & shift

if /i "%BRANCH%"=="stage-1" goto stage1
if /i "%BRANCH%"=="stage-2" goto stage2
if /i "%BRANCH%"=="stage-3" goto stage3
if /i "%BRANCH%"=="stage-4" goto stage4
if /i "%BRANCH%"=="stage-5" goto stage5

echo Неизвестная ветка: %BRANCH%
echo Переключитесь: git checkout stage-N
echo Или укажите: demo.bat stage-3
exit /b 1

:stage1
echo [Этап 1] Разбор текста во внутреннее представление (поля A и B).
call run.bat
if errorlevel 1 exit /b 1
call run.bat test
if errorlevel 1 exit /b 1
echo.
echo --- examples\spec.asm, режим --test ---
build\uvm_asm.exe examples\spec.asm build\spec_fields.txt --test
if errorlevel 1 exit /b 1
echo.
echo --- файл build\spec_fields.txt ---
type build\spec_fields.txt
goto done

:stage2
echo [Этап 2] Запись машинного кода в двоичный файл.
call run.bat
if errorlevel 1 exit /b 1
call run.bat test
if errorlevel 1 exit /b 1
echo.
echo --- examples\spec.asm, поля и байты ---
build\uvm_asm.exe examples\spec.asm build\spec.bin --test
if errorlevel 1 exit /b 1
goto done

:stage3
echo [Этап 3] Интерпретатор: память, копирование массива, дамп CSV.
call run.bat
if errorlevel 1 exit /b 1
call run.bat test
if errorlevel 1 exit /b 1
echo.
echo --- спецификация УВМ ---
build\uvm_asm.exe examples\spec.asm build\spec.bin --test
if errorlevel 1 exit /b 1
echo.
echo --- copy_array: адреса 0..4 и 16..20 ---
build\uvm_asm.exe examples\copy_array.asm build\copy_array.bin
if errorlevel 1 exit /b 1
build\uvm_vm.exe build\copy_array.bin build\copy_array.csv 0 20
if errorlevel 1 exit /b 1
type build\copy_array.csv
goto done

:stage4
echo [Этап 4] Команда sgn.
call run.bat
if errorlevel 1 exit /b 1
call run.bat test
if errorlevel 1 exit /b 1
echo.
echo --- sgn для 5, 0 и -6 ---
build\uvm_asm.exe examples\sgn_demo.asm build\sgn_demo.bin
if errorlevel 1 exit /b 1
build\uvm_vm.exe build\sgn_demo.bin build\sgn_demo.csv 0 12
if errorlevel 1 exit /b 1
type build\sgn_demo.csv
goto done

:stage5
echo [Этап 5] sgn по вектору длины 6, три примера.
call run.bat
if errorlevel 1 exit /b 1
call run.bat test
if errorlevel 1 exit /b 1
call run.bat demo
if errorlevel 1 exit /b 1
echo.
echo --- дамп temperature (адреса 0..11) ---
type build\temperature.csv
goto done

:help
echo Использование:
echo   demo.bat           демо для текущей git-ветки stage-1 .. stage-5
echo   demo.bat stage-3   то же, если ветка названа иначе
echo.
echo Переключение веток:
echo   git fetch origin
echo   git checkout stage-1
echo   demo.bat
exit /b 0

:done
echo.
echo === Демонстрация этапа завершена ===
exit /b 0