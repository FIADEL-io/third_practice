; Проверка sgn: 5, 0 и -6.
; Источник в адресах 0..2, результат в адресах 10..12.
; Ожидание: 1, 0, -1.

push 0
push 5
store 0
push 1
push 0
store 0
push 2
push -6
store 0

push 0
sgn 10
push 1
sgn 10
push 2
sgn 10
