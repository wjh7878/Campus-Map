/*支持增加、删除、更新景点信息；增加、删除、更新道路信息*/

/*函数声明*/
void updata_attractions_to_file();//更新景点信息：把图加载到csv
int delete_attractions_from_gragh(char *id);//删除景点信息
char *new_id();//生成新编号
void current_attractions();//显示当前景点信息

int inspect_road(const char *start_id,const char *end_id,int length,const char *direction);//检查道路信息
int delete_roads_from_gragh(char *start_id,char *end_id);//删除道路信息
void updata_roads_to_file();//更新道路信息：把图加载到csv
void current_roads();//显示当前道路信息

void Maintain();//主维护函数

//主维护函数
void Maintain() {
    char username[20], password[20]; 
    
    printf("管理员登录\n");
    printf("请输入账号：");
    scanf("%s", username);
    
    if(strcmp(username, "wjh7878") != 0) {
        printf("账号错误！\n");
        return;
    }
    
    printf("请输入密码：");
    scanf("%s", password);
    
    if(strcmp(password, "1234567890") != 0) {
        printf("密码错误！\n");
        return;
    }
    
    printf("\n登录成功！欢迎管理员 wjh7878\n\n");
    
    int choice;
    while(1) {
        printf("\n=== 维护菜单 ===\n(增加或删除记得更新！)");
        printf("1. 维护景点信息\n");
        printf("2. 维护道路信息\n");
        printf("0. 退出维护模式\n");
        printf("请选择：");
        
        if(scanf("%d", &choice) != 1) {
            printf("输入错误！\n");
            while(getchar() != '\n');
            continue;
        }
        
        switch(choice) {
            case 1: {  // 维护景点信息
                int sub_choice;
                while(1) {
                    printf("\n=== 景点维护 ===\n(增加或删除记得更新！)");
                    printf("1. 增加景点\n");
                    printf("2. 删除景点\n");
                    printf("3. 更新景点信息\n");
                    printf("4. 返回上级菜单\n");
                    printf("请选择：");
                    
                    if(scanf("%d", &sub_choice) != 1) {
                        printf("输入错误！\n");
                        while(getchar() != '\n');
                        continue;
                    }
                    
                    switch(sub_choice) {
                        case 1: {
                            // 增加景点
                            char new_name[50], new_intro[200];
                            char *IIDD=new_id();
                            
                            printf("自动生成的编号：%s\n", IIDD);
                            printf("请输入景点名称：");
                            scanf("%s", new_name);
                            printf("请输入景点简介：");
                            scanf("%s", new_intro);
                            
                            add_attractions_to_graph(IIDD, new_name, new_intro);
                            printf("景点添加成功！\n");
                            break;
                        }
                        
                        case 2: {
                            // 删除景点
                            if(g->attraction_count == 0) {
                                printf("图为空，无景点可删除！\n");
                                break;
                            }
                            
                            current_attractions();//显示当前景点信息
                            
                            char delete_id[10];
                            printf("请输入要删除的景点编号：");
                            scanf("%s", delete_id);
                            
                            int flag = delete_attractions_from_gragh(delete_id);
                            
                            if(flag == 1) {
                                printf("景点 %s 删除成功！\n", delete_id);
                            } else if(flag == -1) {
                                printf("图为空，无法删除！\n");
                            } else if(flag == -2) {
                                printf("未找到编号为 %s 的景点！\n", delete_id);
                            }
                            break;
                        }
                        
                        case 3: {
                            // 更新景点信息
                            printf("是否更新景点信息?Y or N\n");
                            
                            char confirm[10];
                            scanf("%s", confirm);
                            
                            if(strcmp(confirm, "Y") == 0 || strcmp(confirm, "y") == 0) {
                                updata_attractions_to_file();  // 注意函数名拼写
                                printf("已完成更新操作!\n");
                            } else if(strcmp(confirm, "N") == 0 || strcmp(confirm, "n") == 0) {
                                printf("已退出更新。\n");
                            } else {
                                printf("输入错误！请输入Y或N\n");
                            }
                            break;
                        }
                        
                        case 4:
                            printf("返回上级菜单\n");
                            goto end_attraction;  // 使用goto跳出循环
                            break;
                            
                        default:
                            printf("无效选择！\n");
                    }
                }
                end_attraction:
                break;
            }
            
            case 2:{  // 维护道路信息
                int sub_choice;
                while(1) {
                    printf("\n=== 道路维护 ===(增加或删除记得更新！)\n");
                    printf("1. 增加道路\n");
                    printf("2. 删除道路\n");
                    printf("3. 更新道路信息\n");
                    printf("4. 返回上级菜单\n");
                    printf("请选择：");
                    
                    if(scanf("%d", &sub_choice) != 1) {
                        printf("输入错误！\n");
                        while(getchar() != '\n');
                        continue;
                    }
                    
                    switch(sub_choice) {
                        case 1: {
                            // 增加道路
                            current_roads();//显示当前道路信息

                            char start_id[4], end_id[4],type[20],direction[10];
                            int length;
                            
                            printf("请输入起点编号：");
                            scanf("%s",start_id);
                            printf("请输入终点编号：");
                            scanf("%s",end_id);
                            printf("请输入长度(米)：");
                            scanf("%d",&length);
                            printf("请输入类型(步行道路：walk   车道：car   混合车道：mixed)：\n");
                            scanf("%s",type);
                            printf("请输入方向（起点相对于终点）：");
                            scanf("%s",direction);
                            
                            add_road_to_graph(start_id,end_id,length, type, direction);
                            if(inspect_road(start_id,end_id,length,direction)) printf("道路添加成功！\n");
                            else printf("道路添加失败！\n");
                            break;
                        }
                        
                        case 2: {
                            // 删除道路
                            if(g->road_count == 0) {
                                printf("道路为空，无道路可删除！\n");
                                break;
                            }
                            
                            current_roads();//显示当前道路信息
                            
                            char start_id[10],end_id[10];
                            printf("请输入要删除的起点编号：");
                            scanf("%s", start_id);
                            printf("请输入要删除的终点编号：");
                            scanf("%s",end_id);
                            
                            int flag = delete_roads_from_gragh(start_id,end_id);
                            
                            if(flag == 1) {
                                printf("道路删除成功！\n");
                            } else if(flag == -1) {
                                printf("道路为空，无法删除！\n");
                            } else if(flag == -2) {
                                printf("未找到该道路！\n");
                            }
                            break;
                        }
                        
                        case 3: {
                            // 更新道路信息
                            printf("是否更新道路信息?Y or N\n");
                            
                            char confirm[10];
                            scanf("%s", confirm);
                            
                            if(strcmp(confirm, "Y") == 0 || strcmp(confirm, "y") == 0) {
                                updata_roads_to_file();  
                                printf("已完成更新操作!\n");
                            } else if(strcmp(confirm, "N") == 0 || strcmp(confirm, "n") == 0) {
                                printf("已退出更新。\n");
                            } else {
                                printf("输入错误！请输入Y或N\n");
                            }
                            break;
                        }
                        
                        case 4:
                            printf("返回上级菜单\n");
                            goto end_road;  // 使用goto跳出循环
                            break;
                            
                        default:
                            printf("无效选择！\n");
                    }
                }
                end_road:
                break;
            }
                
            case 0:  // 退出维护模式
                printf("退出维护模式\n");
                return;  // 直接返回，退出整个Maintain函数
                
            default:
                printf("无效选择！\n");
                // 让用户继续选择
                break;
        }
    }
}

