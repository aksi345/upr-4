#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void zad1();
void zad2();
void zad3();
void zad4();
void zad5();
void zad6();
void zad7();
void zad8();

int max(int a, int b) { return (a > b) ? a : b; }
int min(int a, int b) { return (a < b) ? a : b; }

int main() {
    int izbor;
    do {
        printf("\nIzberi zadacha (1-8, 0 za krai): ");
        scanf("%d", &izbor);

        switch(izbor) {
            case 1: zad1(); break;
            case 2: zad2(); break;
            case 3: zad3(); break;
            case 4: zad4(); break;
            case 5: zad5(); break;
            case 6: zad6(); break;
            case 7: zad7(); break;
            case 8: zad8(); break;
            case 0: printf("Kray na programata.\n"); break;
            default: printf("Nevaliden izbor!\n");
        }
    } while(izbor != 0);

    return 0;
}

void zad1() {
    int N, M;
    printf("Vavedete N i M za matrica: ");
    scanf("%d %d", &N, &M);

    int **mat = (int**)malloc(N * sizeof(int*));
    for(int i = 0; i < N; i++) mat[i] = (int*)malloc(M * sizeof(int));

    printf("Vavedete elementite:\n");
    for(int i = 0; i < N; i++)
        for(int j = 0; j < M; j++) scanf("%d", &mat[i][j]);

    bool flag = true;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M - 1; j++) {
            if(mat[i][j] >= mat[i][j+1]) { flag = false; break; }
        }
    }

    if(flag) {
        for(int j = 0; j < M; j++) {
            for(int i = 0; i < N - 1; i++) {
                if(mat[i][j] <= mat[i+1][j]) { flag = false; break; }
            }
        }
    }

    if(flag) printf("Matricata otgovarya na uslovieto.\n");
    else printf("Matricata NE otgovarya na uslovieto.\n");

    for(int i = 0; i < N; i++) free(mat[i]);
    free(mat);
}

void zad2() {
    int N, M;
    printf("Vavedete N i M: ");
    scanf("%d %d", &N, &M);
    int **mat = (int**)malloc(N * sizeof(int*));
    for(int i = 0; i < N; i++) mat[i] = (int*)malloc(M * sizeof(int));

    for(int i = 0; i < N; i++)
        for(int j = 0; j < M; j++) scanf("%d", &mat[i][j]);

    long long maxSum = -2e18;
    int targetNum = 0;

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            long long currentSum = 0;
            // Проверка на всички 8 съседи
            for(int k = i - 1; k <= i + 1; k++) {
                for(int l = j - 1; l <= j + 1; l++) {
                    if(k >= 0 && k < N && l >= 0 && l < M && !(k == i && l == j)) {
                        currentSum += mat[k][l];
                    }
                }
            }
            if(currentSum > maxSum) {
                maxSum = currentSum;
                targetNum = mat[i][j];
            }
        }
    }
    printf("Chisloto s nai-golem sbor na okolnite (%lld) e: %d\n", maxSum, targetNum);

    for(int i = 0; i < N; i++) free(mat[i]);
    free(mat);
}

void zad3() {
    int N, M;
    printf("Vavedete N i M: ");
    scanf("%d %d", &N, &M);
    int **mat = (int**)malloc(N * sizeof(int*));
    for(int i = 0; i < N; i++) mat[i] = (int*)malloc(M * sizeof(int));

    int minVal = 2147483647, maxVal = -2147483648;
    int minRow = 0, maxRow = 0;

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            scanf("%d", &mat[i][j]);
            if(mat[i][j] < minVal) { minVal = mat[i][j]; minRow = i; }
            if(mat[i][j] > maxVal) { maxVal = mat[i][j]; maxRow = i; }
        }
    }

    int *temp = mat[minRow];
    mat[minRow] = mat[maxRow];
    mat[maxRow] = temp;

    printf("Matricata sled razmyana na red %d i red %d:\n", minRow, maxRow);
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) printf("%d ", mat[i][j]);
        printf("\n");
    }

    for(int i = 0; i < N; i++) free(mat[i]);
    free(mat);
}

void zad4() {
    int N, M;
    printf("N (broi hora) i M (broi priyatelstva): ");
    scanf("%d %d", &N, &M);

    int *friendCount = (int*)calloc(N + 1, sizeof(int));

    printf("Vavedete M dvoiki priyateli:\n");
    for(int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        if(u >= 1 && u <= N) friendCount[u]++;
        if(v >= 1 && v <= N) friendCount[v]++;
    }

    int query;
    printf("Vavedete nomer na chovek za proverka: ");
    scanf("%d", &query);
    if(query >= 1 && query <= N)
        printf("Chovek %d ima %d priyateli.\n", query, friendCount[query]);

    free(friendCount);
}

