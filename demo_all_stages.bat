@echo off
setlocal EnableExtensions
cd /d "%~dp0"

echo Подряд все этапы. После каждого — пауза.
echo Нужен git и ветки stage-1 .. stage-5 на origin.
echo.

for %%s in (stage-1 stage-2 stage-3 stage-4 stage-5) do (
  echo.
  echo ######## git checkout %%s ########
  git checkout %%s
  if errorlevel 1 (
    echo Не удалось переключиться на %%s
    exit /b 1
  )
  call demo.bat
  if errorlevel 1 exit /b 1
  pause
)

echo.
echo Все пять этапов показаны.
exit /b 0