//更新景点信息：把图加载到csv（重新输入一遍）
void updata_attractions_to_file(){
    FILE* fp= fopen("attractions.csv", "w");

    fprintf(fp,"景点编号,景点名称,景点简介\n");

    for(int i=0;i<g->attraction_count;i++){
        fprintf(fp,"%s,%s,%s\n",g->attractions[i].ID,g->attractions[i].Name,g->attractions[i].Introduction);
    }

    fclose(fp);
}

//删除景点信息
int delete_attractions_from_gragh(char *id){
    if(g->attraction_count==0) return -1;//图为空
    
    int idx=-2;
    for(int i=0;i<g->attraction_count;i++){
        if(strcmp(g->attractions[i].ID,id)==0){
            idx=i;
            break;
        }
    }

    if(idx==-2) return -2;//未找到要删除的景点

    //删除景点信息
    for(int i=idx;i<g->attraction_count-1;i++){
        g->attractions[i]=g->attractions[i+1];
    }

    for (int i = 0; i < g->attraction_count; i++) {
        roadlink prev = NULL;//前驱
        roadlink p = g->attractions[i].first_road;
        
        while (p != NULL) {
            // 检查当前道路是否与要删除的景点相关
            if (strcmp(p->Start_ID, id) == 0 || 
                strcmp(p->End_ID, id) == 0) {
                
                
                // 保存后继
                roadlink next = p->next;
                
                // 删除当前节点
                if (prev == NULL) {
                    // 删除头节点
                    g->attractions[i].first_road = next;
                } else {
                    // 删除中间或尾节点（前驱指向后继）
                    prev->next = next;
                }
                
                // 释放内存
                free(p);
                
                // 继续处理下一个节点
                p = next;
            } else {
                // 不删除，继续遍历
                prev = p;//保存前驱
                p =p->next;
            }
        }
    }

    g->attraction_count--;
    return 1;
}

