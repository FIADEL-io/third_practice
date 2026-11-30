# УВМ, вариант 11. Этап 4

Ассемблер записывает пятибайтовые команды. Интерпретатор исполняет
загрузку константы, чтение, запись и унарную операцию sgn.
Память команд и память данных разделены.

## Язык ассемблера

Одна команда на строку. Комментарий начинается с `;`.

| Мнемоника | Поля | Смысл |
| --- | --- | --- |
| `push константа` | A=0, B=константа | положить константу на стек |
| `load` | A=10 | прочитать память по адресу со стека |
| `store смещение` | A=15, B=смещение | записать значение по адресу со стека |
| `sgn смещение` | A=5, B=смещение | записать знак числа из памяти |

Константа — целое от −4194304 до 4194303. Смещение — от 0 до 1023.

Для записи сначала на стек кладется адрес, затем значение:

```
push 16
push 10
store 0
```

`sgn(x)` равен 1, если x > 0, −1, если x < 0, и 0, если x = 0.
`sgn 6` после `push 0` пишет знак ячейки 0 в ячейку 6.

```
push 835  -> 0x30, 0x34, 0x00, 0x00, 0x00
load      -> 0x0A, 0x00, 0x00, 0x00, 0x00
store 260 -> 0x4F, 0x10, 0x00, 0x00, 0x00
sgn 134   -> 0x65, 0x08, 0x00, 0x00, 0x00
```

## Команды

```
run.bat
run.bat test
build\uvm_asm.exe examples\spec.asm build\spec.bin --test
build\uvm_asm.exe examples\copy_array.asm build\copy_array.bin
build\uvm_vm.exe build\copy_array.bin build\copy_array.csv 0 20
build\uvm_asm.exe examples\sgn_demo.asm build\sgn_demo.bin
build\uvm_vm.exe build\sgn_demo.bin build\sgn_demo.csv 0 12
```

`run.bat test` дополнительно проверяет sgn для значений 5, 0 и −6.
Результат в адресах 10..12: 1, 0, −1.
Интерпретатор пишет CSV с колонками `address` и `value`.
В `examples\copy_array.asm` адреса 0..4 и 16..20 содержат
10, 20, 30, 40, 50.

## Файлы

| Файл | Назначение |
| --- | --- |
| `src/assembler.cpp` | разбор текста |
| `src/instruction.cpp` | поля A и B и упаковка 5 байт |
| `src/machine.cpp` | стек, две памяти, push, load, store и sgn |
| `examples/sgn_demo.asm` | знаки чисел 5, 0 и −6 |
| `src/vm_main.cpp` | запуск двоичного файла и дамп |
| `examples/copy_array.asm` | копирование пяти ячеек |
| `tests/test_main.cpp` | байты спецификации и копия массива |
