; Affiche les n premiers termes de Fibonacci
        in r1               ; r1 = n
        add r2, r0, #0      ; a = 0
        add r3, r0, #1      ; b = 1
boucle: out r2              ; affiche a
        add r4, r2, r3      ; t = a + b
        add r2, r3, #0      ; a = b
        add r3, r4, #0      ; b = t
        sub r1, r1, #1      ; n = n - 1
        jzc boucle          ; tant que n != 0
        hlt
