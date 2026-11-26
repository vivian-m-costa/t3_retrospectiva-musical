#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long long estado = 88172645463325252ULL;

static unsigned long long sorteia(unsigned long long n) {
    estado ^= estado >> 12;
    estado ^= estado << 25;
    estado ^= estado >> 27;
    return 1 + ((estado * 2685821657736338717ULL) >> 11) % n;
}

int main(int argc, char **argv) {
    const char *nomes[] = {"POSICAO", "KESIMA", "FAVORITA", "IMPULSO", "RETIRA"};
    int rajada = -1;
    long n = 0;

    if (argc >= 3) {
        for (int i = 0; i < 5; i++)
            if (strcmp(argv[1], nomes[i]) == 0) rajada = i;
        n = strtol(argv[2], NULL, 10);
    }
    if (rajada < 0 || n < 1 || n > 100000) {
        fprintf(stderr, "uso: %s POSICAO|KESIMA|FAVORITA|IMPULSO|RETIRA n [semente]\n"
                        "     (1 <= n <= 100000)\n", argv[0]);
        return 1;
    }
    if (argc > 3 && strtoull(argv[3], NULL, 10) != 0)
        estado = strtoull(argv[3], NULL, 10);

    for (long i = 0; i < n; i++) {
        unsigned long long u = sorteia(n);
        unsigned long long m = sorteia(n);
        printf("OUVE %llu %llu\n", u, m);
    }
    for (long i = 0; i < n; i++) {
        switch (rajada) {
        case 0: printf("POSICAO %llu\n", sorteia(n)); break;
        case 1: printf("KESIMA %llu\n", sorteia(n)); break;
        case 2: printf("FAVORITA %llu\n", sorteia(n)); break;
        case 3:
            if (i % 2 == 0) printf("IMPULSO %llu\n", sorteia(1000));
            else            printf("KESIMA %llu\n", sorteia(n));
            break;
        case 4:
            if (i % 2 == 0) printf("RETIRA %llu\n", sorteia(n));
            else            printf("FAVORITA %llu\n", sorteia(n));
            break;
        }
    }
    puts("FIM");
    return 0;
}