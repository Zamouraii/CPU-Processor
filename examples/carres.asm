; Range 1^2, 2^2, ..., n^2 en memoire
; puis relit le tableau pour en faire la somme
        in r1               ; r1 = n
        add r5, r0, #1000   ; adresse du tableau
        add r6, r0, #0      ; decalage en octets
        add r2, r0, #1      ; i = 1
ecrire: mul r3, r2, r2      ; r3 = i * i
        stw (r5)r6, r3      ; tab[i-1] = r3
        add r6, r6, #4
        add r2, r2, #1      ; i = i + 1
        sub r4, r1, r2      ; n - i
        jns lire            ; i > n : tableau rempli
        jmp ecrire
lire:   add r7, r0, #0      ; somme = 0
somme:  sub r6, r6, #4      ; case precedente
        ldw r3, (r5)r6
        add r7, r7, r3      ; somme += tab[k]
        add r6, r6, #0      ; Z = 1 si on est au debut
        jzc somme
        out r7
        hlt
