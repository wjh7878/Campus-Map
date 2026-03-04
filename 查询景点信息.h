/*根据景点名称或编号，显示该景点的详细信息*/
void Inquire_attraction(){
    printf("查询景点信息请输入“attraction”  查询道路信息请输入“road”    退出请输入“我不查了”\n\n");
    char str[20];
    int running = 1;  // 控制主循环
    
    while(running && scanf("%s", str) == 1){
        // 查询景点信息
        if(strcmp(str, "attraction") == 0){
            printf("请写入景点编号（输入exit退出）: \n");
            char id[10];
            int querying = 1;  // 控制景点查询循环
            
            while(querying && scanf("%s", id) == 1) {
                if(strcmp(id, "exit") == 0) {
                    printf("\n");
                    printf("查询景点信息请输入“attraction”  查询道路信息请输入“road”    退出请输入“我不查了”\n\n");
                    querying = 0;  // 退出景点查询循环
                } else {
                    // 查找景点索引 
                    int index = find_attraction_index(id);  
                    
                    if(index != -1) {
                        printf("%s: %s\n", g->attractions[index].Name, g->attractions[index].Introduction);
                    } else {
                        printf("未找到编号为 %s 的景点！\n", id);
                    }
                    
                    if(querying) {  // 只有在还在查询状态时才显示提示
                        printf("请输入下一个景点编号（输入exit退出）: \n");
                    }
                }
            }
        }

        // 查询道路信息
        else if(strcmp(str, "road") == 0){
            printf("请输入起点和终点编号（输入exit exit退出）：\n");
            char start[10], end[10];  // 放大缓冲区
            int road_querying = 1;  // 控制道路查询循环
            
            while(road_querying && scanf("%s", start) == 1) {
                // 检查第一个输入是否是exit
                if(strcmp(start, "exit") == 0) {
                    scanf("%s", end);  // 读取第二个exit
                    if(strcmp(end, "exit") == 0) {
                        printf("\n");
                        printf("查询景点信息请输入“attraction”  查询道路信息请输入“road”    退出请输入“我不查了”\n\n");
                        road_querying = 0;  // 退出道路查询循环
                        break;
                    } else {
                        printf("退出请输入 exit exit！\n");
                        printf("请输入起点和终点编号（输入exit exit退出）：\n");
                        continue;
                    }
                }
                
                // 读取终点编号
                scanf("%s", end);
                
                // 验证输入是否有效（应该是3位数字）
                int valid = 1;
                for(int i = 0; start[i] != '\0'; i++) {
                    if(start[i] < '0' || start[i] > '9') valid = 0;
                }
                for(int i = 0; end[i] != '\0'; i++) {
                    if(end[i] < '0' || end[i] > '9') valid = 0;
                }
                
                if(!valid || strlen(start) != 3 || strlen(end) != 3) {
                    printf("无效的景点编号！请输入3位数字\n");
                    printf("请输入下一个起点和终点编号（输入exit exit退出）：\n");
                    continue;
                }
                
                roadlink temp = NULL;
                // 查找道路
                for (int i = 0; i < g->attraction_count && temp == NULL; i++) {
                    roadlink current = g->attractions[i].first_road;
                    while (current != NULL && temp == NULL) {
                        if (strcmp(current->Start_ID, start) == 0 && 
                            strcmp(current->End_ID, end) == 0) {
                            temp = current;
                        }
                        current = current->next;
                    }
                }
                
                if(temp != NULL) {
                    printf("%s---%s 长度：%d 道路类型：%s 方向(起点相对于终点)：%s\n", 
                           temp->Start_ID, temp->End_ID, temp->Length, temp->Type, temp->direction);
                } else {
                    printf("未找到%s到%s的道路\n", start, end);
                }
                
                printf("请输入下一个起点和终点编号（输入exit exit退出）：\n");
            }
        }

        // 退出主循环
        else if(strcmp(str, "我不查了") == 0) {
            running = 0;  // 退出主循环
        }

        // 无效输入
        else {
            printf("What are you 弄啥嘞？\n");
            printf("查询景点信息请输入“attraction”  查询道路信息请输入“road”    退出请输入“我不查了”\n\n");
        }
    }
    return;
}