; Affiche le plus grand de deux entiers
        in r1
        in r2
        sub r3, r1, r2      ; met a jour N selon r1 - r2
        jns second          ; si r1 - r2 < 0, r2 gagne
        out r1
        hlt
second: out r2
        hlt
