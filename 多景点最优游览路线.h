//多景点最优游览路线：给定一组景点（数量≥3），找到游览所有这些景点的最短路径（类似旅行商问题）
//参考:P10447 最短 Hamilton 路径

// 全局变量补充
int M;// 用户选定要游览的景点数
char ATT[MAX_ATTRACTIONS][20]; // 存储景点编号字符串
int IDX[MAX_ATTRACTIONS];// 存储景点在图中的索引
extern int mode;

//函数声明
int power2(int n);// 计算 2^n
int is_visited(int state, int i);// 检查状态 state 中第 i 位是否为 1 (模拟位运算)
int remove_city(int state, int i);// 将状态 state 中第 i 位从 1 变为 0
int Get_Shortest_Dist(int start_idx, int end_idx);/* 局部 Dijkstra：计算图中两点间的最短距离 */
void attractions_Optima();/* 核心 DP 函数：计算最优游览顺序并打印 */

/* 主查询函数 */
void Multiple_attractions_Optimal() {
    while (1) {
        printf("\n查询请按“1”\t退出请按“0”\n请选择：\n");
        int ins;
         scanf("%d", &ins);

        if (ins == 1) {
            printf("请输入要游览的景点总数(建议3-15个): ");
            scanf("%d", &M);
            if (M > MAX_ATTRACTIONS || M < 2) {
                printf("景点数量不合法！\n");
                continue;
            }

            for (int q = 0; q < M; q++) {
                printf("请输入第 %d 个景点编号: ", q + 1);
                scanf("%s", ATT[q]);
                IDX[q] = find_attraction_index(ATT[q]);
                if (IDX[q] == -1) {
                    printf("编号 %s 错误，请重新输入该点。\n", ATT[q]);
                    q--;
                }
            }

            printf("选择驾车模式请按“1”\t选择步行模式请按“2”\n请选择：");
            scanf("%d", &mode);

            attractions_Optima();
        } else if (ins == 0) {
            return;
        } else {
            printf("输入有误，请重试。\n");
        }
    }
}

// 计算 2^n
int power2(int n) {
    int result = 1;
    for (int i = 0; i < n; i++) result *= 2;
    return result;
}

// 检查状态 state 中第 i 位是否为 1 (模拟位运算)
int is_visited(int state, int i) {
    return (state / power2(i)) % 2;
}

// 将状态 state 中第 i 位从 1 变为 0
int remove_city(int state, int i) {
    return state - power2(i);
}

/* 局部 Dijkstra：计算图中两点间的最短距离 */
int Get_Shortest_Dist(int start_idx, int end_idx) { 
    Init_Path_2();//gemini排查错误牛逼
    if(start_idx == end_idx) return 0;
    
    // 假设这些数组已经分配好，只做重置
    for(int i = 0; i < g->attraction_count; i++) {
        dist[i] = 999999999;
        visit[i] = 0;
        pos[i] = -1;
    }
    heapSize = 0;

    Dijkstra(start_idx, end_idx);
    return (int)dist[end_idx];
}


/* 核心 DP 函数：计算最优游览顺序并打印 */
void attractions_Optima() {
    /*初始化*/ 
    int total_states = power2(M);
    // 动态分配 DP 数组和路径记录数组
    int **f = (int **)malloc(sizeof(int *) * total_states);//DP 数组
    int **parent = (int **)malloc(sizeof(int *) * total_states);//路径记录数组
    for (int i = 0; i < total_states; i++) {
        f[i] = (int *)malloc(sizeof(int) * M);
        parent[i] = (int *)malloc(sizeof(int) * M);
        for (int j = 0; j < M; j++) {
            f[i][j] = 1000000; 
            parent[i][j] = -1;//-1表示没有前驱
        }
    }
    //选定点之间的距离矩阵
    int **adj=(int**)malloc(sizeof(int*)*(M));
    for(int i=0;i<M;i++){
        adj[i]=(int*)malloc(sizeof(int)*(M));
    }
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            adj[i][j] = Get_Shortest_Dist(IDX[i], IDX[j]);//我这里使用之前的函数，每一次计算最短路径都是同一个驾驶模式，燃成灰了
        }
    }
    f[1][0] = 0; //起点（IDX[0]）

    /*状态转移*/
    for (int s = 1; s < total_states; s++) {//总状态
        for (int curr = 0; curr < M; curr++) {//每个状态最后一个位置
            if (!is_visited(s, curr)) continue;//判断是否在该状态
            int prev_s = remove_city(s, curr);//移除该位置寻找上一个状态
            if (prev_s == 0) continue;//如果移除后一个景点都不游览

            for (int prev = 0; prev < M; prev++) {
                if (is_visited(prev_s, prev)) {//判断是否已在状态
                    if (f[prev_s][prev] + adj[prev][curr] < f[s][curr]) {//判断通过pre到curr是不是更短
                        f[s][curr] = f[prev_s][prev] + adj[prev][curr];
                        parent[s][curr] = prev;//更新路径:该状态上一个节点
                    }
                }
            }
        }
    }

    /*找到游览完所有点的最短路及终点*/
    int min_total = 1000000;
    int last_node = -1;
    for (int i = 0; i < M; i++) {
        if (f[total_states - 1][i] < min_total) {//二进制111=2^4-1
            min_total = f[total_states - 1][i];//更新最短路径
            last_node = i;//更新最后一个节点
        }
    }

    if (last_node == -1 || min_total >= 1000000) {//无法到达
        printf("\n抱歉，部分景点间无法连通，无法规划路径。\n");
    } else {
        printf("\n================ 最优游览规划 ================\n");//AI给的界面真好
        printf("预计总行程长度：%d 米\n", min_total);
        
        // 路径回溯：这里我想用原来路径重建函数，但是我这里我不考虑方向
        int path[MAX_ATTRACTIONS];
        int s = total_states - 1;//二进制111=2^4-1
        int curr = last_node;
        for (int i = M - 1; i >= 0; i--) {
            path[i] = curr;                    // 记录当前位置
            
            if(i > 0) {  // 不是最后一个节点时才需要找前驱
                int prev = parent[s][curr];     // 获取前一个节点
                s = remove_city(s, curr);       // 从状态中移除当前节点
                curr = prev;                     // 更新curr为前一个节点
            }
        }

        // 打印结果
        printf("建议游览顺序：");
        for (int i = 0; i < M; i++) {
            printf("%s", g->attractions[IDX[path[i]]].Name);
            if (i < M - 1) printf(" -> ");
        }
    }

    // 释放 DP 数组
    for (int i = 0; i < total_states; i++) {
        free(f[i]); free(parent[i]);
    }
    free(f); free(parent);
    
    // 释放adj
    for (int i = 0; i < M; i++) free(adj[i]);
    free(adj);
}

