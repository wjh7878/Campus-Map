//参考题目：P4779 【模板】单源最短路径（标准版）

/* 全局变量定义补充 */
long long *dist;//到起点的距离
int *pre_node;      // 前驱节点索引
char pre_dir[MAX_ATTRACTIONS][10];  // 从前驱到当前节点的方向
int edge_len[MAX_ATTRACTIONS];      // 从前驱到当前节点的边长

typedef struct HeapNode{//优先队列使用堆排序
    int index;      // 该景点数组索引
    int dist;       // 该顶点当前到源点的距离
} HeapNode;

HeapNode *heap;     // 最小堆
int heapSize;       // 堆大小
int *pos;           // pos[v] = v在堆中的位置，-1表示不在堆中

/* 函数声明 */
void Init_Path_2();
void Dijkstra(int start_index, int end_index);
void pushHeap(int v, int d);
HeapNode popHeap();
void heapifyUp(int idx);//上浮
void heapifyDown(int idx);//下坠
void updateKey(int v, int newDist);//更新堆
void RebuildPath(int start_index, int end_index);//重建路径
void Free_Path_2();//释放空间

// 主查询函数
void Inquire_road_min() {
    while(1) {
        printf("\n查询最短路径请按“1”\t退出请按“0”\n请选择：");
        int instruction;
        scanf("%d", &instruction);
        
        if(instruction == 1) {
            printf("请输入起点编号：");
            scanf("%s", start_id);
            
            printf("请输入终点编号：");
            scanf("%s", end_id);
            
            printf("选择驾车模式请按“1”\t选择步行模式请按“2”\n请选择：");
            scanf("%d", &mode);
            
            // 验证输入
            if(strlen(start_id) != 3 || strlen(end_id) != 3) {
                printf("景点编号必须是3位数字！\n");
                continue;
            }
            
            // 寻找数组索引
            int start_index = find_attraction_index(start_id);
            int end_index = find_attraction_index(end_id);

            if(start_index == -1 || end_index == -1) {
                printf("起点或终点编号不存在！\n");
                continue;
            }
            
            // 检查图中是否有道路
            if(g->road_count == 0) {
                printf("图中没有道路信息！\n");
                continue;
            }
            
            printf("开始生成从 %s (%s) 到 %s (%s) 的最佳路径...\n", 
                   start_id, g->attractions[start_index].Name,
                   end_id, g->attractions[end_index].Name);
            
            // 初始化
            Init_Path_2();
            
            // 执行Dijkstra算法
            Dijkstra(start_index, end_index);
            
            // 重建路径
            RebuildPath(start_index, end_index);
            
            // 输出路径
            if(Pathflag) {
                printf("\n最短距离：%lld 米\n", sum);
                PathPrint();
            } else {
                printf("没有找到从 %s 到 %s 的可行路径！\n", start_id, end_id);
            }
            
            // 释放内存
            Free_Path_2();
            
        } else if(instruction == 0) {
            return;
        } else {
            printf("无效输入！\n");
        }
    }
}

// 分配空间并初始化
void Init_Path_2() {
    // 初始化路径
    Path.path = (int*)malloc(sizeof(int) * MAX_ATTRACTIONS);
    Path.d = (int*)malloc(sizeof(int) * MAX_ATTRACTIONS);
    Path.path_size = 0;
    Pathflag = 0;
    sum = 0;

    dist = (long long*)malloc(sizeof(long long) * (g->attraction_count + 1));// 初始化dist数组
    
    visit = (int*)malloc(sizeof(int) * (g->attraction_count + 1));// 初始化visit数组
    
    pos = (int*)malloc(sizeof(int) * (g->attraction_count + 1));// 初始化pos数组

    pre_node = (int*)malloc(sizeof(int) * (g->attraction_count + 1));// 初始化前驱数组

    for(int i = 0; i < g->attraction_count; i++) {
        dist[i] = 999999999;  // 用较大的数初始化
        pos[i] = -1;
        visit[i] = 0;
        pre_node[i] = -1;
        Path.dir[i][0] = '\0';
        pre_dir[i][0] = '\0';
        edge_len[i] = 0;
    }

    // 初始化堆数组
    heap = (HeapNode*)malloc(sizeof(HeapNode) * (g->attraction_count + 1));
    heapSize = 0;
}

// 释放内存
void Free_Path_2() {
    if(visit) free(visit);
    if(dist) free(dist);
    if(pos) free(pos);
    if(heap) free(heap);
    if(Path.path) free(Path.path);
    if(Path.d) free(Path.d);
    if(pre_node) free(pre_node);
}

