/*列出两个景点之间所有可能的路径，并显示每条路径的具体信息
(道路类型区分：为机动车道和人行道设置不同权重，为驾车和步行的访客提供不同最优路径)*/
//参考题目:PXXXX 【搜索】带权图的两点间所有简单路径(chatgtp出的题)

char start_id[10], end_id[10];  
int mode;//模式
int *visit;//标记
long long sum;//总计路程
int Pathflag;//记录是否有路径
SPath Path;

/*函数声明*/
void Init_Path();
void DFSPath(int u, long long curlength);//DFS找路径
void PathPrint();//路径输出

/*主查询函数*/
void Inquire_road_sum(){
    while(1){
        end:
    printf("\n查询请按“1”\t退出请按“0”\n请选择：\n");
    int instruction;
    scanf("%d",&instruction);
    if(instruction==1){
    printf("请输入起点编号：");
    scanf("%s", start_id);
    
    printf("请输入终点编号：");
    scanf("%s", end_id);
    
    printf("选择驾车模式请按“1”\t选择步行模式请按“2”\n请选择：");
    scanf("%d", &mode);
    
    // 验证输入
    if(strlen(start_id) != 3 || strlen(end_id) != 3){
        printf("景点编号必须是3位数字！\n");
        return;
    }
    
    // 初始化路径查找
    Init_Path();
    
    // 开始DFS搜索
    int start_index = find_attraction_index(start_id);
    int end_index = find_attraction_index(end_id);
    
    if(start_index == -1 || end_index == -1){
        printf("起点或终点编号不存在！\n");
        free(visit);
        free(Path.path);
        free(Path.d);
        return;
    }
    
    // 检查图中是否有道路
    if(g->road_count == 0){
        printf("图中没有道路信息！\n");
        free(visit);
        free(Path.path);
        free(Path.d);
        return;
    }
    
    printf("开始搜索从 %s 到 %s 的路径...\n", start_id, end_id);
    
    // 将起点加入路径
    Path.path[0] = start_index;
    Path.path_size = 1;
    strcpy(Path.dir[0], "无");  // 起点方向设为"无"
    
    DFSPath(start_index, 0);
    
    if(!Pathflag){
        printf("没有找到从 %s 到 %s 的可行路径！\n", start_id, end_id);
    }
    
    // 释放内存
    free(visit);
    free(Path.path);
    free(Path.d);
}
    else if(instruction==0){
        return;
    }else{
        printf("你干嘛嘞！？\n");
        goto end;
    }
}
}

void Init_Path(){
    Path.path = (int*)malloc(sizeof(int) * MAX_ATTRACTIONS);
    Path.d = (int*)malloc(sizeof(int) * MAX_ATTRACTIONS);
    Path.path_size = 0;
    sum = 0;
    Pathflag = 0;
    
    // 初始化方向数组
    for(int i = 0; i < MAX_ATTRACTIONS; i++){
        Path.dir[i][0] = '\0';  // 设置为空字符串
    }
    
    visit = (int*)malloc(sizeof(int) * MAX_ATTRACTIONS);
    for(int i = 0; i < MAX_ATTRACTIONS; i++){
        visit[i] = 0;
    }
}

void DFSPath(int u, long long curlength){
    visit[u] = 1;
    
    // 调试信息
    // printf("访问节点：%s\n", g->attractions[u].Name);
    
    // 检查是否到达终点
    if(strcmp(g->attractions[u].ID, end_id) == 0){
        sum = curlength;
        printf("\n找到一条路径！\n");  
        PathPrint();//打印路径
        Pathflag = 1;
    }
    
    // 遍历所有邻接道路
    roadlink p = g->attractions[u].first_road;
    while(p){
        int v = find_attraction_index(p->End_ID);
        
        // 检查节点是否未访问且道路类型匹配模式
        if(v != -1 && visit[v] == 0 && inspect_mode(mode, p->Type) == 1){
            
            // 记录路径信息
            Path.path[Path.path_size] = v;
            Path.d[Path.path_size - 1] = p->Length;  // 存储从u到v的距离
            strcpy(Path.dir[Path.path_size], p->direction);  // 存储进入v的方向
            Path.path_size++;
            
            DFSPath(v, curlength + p->Length);// 递归搜索(关键节点)
            
            //当从 DFSPath(v, ...) 返回时，意味着关于v的所有可能性已经探索完毕。
            //为了不影响 while 循环下一次去尝试另一个邻接点（比如 w），你必须把v从路径中踢出去。
            Path.path_size--;// 回溯
        }
        p = p->next;
    }
    
    //u为起点的所有路径探索任务已经彻底完成。
    visit[u] = 0;// 回溯
}

//路径输出
void PathPrint(){
    printf("\n找到一条路径，总路程 %lld 米：\n", sum);
    printf("路径：");
    
    if(Path.path_size == 0) return;
    
    // 输出起点
    printf("%s", g->attractions[Path.path[0]].Name);
    
    // 输出后续路径
    for(int i = 1; i < Path.path_size; i++){
        char *action;
        
        if(i == 1){
            // 第一步，从起点（方向"无"）到第一个方向
            action = direction_q("无", Path.dir[i]);
        } else {
            // 后续步骤，从上一步的方向到当前方向
            action = direction_q(Path.dir[i-1], Path.dir[i]);
        }
        
        // Path.d[i-1] 存储的是从第i-1个节点到第i个节点的距离
        printf(" --%s %d米--> %s", 
               action, 
               Path.d[i-1], 
               g->attractions[Path.path[i]].Name);
    }
    printf("\n");
    
}