//自动生成新编号(我一开始是想着如果g->attraction_count=9，那就生成009，但是ai告诉我，如果有景点删除，编号会出问题)
char *new_id(){
    int max_num = 0;
    for(int i = 0; i < g->attraction_count; i++) {
    int num = id_int(g->attractions[i].ID);
    if(num > max_num) max_num = num;
    }//寻找比当前编号更大的编号

    int new_num = max_num + 1;
    static char new_ID[4];  // 3位 + '\0'

    // 手动计算百位、十位、个位
    new_ID[0] = '0' + (new_num / 100);// 百位
    new_ID[1] = '0' + ((new_num / 10) % 10);// 十位
    new_ID[2] = '0' + (new_num % 10);// 个位
    new_ID[3] = '\0'; // 字符串结束符

    return new_ID;
}

//显示当前景点信息
void current_attractions(){
    printf("\n当前景点列表：\n");
    for(int i = 0; i < g->attraction_count; i++) {
        printf("%s - %s\n", g->attractions[i].ID, g->attractions[i].Name);
    }
}

//显示当前道路信息
void current_roads(){
    printf("\n当前道路信息：\n");
    for(int i=0;i<g->attraction_count;i++){
        roadlink p=g->attractions[i].first_road;
        while(p){
            if(id_int(p->Start_ID)<id_int(p->End_ID)){//防止重复
                printf("%s - %s 长度：%d 类型：%s 方向（起点相对于终点）：%s\n",p->Start_ID,p->End_ID,p->Length,p->Type,p->direction);
            }
            p=p->next;
        }
    }
}

//检查道路信息
int inspect_road(const char *start_id,const char *end_id,int length,const char *direction){
     for(int i=0;i<g->attraction_count;i++){
        roadlink p=g->attractions[i].first_road;
        while(p){
            if(strcmp(p->Start_ID,start_id)==0&&strcmp(p->End_ID,end_id)==0){
                printf("该道路已存在\n");
                return -1;
            }else if(length<0||length==0||length>1000){
                printf("道路长度不合理\n");
                return -1;
            }else if(strcmp(p->Start_ID,start_id)==0&&strcmp(p->direction,direction)==0){
                printf("该起点该方向已存在道路\n");
                return -1;
            }else if(strcmp(p->End_ID,end_id)==0&&strcmp(p->direction,disdirection(direction))){
                printf("该终点该方向已存在道路\n");
                return -1;
            }
            else{
                continue;
            }
        }
    }
    return 1;
}

//删除道路信息
int delete_roads_from_gragh(char *start_id,char *end_id){
    if(g->road_count==0) return -1;//图为空

    int flag=0;
    for(int i=0;i<g->attraction_count;i++){
        roadlink p=g->attractions[i].first_road,pre=NULL,next;

        while(p){
            next=p->next;
            if((strcmp(p->Start_ID,start_id)==0&&strcmp(p->End_ID,end_id)==0)||(strcmp(p->End_ID,start_id)==0&&strcmp(p->Start_ID,end_id)==0)){
                flag++;
                if(pre==NULL){
                    g->attractions[i].first_road=next;
                }else{
                    pre->next=next;
                }
                free(p);
            }else{
            pre=p;
            p=p->next;
            }
        }
    }
    if(flag) return 1;

    return -2;//没找到
}

//更新道路信息：把图加载到csv
void updata_roads_to_file(){
    FILE* fp= fopen("roads.csv", "w");

    fprintf(fp,"起点编号,终点编号,路径长度(米),道路类型,方向(起点相对于终点)\n");

    for(int i=0;i<g->attraction_count;i++){
        roadlink p=g->attractions[i].first_road;
        while(p){
            if(id_int(p->Start_ID)<id_int(p->End_ID)){
                fprintf(fp,"%s,%s,%d,%s,%s\n",p->Start_ID,p->End_ID,p->Length,p->Type,p->direction);
            }
            p=p->next;
        }
    }

    fclose(fp);
}