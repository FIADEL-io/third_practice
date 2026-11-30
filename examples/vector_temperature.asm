; Температура за 6 часов: 4, -2, 0, 7, -9, 1.
; Знак пишется в новый вектор по адресам 6..11.
; Ожидание: 1, -1, 0, 1, -1, 1.

push 0
push 4
store 0
push 1
push -2
store 0
push 2
push 0
store 0
push 3
push 7
store 0
push 4
push -9
store 0
push 5
push 1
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
