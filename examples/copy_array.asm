; Копирование массива из 5 ячеек.
; Источник: адреса 0..4, значения 10 20 30 40 50.
; Приемник: адреса 16..20.

push 0
push 10
store 0
push 1
push 20
store 0
push 2
push 30
store 0
push 3
push 40
store 0
push 4
push 50
store 0

push 16
push 0
load
store 0
push 17
push 1
load
store 0
push 18
push 2
load
store 0
push 19
push 3
load
store 0
push 20
push 4
load
store 0