void zad5() {
    int *arr = NULL;
    int n = 0, cmd, x;
    printf("1: add(x), 2: delete(x), 3: smallest(x), 0: exit\n");
    while(scanf("%d", &cmd) && cmd != 0) {
        if(cmd == 1) {
            scanf("%d", &x);
            arr = (int*)realloc(arr, (n + 1) * sizeof(int));
            arr[n++] = x;
        } else if(cmd == 2) {
            scanf("%d", &x);
            int j = 0;
            for(int i = 0; i < n; i++) {
                if(arr[i] != x) arr[j++] = arr[i];
            }
            n = j;
            arr = (int*)realloc(arr, n * sizeof(int));
        } else if(cmd == 3) {
            scanf("%d", &x);
            if(x > 0 && x <= n) {
                int *temp = (int*)malloc(n * sizeof(int));
                for(int i = 0; i < n; i++) temp[i] = arr[i];
                for(int i = 0; i < n-1; i++) {
                    for(int k = i+1; k < n; k++) {
                        if(temp[i] > temp[k]) { int t = temp[i]; temp[i] = temp[k]; temp[k] = t; }
                    }
                }
                printf("%d-toto nai-malko e: %d\n", x, temp[x-1]);
                free(temp);
            }
        }
    }
    free(arr);
}

int checkPrime(int n) {
    if(n < 2) return 0;
    for(int i = 2; i * i <= n; i++) if(n % i == 0) return 0;
    return 1;
}
void zad6() {
    int n;
    printf("Vavedete broi elementi n: ");
    scanf("%d", &n);
    int *arr = (int*)malloc(n * sizeof(int));
    for(int i = 0; i < n; i++) scanf("%d", &arr[i]);

    int *primes = (int*)malloc(n * sizeof(int));
    int *nonPrimes = (int*)malloc(n * sizeof(int));
    int pIdx = 0, npIdx = 0;

    for(int i = 0; i < n; i++) {
        if(checkPrime(arr[i])) primes[pIdx++] = arr[i];
        else nonPrimes[npIdx++] = arr[i];
    }

    printf("Masiv bez prosti: ");
    for(int i = 0; i < npIdx; i++) printf("%d ", nonPrimes[i]);
    printf("\nMasiv s prosti: ");
    for(int i = 0; i < pIdx; i++) printf("%d ", primes[i]);
    printf("\n");

    free(arr); free(primes); free(nonPrimes);
}

void zad7() {
    int n, m;
    printf("Vavedete n i m: ");
    scanf("%d %d", &n, &m);
    if(n < 3 || m < 3) { printf("Matricata e tvarde malka!\n"); return; }

    int **mat = (int**)malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++) mat[i] = (int*)malloc(m * sizeof(int));

    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++) scanf("%d", &mat[i][j]);

    long long maxSum = -2e18;
    int startR = 0, startC = 0;

    for(int i = 0; i <= n - 3; i++) {
        for(int j = 0; j <= m - 3; j++) {
            long long currentSum = 0;
            for(int r = i; r < i + 3; r++)
                for(int c = j; c < j + 3; c++) currentSum += mat[r][c];

            if(currentSum > maxSum) {
                maxSum = currentSum;
                startR = i; startC = j;
            }
        }
    }

    printf("Podmatrica 3x3 s maks suma (%lld):\n", maxSum);
    for(int i = startR; i < startR + 3; i++) {
        for(int j = startC; j < startC + 3; j++) printf("%d ", mat[i][j]);
        printf("\n");
    }

    for(int i = 0; i < n; i++) free(mat[i]);
    free(mat);
}

void zad8() {
    int size = 10;
    int *arr = (int*)malloc(size * sizeof(int));
    printf("Vavedete 10 nachalni chisla: ");
    for(int i = 0; i < size; i++) scanf("%d", &arr[i]);

    int val, pos;
    while(1) {
        printf("Vavedete chislo i poziciya (0 za krai): ");
        scanf("%d", &val);
        if(val == 0) break;
        scanf("%d", &pos);

        if(pos < 0 || pos > size) {
            printf("Nevalidna poziciya!\n");
            continue;
        }

        arr = (int*)realloc(arr, (size + 1) * sizeof(int));
        for(int i = size; i > pos; i--) {
            arr[i] = arr[i-1];
        }
        arr[pos] = val;
        size++;
    }

    printf("Kraen masiv: ");
    for(int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
    free(arr);
}

