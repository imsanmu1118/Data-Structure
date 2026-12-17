#include <stdio.h>
#include <stdlib.h>

typedef char VertexType;
typedef int EdgeType;

#define MAXSIZE 100
#define MAX 0x7fffffff

typedef struct Mat_Graph {
  VertexType vexs[MAXSIZE];         // 顶点数组
  EdgeType arcs[MAXSIZE][MAXSIZE];  // 邻接矩阵
  int Vertex_num, Edge_num;         // 图的当前顶点数和边数
} Mat_Graph;

void creat_graph(Mat_Graph* G) {
  G->Vertex_num = 9;  // 顶点数
  G->Edge_num = 15;   // 边数
  G->vexs[0] = 'A';
  G->vexs[1] = 'B';
  G->vexs[2] = 'C';
  G->vexs[3] = 'D';
  G->vexs[4] = 'E';
  G->vexs[5] = 'F';
  G->vexs[6] = 'G';
  G->vexs[7] = 'H';
  G->vexs[8] = 'I';

  for (int i = 0; i < G->Vertex_num; i++) {
    for (int j = 0; j < G->Vertex_num; j++) {
      if (i == j) {
        G->arcs[i][j] = 0;  // 自环边权值为0
      } else {
        G->arcs[i][j] = MAX;  // 初始化邻接矩阵，表示无边
      }
    }
  }

  // A-B A-F
  G->arcs[0][1] = 10;
  G->arcs[0][5] = 11;

  // B-C B-G B-I
  G->arcs[1][2] = 18;
  G->arcs[1][6] = 16;
  G->arcs[1][8] = 12;

  // C-D C-I
  G->arcs[2][3] = 22;
  G->arcs[2][8] = 8;

  // D-E D-G D-H D-I
  G->arcs[3][4] = 20;
  G->arcs[3][6] = 24;
  G->arcs[3][7] = 16;
  G->arcs[3][8] = 21;

  // E-F E-H
  G->arcs[4][5] = 26;
  G->arcs[4][7] = 7;

  // F-G
  G->arcs[5][6] = 17;

  // G-H
  G->arcs[6][7] = 19;

  for (int i = 0; i < G->Vertex_num; i++) {
    for (int j = 0; j < G->Vertex_num; j++) {
      if (G->arcs[i][j] != MAX && G->arcs[i][j] != 0) {
        G->arcs[j][i] = G->arcs[i][j];  // 无向图，邻接矩阵对称
      }
    }
  }
}

void Prim(Mat_Graph* G, int start) {
  int lowcost[MAXSIZE];  // 存储每个顶点到生成树的最小权值
  int closest[MAXSIZE];  // 存储每个顶点在生成树中的最近顶点
  int i, j, k, min;

  // 初始化
  for (i = 0; i < G->Vertex_num; i++) {
    lowcost[i] = G->arcs[start][i];
    closest[i] = start;
  }
  lowcost[start] = 0;  // 将起始顶点加入生成树

  printf("Prim算法生成的最小生成树的边:\n");
  for (i = 1; i < G->Vertex_num; i++) {
    min = MAX;
    k = -1;
    for (j = 0; j < G->Vertex_num; j++) {
      // 找到不在生成树中的顶点中权值最小的顶点
      if (lowcost[j] != 0 && lowcost[j] < min) {
        min = lowcost[j];
        k = j;
      }
    }
    if (k != -1) {
      // 输出生成树的边
      printf("%c - %c : %d\n", G->vexs[closest[k]], G->vexs[k],
             G->arcs[closest[k]][k]);
      lowcost[k] = 0;  // 将顶点k加入生成树
      // 更新其他顶点到生成树的最小权值
      for (j = 0; j < G->Vertex_num; j++) {
        if (G->arcs[k][j] < lowcost[j]) {
          lowcost[j] = G->arcs[k][j];
          closest[j] = k;
        }
      }
    }
  }
}

int main() {
  Mat_Graph G;
  creat_graph(&G);
  Prim(&G, 0);  // 从顶点A开始生成最小生成树
  return 0;
}
