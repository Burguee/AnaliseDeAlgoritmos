#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LIMITE_TEMPO 18000000  // 5 horas em ms

// ---------- Algoritmos ----------
void bubbleSort(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (v[j] > v[j + 1]) {
                int temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
}

void selectionSort(int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (v[j] < v[min]) min = j;
        int temp = v[i]; v[i] = v[min]; v[min] = temp;
    }
}

void insertionSort(int v[], int n) {
    for (int i = 1; i < n; i++) {
        int key = v[i], j = i - 1;
        while (j >= 0 && v[j] > key) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;
    }
}

void merge(int v[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = v[l + i];
    for (int j = 0; j < n2; j++) R[j] = v[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) v[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
    free(L); free(R);
}

void mergeSort(int v[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(v, l, m);
        mergeSort(v, m + 1, r);
        merge(v, l, m, r);
    }
}

int partition(int v[], int low, int high) {
    int pivot = v[high], i = low - 1;
    for (int j = low; j < high; j++) {
        if (v[j] <= pivot) {
            i++;
            int temp = v[i]; v[i] = v[j]; v[j] = temp;
        }
    }
    int temp = v[i + 1]; v[i + 1] = v[high]; v[high] = temp;
    return i + 1;
}

void quickSort(int v[], int low, int high) {
    if (low < high) {
        int pi = partition(v, low, high);
        quickSort(v, low, pi - 1);
        quickSort(v, pi + 1, high);
    }
}

void countingSort(int v[], int n) {
    int max = v[0];
    for (int i = 1; i < n; i++) if (v[i] > max) max = v[i];
    int *count = calloc(max + 1, sizeof(int));
    int *output = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) count[v[i]]++;
    for (int i = 1; i <= max; i++) count[i] += count[i - 1];
    for (int i = n - 1; i >= 0; i--) output[count[v[i]] - 1] = v[i], count[v[i]]--;
    for (int i = 0; i < n; i++) v[i] = output[i];
    free(count); free(output);
}

void insertionSortAux(int v[], int n) {
    for (int i = 1; i < n; i++) {
        int key = v[i], j = i - 1;
        while (j >= 0 && v[j] > key) {
            v[j + 1] = v[j]; j--;
        }
        v[j + 1] = key;
    }
}

void bucketSort(int v[], int n) {
    int max = v[0];
    for (int i = 1; i < n; i++) if (v[i] > max) max = v[i];
    int bucketCount = n / 10 + 1;
    int **buckets = malloc(bucketCount * sizeof(int*));
    int *sizes = calloc(bucketCount, sizeof(int));
    for (int i = 0; i < bucketCount; i++) buckets[i] = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        int idx = ((long long)v[i] * bucketCount) / (max+1);
        buckets[idx][sizes[idx]++] = v[i];
    }
    int k = 0;
    for (int i = 0; i < bucketCount; i++) {
        insertionSortAux(buckets[i], sizes[i]);
        for (int j = 0; j < sizes[i]; j++) v[k++] = buckets[i][j];
        free(buckets[i]);
    }
    free(buckets); free(sizes);
}

// ---------- Utilidades ----------
int* gerarVetor(int n) {
    int *v = malloc(n * sizeof(int));
    if (!v) { printf("Erro de memória!\n"); exit(1); }
    for (int i = 0; i < n; i++) v[i] = rand() % n;
    return v;
}

unsigned long medirTempo(void (*func)(int*, int), int *v, int n) {
    clock_t ini = clock();
    func(v, n);
    clock_t fim = clock();
    return (fim - ini) * 1000 / CLOCKS_PER_SEC;
}

// Wrappers
void wrapper_merge(int *v, int n) { mergeSort(v, 0, n-1); }
void wrapper_quick(int *v, int n) { quickSort(v, 0, n-1); }

// ---------- Main ----------
int main() {
    srand(time(NULL));
    FILE *arq = fopen("resultados.txt", "w");
    if (!arq) { printf("Erro ao criar arquivo!\n"); return 1; }

    const char* nomes[] = {
        "BubbleSort", "SelectionSort", "InsertionSort",
        "MergeSort", "QuickSort", "CountingSort", "BucketSort"
    };
    void (*funcoes[])(int*,int) = {
        bubbleSort, selectionSort, insertionSort,
        wrapper_merge, wrapper_quick, countingSort, bucketSort
    };

    int ativo[7]; for (int i = 0; i < 7; i++) ativo[i] = 1;

    int tamanhos_fixos[] = {10, 100, 1000, 5000, 10000, 50000, 100000};
    int qtd_fixos = sizeof(tamanhos_fixos) / sizeof(tamanhos_fixos[0]);

    for (int t = 0; t < qtd_fixos; t++) {
        int n = tamanhos_fixos[t];
        fprintf(arq, "\nN = %d\n", n);
        printf("\n=== N = %d ===\n", n);

        for (int i = 0; i < 7; i++) {
            if (!ativo[i]) {
                fprintf(arq, "%s: ignorado (já excedeu o limite)\n", nomes[i]);
                printf("%s: ignorado\n", nomes[i]);
                continue;
            }

            int *v = gerarVetor(n);
            unsigned long tempo = medirTempo(funcoes[i], v, n);
            free(v);

            if (tempo > LIMITE_TEMPO) {
                ativo[i] = 0;
                fprintf(arq, "%s: limite excedido (> %d ms)\n", nomes[i], LIMITE_TEMPO);
                printf("%s: limite excedido\n", nomes[i]);
            } else {
                fprintf(arq, "%s: %lu ms\n", nomes[i], tempo);
                printf("%s: %lu ms\n", nomes[i], tempo);
            }
        }
        fflush(arq);
    }

    for (int n = 200000; ; n *= 2) {
        int todos_inativos = 1;
        fprintf(arq, "\nN = %d\n", n);
        printf("\n=== N = %d ===\n", n);

        for (int i = 0; i < 7; i++) {
            if (!ativo[i]) {
                fprintf(arq, "%s: ignorado (já excedeu o limite)\n", nomes[i]);
                printf("%s: ignorado\n", nomes[i]);
                continue;
            }

            int *v = gerarVetor(n);
            unsigned long tempo = medirTempo(funcoes[i], v, n);
            free(v);

            if (tempo > LIMITE_TEMPO) {
                ativo[i] = 0;
                fprintf(arq, "%s: limite excedido (> %d ms)\n", nomes[i], LIMITE_TEMPO);
                printf("%s: limite excedido\n", nomes[i]);
            } else {
                fprintf(arq, "%s: %lu ms\n", nomes[i], tempo);
                printf("%s: %lu ms\n", nomes[i], tempo);
            }
        }

        for (int i = 0; i < 7; i++) if (ativo[i]) todos_inativos = 0;
        if (todos_inativos) {
            fprintf(arq, "\nTodos os algoritmos encerrados.\n");
            printf("\nTodos os algoritmos encerrados.\n");
            break;
        }

        fflush(arq);
    }

    fclose(arq);
    return 0;
}
