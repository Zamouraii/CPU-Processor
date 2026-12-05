; Calcule n! pour 1 <= n <= 8 (mul opere sur 16 bits)
        in r1               ; r1 = n
        add r2, r0, #1      ; r2 = 1
boucle: mul r2, r2, r1      ; r2 = r2 * r1
        sub r1, r1, #1      ; r1 = r1 - 1
        jzc boucle          ; tant que r1 != 0
        out r2              ; affiche n!
        hlt
