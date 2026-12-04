#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define INF INT_MAX

/*  Очередь  */
typedef struct {
    int* items;
    int front, rear, capacity;
} Queue;

void initQueue(Queue* q, int capacity) {
    q->items = (int*)malloc(capacity * sizeof(int));
    q->front = q->rear = -1;
    q->capacity = capacity;
}

void freeQueue(Queue* q) { free(q->items); }
int isEmpty(Queue* q) { return q->front == -1; }

//добавление элемента в конец очереди
void enqueue(Queue* q, int value) {
    if (q->rear == q->capacity - 1) return;
    if (q->front == -1) q->front = 0;
    q->items[++q->rear] = value; /* увеличиваем конец и кладем значение */
}

//извлечение элемента из начала
int dequeue(Queue* q) {
    if (isEmpty(q)) return -1;
    int item = q->items[q->front++];
    if (q->front > q->rear) q->front = q->rear = -1;
    return item;
}

// Граф  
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
    int targetEdges = minEdges + rand() % (maxEdges - minEdges + 1); /* случаный диапазон */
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

/*  Вывод  */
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

/*  BFSD */
void BFSD(int** graph, int n, int v, int* DIST) {
    Queue q;
    initQueue(&q, n);

    for (int i = 0; i < n; i++) DIST[i] = -1; //не посещены

    //кладем старт и расстояние
    enqueue(&q, v);
    DIST[v] = 0;

    printf("Порядок обхода: ");
    while (!isEmpty(&q)) {
        int current = dequeue(&q);
        printf("%d ", current);

        for (int i = 0; i < n; i++) {
            if (graph[current][i] > 0 && DIST[i] == -1) {
                enqueue(&q, i);
                DIST[i] = DIST[current] + graph[current][i];
            }
        }
    }
    printf("\n");
    freeQueue(&q);
}

void printDistances(int* distances, int n, int start) {
    printf("Расстояния от вершины %d:\n", start);
    for (int i = 0; i < n; i++) {
        if (distances[i] == -1) printf("До вершины %d: недостижима\n", i);
        else                    printf("До вершины %d: %d\n", i, distances[i]);
    }
    printf("\n");
}

/*  Анализ: эксцентриситеты, радиус, диаметр, центр, периферия  */
void analyzeGraph(int** graph, int n) {
    int* ecc = (int*)malloc(n * sizeof(int));
    int* dist = (int*)malloc(n * sizeof(int));

    for (int v = 0; v < n; v++) {
        BFSD(graph, n, v, dist);          /* считаем расстояния от v */
        int e = 0;
        for (int i = 0; i < n; i++) {
            if (i == v) continue;
            if (dist[i] == -1) { e = -1; break; }   /* недостижима — граф несвязный */
            if (dist[i] > e) e = dist[i]; /* копим максимум */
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
    free(dist);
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

    int n = safeInputInt("Количество вершин (1-50): ", 1, 50);
    int startVertex = safeInputInt("Стартовая вершина: ", 0, n - 1);

    int isWeighted = 1;

    /*  НЕОРИЕНТИРОВАННЫЙ  */
    printf("\n НЕОРИЕНТИРОВАННЫЙ ВЗВЕШЕННЫЙ ГРАФ \n");
    printf("Количество вершин: %d, стартовая вершина: %d\n", n, startVertex);

    int** gUndir = createGraph(n);
    int* distUndir = (int*)malloc(n * sizeof(int));
    generateGraph(gUndir, n, isWeighted, 0);
    printMatrix(gUndir, n);

    BFSD(gUndir, n, startVertex, distUndir);
    printDistances(distUndir, n, startVertex);
    analyzeGraph(gUndir, n);

    /*  ОРИЕНТИРОВАННЫЙ  */
    printf("\n ОРИЕНТИРОВАННЫЙ ВЗВЕШЕННЫЙ ГРАФ \n");
    printf("Количество вершин: %d, стартовая вершина: %d\n", n, startVertex);

    int** gDir = createGraph(n);
    int* distDir = (int*)malloc(n * sizeof(int));
    generateGraph(gDir, n, isWeighted, 1);
    printMatrix(gDir, n);

    BFSD(gDir, n, startVertex, distDir);
    printDistances(distDir, n, startVertex);
    analyzeGraph(gDir, n);

    /*  Освобождение  */
    free(distUndir);
    free(distDir);
    freeGraph(gUndir, n);
    freeGraph(gDir, n);

    getchar();
    return 0;
}