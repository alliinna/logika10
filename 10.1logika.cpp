#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define INF INT_MAX

/* Граф  */
int** createGraph(int n) {
    int** graph = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        graph[i] = (int*)calloc(n, sizeof(int));
    return graph;
}

void freeGraph(int** graph, int n) {
    for (int i = 0; i < n; i++) free(graph[i]);
    free(graph);
}

/*  Генерация  */
void generateGraph(int** graph, int n, int isWeighted, int isDirected) {
    int minEdges = n - 1;
    int maxEdges = isDirected ? n * (n - 1) : n * (n - 1) / 2;
    int targetEdges = minEdges + rand() % (maxEdges - minEdges + 1);
    int edgesAdded = 0;

    /* остовное дерево для связности */
    for (int i = 1; i < n; i++) {
        int j = rand() % i;
        int w = isWeighted ? (rand() % 9 + 1) : 1;
        if (isDirected) {
            if (rand() % 2 == 0) graph[i][j] = w;
            else                 graph[j][i] = w;
        }
        else {
            graph[i][j] = w;
            graph[j][i] = w;
        }
        edgesAdded++;
    }

    while (edgesAdded < targetEdges) {
        int i = rand() % n;
        int j = rand() % n;
        if (i == j || graph[i][j] != 0) continue;
        int w = isWeighted ? (rand() % 9 + 1) : 1;
        graph[i][j] = w;
        if (!isDirected) graph[j][i] = w;
        edgesAdded++;
    }
}

/*  Вывод матрицы смежности  */
void printMatrix(int** graph, int n) {
    printf("Матрица смежности:\n   ");
    for (int i = 0; i < n; i++) printf("%3d", i);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%3d", i);
        for (int j = 0; j < n; j++) printf("%3d", graph[i][j]);
        printf("\n");
    }
    printf("\n");
}

/* Вычисление матрицы кратчайших расстояний (Алгоритм Флойда-Уоршелла) */
void computeDistanceMatrix(int** graph, int n, int** dist) {
    // Инициализация матрицы расстояний
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) dist[i][j] = 0;
            else if (graph[i][j] != 0) dist[i][j] = graph[i][j];
            else dist[i][j] = INF;
        }
    }

    // Сам алгоритм Флойда-Уоршелла
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
}

/* Вывод матрицы расстояний */
void printDistanceMatrix(int** dist, int n) {
    printf("Матрица расстояний:\n   ");
    for (int i = 0; i < n; i++) printf("%3d", i);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%3d", i);
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF) printf("  -"); // - означает недостижимость
            else printf("%3d", dist[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/*  Анализ: эксцентриситеты, радиус, диаметр, центр, периферия  */
void analyzeGraph(int** dist, int n) {
    int* ecc = (int*)malloc(n * sizeof(int));

    for (int v = 0; v < n; v++) {
        int e = 0;
        for (int i = 0; i < n; i++) {
            if (i == v) continue;
            if (dist[v][i] == INF) { e = -1; break; }   /* недостижима — граф несвязный */
            if (dist[v][i] > e) e = dist[v][i];
        }
        ecc[v] = e;
    }

    printf("Эксцентриситеты вершин:\n");
    for (int i = 0; i < n; i++) {
        if (ecc[i] == -1) printf("Вершина %d: недостижимы другие вершины\n", i);
        else              printf("Вершина %d: %d\n", i, ecc[i]);
    }
    printf("\n");

    int radius = INF, diameter = -1;
    for (int i = 0; i < n; i++) {
        if (ecc[i] == -1) continue;
        if (ecc[i] < radius) radius = ecc[i];
        if (ecc[i] > diameter) diameter = ecc[i];
    }

    if (radius == INF) {
        printf("Граф не связный — невозможно определить радиус и диаметр\n");
    }
    else {
        printf("Радиус графа: %d\n", radius);
        printf("Диаметр графа: %d\n", diameter);

        printf("Центральные вершины: ");
        for (int i = 0; i < n; i++)
            if (ecc[i] == radius) printf("%d ", i);
        printf("\n");

        printf("Периферийные вершины: ");
        for (int i = 0; i < n; i++)
            if (ecc[i] == diameter) printf("%d ", i);
        printf("\n");
    }

    free(ecc);
}

int safeInputInt(const char* prompt, int minValue, int maxValue) {
    char buffer[100];
    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) continue;

        int len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[--len] = '\0';
        if (len == 0) { printf("Ошибка: пустой ввод!\n"); continue; }

        int ok = 1;
        for (int i = 0; i < len; i++)
            if (!isdigit(buffer[i])) { ok = 0; break; }
        if (!ok) { printf("Ошибка: введите только цифры!\n"); continue; }

        int val = atoi(buffer);
        if (val < minValue || val > maxValue) {
            printf("Ошибка: введите число от %d до %d!\n", minValue, maxValue);
            continue;
        }
        return val;
    }
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    // Запрашиваем количество вершин
    int n = safeInputInt("Количество вершин (1-50): ", 1, 50);

    // Запрашиваем ориентированность
    int isDirected = safeInputInt("Тип графа (0 - неориентированный, 1 - ориентированный): ", 0, 1);
    int isWeighted = safeInputInt("Взвешенность графа (0 - невзвешенныйб 1 - взвешенный): ", 0, 1);

    printf("Количество вершин: %d, Тип: %s\n\n", n, isDirected ? "Ориентированный" : "Неориентированный");
    printf("Вес: %s\n\n", isWeighted ? "Взвешенный" : "Невзвешенный");

    // Создаем граф и матрицу расстояний
    int** g = createGraph(n);
    int** dist = createGraph(n);

    // Генерируем и выводим граф
    generateGraph(g, n, isWeighted, isDirected);
    printMatrix(g, n);

    // Считаем и выводим матрицу расстояний
    computeDistanceMatrix(g, n, dist);
    printDistanceMatrix(dist, n);

    // Выводим анализ графа на основе матрицы расстояний
    analyzeGraph(dist, n);

    // Освобождение памяти
    freeGraph(g, n);
    freeGraph(dist, n);

    getchar();
    return 0;
}