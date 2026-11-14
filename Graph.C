#include <stdio.h>
#include <stdlib.h>

typedef char VertexType;
typedef int EdgeType;

#define MAXSIZE 100

typedef struct Mat_Graph{
    VertexType vexs[MAXSIZE]; // 顶点数组
    EdgeType arcs[MAXSIZE][MAXSIZE]; // 邻接矩阵
    int Vertex_num, Edge_num; // 图的当前顶点数和边数
} Mat_Graph;

int visited[MAXSIZE]; // 访问标记数组

void creat_graph(Mat_Graph* G){
    G->Vertex_num = 9; // 顶点数
    G->Edge_num = 15; // 边数
    G->vexs[0] = 'A';
    G->vexs[1] = 'B';
    G->vexs[2] = 'C';
    G->vexs[3] = 'D';
    G->vexs[4] = 'E';
    G->vexs[5] = 'F';
    G->vexs[6] = 'G';
    G->vexs[7] = 'H';
    G->vexs[8] = 'I';

    for(int i = 0; i < G->Vertex_num; i++){
        for(int j = 0; j < G->Vertex_num; j++){
            G->arcs[i][j] = 0; // 初始化邻接矩阵
        }
    }

    //A-B A-F
    G->arcs[0][1] = 1;
    G->arcs[0][5] = 1;

    //B-C B-G B-I
    G->arcs[1][2] = 1;
    G->arcs[1][6] = 1;
    G->arcs[1][8] = 1;

    //C-D C-I
    G->arcs[2][3] = 1;
    G->arcs[2][8] = 1;

    //D-E D-G D-H D-I
    G->arcs[3][4] = 1;
    G->arcs[3][6] = 1;
    G->arcs[3][7] = 1;
    G->arcs[3][8] = 1;

    //E-F E-H
    G->arcs[4][5] = 1;
    G->arcs[4][7] = 1;

    //F-G
    G->arcs[5][6] = 1;

    //G-H
    G->arcs[6][7] = 1;

    for (int i = 0; i < G->Vertex_num; i++) {
        for (int j = 0; j < G->Vertex_num; j++) {
            if (G->arcs[i][j] == 1) {
                G->arcs[j][i] = 1; // 无向图，邻接矩阵对称
            }
        }
    }
}

void DFS(Mat_Graph* G, int v) {
    visited[v] = 1; // 标记顶点v已访问
    printf("%c ", G->vexs[v]); // 访问顶点v

    for (int i = 0; i < G->Vertex_num; i++) {
        if (G->arcs[v][i] == 1 && !visited[i]) { // 如果顶点i与顶点v相邻且未访问
            DFS(G, i); // 递归访问顶点i
        }
    }
}

int front = 0, rear = 0; // 队列的头尾指针
int queue[MAXSIZE]; // 队列数组

void BFS(Mat_Graph* G, int v) {
    visited[v] = 1; // 标记顶点v已访问
    printf("%c ", G->vexs[v]); // 访问顶点v
    queue[rear++] = v; // 将顶点v入队

    while (front != rear) { // 队列不为空
        int u = queue[front++]; // 出队一个顶点u

        for (int i = 0; i < G->Vertex_num; i++) {
            if (G->arcs[u][i] == 1 && !visited[i]) { // 如果顶点i与顶点u相邻且未访问
                visited[i] = 1; // 标记顶点i已访问
                printf("%c ", G->vexs[i]); // 访问顶点i
                queue[rear++] = i; // 将顶点i入队
            }
        }
    }
}

int main() {
    Mat_Graph G;
    creat_graph(&G);

    printf("深度优先遍历结果: ");
    for (int i = 0; i < G.Vertex_num; i++) {
        visited[i] = 0; // 初始化访问标记数组
    }

    DFS(&G, 0); // 从顶点0开始进行深度优先遍历

    printf("\n");

    printf("广度优先遍历结果: ");
    for (int i = 0; i < G.Vertex_num; i++) {
        visited[i] = 0; // 初始化访问标记数组
    }

    BFS(&G, 0); // 从顶点0开始进行广度优先遍历

    printf("\n");
    return 0;
}
