; Изменение баланса за 6 дней: -8, 3, 3, 0, -1, 12.
; Знак пишется в новый вектор по адресам 6..11.
; Ожидание: -1, 1, 1, 0, -1, 1.

push 0
push -8
store 0
push 1
push 3
store 0
push 2
push 3
store 0
push 3
push 0
store 0
push 4
push -1
store 0
push 5
push 12
store 0

push 0
sgn 6
push 1
sgn 6
push 2
sgn 6
push 3
sgn 6
push 4
sgn 6
push 5
sgn 6
