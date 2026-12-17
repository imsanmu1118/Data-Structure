#include <stdio.h>
#include <stdlib.h>

typedef char VertexType;
typedef int EdgeType;

#define MAXSIZE 100
#define MAXEDGE 200
#define MAX 0x7fffffff

typedef struct Mat_Graph {
  VertexType vexs[MAXSIZE];         // 顶点数组
  EdgeType arcs[MAXSIZE][MAXSIZE];  // 邻接矩阵
  int Vertex_num, Edge_num;         // 图的当前顶点数和边数
} Mat_Graph;

typedef struct Edge {
  int begin;   // 边的起点
  int end;     // 边的终点
  int weight;  // 边的权值
} Edge;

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
  G->arcs[3][8] = 14;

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

void swap(Edge* edges, int i, int j) {
  int temp_begin = edges[i].begin;
  int temp_end = edges[i].end;
  int temp_weight = edges[i].weight;

  edges[i].begin = edges[j].begin;
  edges[i].end = edges[j].end;
  edges[i].weight = edges[j].weight;

  edges[j].begin = temp_begin;
  edges[j].end = temp_end;
  edges[j].weight = temp_weight;
}

void sort_edges(Edge* edges, int edge_num) {
  for (int i = 0; i < edge_num - 1; i++) {
    for (int j = i + 1; j < edge_num; j++) {
      if (edges[i].weight > edges[j].weight) {
        swap(edges, i, j);
      }
    }
  }
}

// 查找顶点的根节点
int find(int* parent, int vertex) {
  while (parent[vertex] > 0) {
    vertex = parent[vertex];
  }
  return vertex;
}

void Kruskal(Mat_Graph* G) {
  Edge edges[MAXEDGE];
  int edge_count = 0;

  // 将邻接矩阵中的边存储到边数组中
  for (int i = 0; i < G->Vertex_num; i++) {
    for (int j = i + 1; j < G->Vertex_num; j++) {
      if (G->arcs[i][j] != MAX && G->arcs[i][j] != 0) {
        edges[edge_count].begin = i;
        edges[edge_count].end = j;
        edges[edge_count].weight = G->arcs[i][j];
        edge_count++;
      }
    }
  }

  // 对边按权值进行排序
  sort_edges(edges, edge_count);

  int parent[MAXSIZE] = {0};  // 初始化父节点数组
  int mst_weight = 0;         // 最小生成树的总权值

  printf("Kruskal算法生成的最小生成树的边:\n");
  for (int i = 0; i < edge_count; i++) {
    int root_begin = find(parent, edges[i].begin);
    int root_end = find(parent, edges[i].end);

    // 如果两个顶点的根节点不同，则加入最小生成树
    if (root_begin != root_end) {
      parent[root_begin] = root_end;  // 合并两个集合
      mst_weight += edges[i].weight;
      printf("%c - %c : %d\n", G->vexs[edges[i].begin], G->vexs[edges[i].end],
             edges[i].weight);
    }
  }

  printf("最小生成树的总权值: %d\n", mst_weight);
}

int main() {
  Mat_Graph G;
  creat_graph(&G);
  Kruskal(&G);  // 执行Kruskal算法
  return 0;
}
