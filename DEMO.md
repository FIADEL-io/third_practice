# Демонстрация по веткам

Перед показом установите [LLVM clang++](https://releases.llvm.org/) и
откройте каталог проекта в терминале.

## Один этап

```bat
git fetch origin
git checkout stage-3
demo.bat
```

`demo.bat` сам собирает проект (`run.bat`), гоняет тесты и печатает
результат, который относится к этому этапу.

| Ветка | Что покажет `demo.bat` |
| --- | --- |
| `stage-1` | поля A и B, файл `build\spec_fields.txt` |
| `stage-2` | поля и байты спецификации, `build\spec.bin` |
| `stage-3` | копирование массива, `build\copy_array.csv` |
| `stage-4` | `sgn`, `build\sgn_demo.csv` |
| `stage-5` | три вектора, `build\temperature.csv` и др. |

Ручной режим на любом этапе:

```bat
run.bat
run.bat test
```

На `stage-5` ещё:

```bat
run.bat demo
```

## Все этапы подряд

```bat
demo_all_stages.bat
```

Скрипт переключает `stage-1` … `stage-5` и после каждого ждёт клавишу.

## Если ветка не называется stage-N

```bat
demo.bat stage-4
```

Первый аргумент задаёт сценарий, даже если `git branch` другое имя.