// 重建路径函数:
//Dijkstra 只管“算”，RebuildPath 负责“画”(ai总结到位)
//顺着这些前驱指针，从终点逆流而上直到起点，把这条线串起来，存入 Path.path 数组中，供 PathPrint() 函数打印出具体的导航指令。
void RebuildPath(int start_index, int end_index) {
    if(pre_node[end_index] == -1 && start_index != end_index) {
        Pathflag = 0;
        return;
    }
    
    if(start_index == end_index) {
        Path.path[0] = start_index;
        strcpy(Path.dir[0], "无");
        Path.path_size = 1;
        Pathflag = 1;
        return;
    }
    
    // 从终点回溯到起点(后进先出符合栈)
    int stack[MAX_ATTRACTIONS];//结点
    char dir_stack[MAX_ATTRACTIONS][10];//方向
    int len_stack[MAX_ATTRACTIONS];//距离
    int top = 0;//栈顶
    
    int current = end_index;//当前节点
    while(current != start_index) {
        if(pre_node[current] == -1) {//没找到
            Pathflag = 0;
            return;
        }
        stack[top] = current;
        strcpy(dir_stack[top], pre_dir[current]);
        len_stack[top] = edge_len[current];
        sum = edge_len[current]+sum;
        current = pre_node[current];
        top++;
    }
    
    // 添加起点
    Path.path[0] = start_index;
    strcpy(Path.dir[0], "无");
    
    // 将栈中的路径反转回正常顺序
    for(int i = 0; i < top; i++) {
        Path.path[i + 1] = stack[top - 1 - i];
        strcpy(Path.dir[i + 1], dir_stack[top - 1 - i]);
        Path.d[i] = len_stack[top - 1 - i];
    }
    
    Path.path_size = top + 1;
    Pathflag = 1;
}

// 最短路径算法
void Dijkstra(int start_index, int end_index) {
    dist[start_index] = 0;
    pushHeap(start_index, 0);
    
    while(heapSize) {
        //每次都选择当前距离起点最近的那个点u，并以此为跳板去刷新它周围点的距离
        HeapNode minNode = popHeap();
        int u = minNode.index;
        
        // 如果已经访问过，跳过
        if(visit[u]) continue;
        visit[u] = 1;
        
        // 如果已经找到终点，可以提前退出
        if(u == end_index) {
            break;
        }
        
        // 检查从u出发的所有边
        roadlink p = g->attractions[u].first_road;
        while(p) {
            int v = find_attraction_index(p->End_ID);
            int w = p->Length;
            
            // 检查是否满足模式要求且未访问
            if(!visit[v] && inspect_mode(mode, p->Type) == 1) {
                if(dist[u] + w < dist[v]) {//是不是更短
                    dist[v] = dist[u] + w;
                    
                    // 记录前驱信息(方便寻找路径)
                    pre_node[v] = u;//结点
                    strcpy(pre_dir[v], p->direction);//存储前一个方向
                    edge_len[v] = w;//距离
                    
                    updateKey(v, dist[v]);
                }
            }
            p = p->next;
        }
    }
}

// 入堆
void pushHeap(int v, int d) {
    if(pos[v] != -1) {
        updateKey(v, d);
        return;
    }
    heapSize++;
    heap[heapSize].index = v;
    heap[heapSize].dist = d;
    pos[v] = heapSize;
    heapifyUp(heapSize);
}

// 出堆
HeapNode popHeap() {
    HeapNode ret;
    ret.index = -1;
    ret.dist = 999999999;
    
    if(heapSize <= 0) return ret;
    
    ret = heap[1];//堆顶为最小
    pos[ret.index] = -1;
    heap[1] = heap[heapSize];//堆尾到堆顶位置,要下坠
    heapSize--;
    
    if(heapSize) {
        pos[heap[1].index] = 1;
        heapifyDown(1);
    }
    return ret;
}

// 上浮
void heapifyUp(int idx) {
    while(idx > 1) {
        int parent = idx / 2;
        if(heap[parent].dist <= heap[idx].dist) break;//父是否比儿小
        
        // 交换结构体变量
        HeapNode temp = heap[parent];
        heap[parent] = heap[idx];
        heap[idx] = temp;

        // 更新位置数组
        pos[heap[parent].index] = parent;
        pos[heap[idx].index] = idx;

        idx = parent;//上浮
    }
}

// 下坠
void heapifyDown(int idx) {
    while(idx * 2 <= heapSize) {//在堆中
        int child = idx * 2;
        if(child + 1 <= heapSize && heap[child + 1].dist < heap[child].dist)//左右儿子选择更小的
            child++;
        
        if(heap[idx].dist <= heap[child].dist) break;
        
        // 交换
        HeapNode temp = heap[child];
        heap[child] = heap[idx];
        heap[idx] = temp;

        // 更新位置数组
        pos[heap[child].index] = child;
        pos[heap[idx].index] = idx;

        idx = child;
    }
}

// 更新最短路径
void updateKey(int v, int newDist) {
    int idx = pos[v];
    if(idx == -1) {//不在堆中
        pushHeap(v, newDist);
    } else {
        heap[idx].dist = newDist;
        heapifyUp(idx);  // Dijkstra中newDist一定比oldDist小，所以只需上浮
    }
}

