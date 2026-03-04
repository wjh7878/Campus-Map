#include<stdio.h>
#include <direct.h>
#include <errno.h>
#include<string.h>
#include<stdlib.h>
#define MAX_ATTRACTIONS 100
/*道路信息（1.校园是无向图，但某些道路可能是单行道，需要考虑实际情况 2.路径长度应考虑实际距离，而不仅仅是直线距离）
⬆ 直行 200米
⬅ 左转 进入钟楼路
➡ 右转 到达图书馆
*/

/*坐标*/   //这里并没有用上
typedef struct{
    int x;
    int y;
}Site;

typedef struct roads{
    char Start_ID[4];//起点编号
    char End_ID[4];//终点编号
    int Length;//路径长度(米)
    char Type[11];//道路类型
    char direction[10];//起点到终点的方向
    struct roads *next;//方便查询所有道路并计数
}roads,*roadlink;

/*景点信息*/
typedef struct attractions{
    char ID[4];//景点编号
    char Name[20];//景点名称
    char Introduction[50];//景点简介
    roads *first_road;// 邻接表头指针
}attraction,*attractionlink;//使用邻接表，在做项目时由于可能会申请很多空间，所以要及时释放

/* 图结构 */
typedef struct {
    attraction attractions[MAX_ATTRACTIONS];
    int attraction_count;
    int road_count;
} Graph;

/* 路径结构 */
typedef struct {
    int *path;//路径索引数组
    int *d;//路径长度数组
    char dir[100][10];
    int path_size;//路径个数
} SPath;

Graph *g;//全局变量g,这样加载地图信息只需要一次

/*声明函数*/
// 基础功能
void init_graph();                                      // 初始化图
void start();                                           // 写入初始数据
int load_all_data_to_graph();                           // 主加载函数 - 加载所有数据到邻接表
void free_graph_memory();                               // 释放图占用的内存
const char *disdirection(const char *direction);        // 获取反方向

// 查询功能
void Inquire_attraction();                              // 查询景点信息
void Inquire_road_sum();                                // 查询任意两景点间所有路径
void Inquire_road_min();                                // 查询任意两景点间最短路径
void Multiple_attractions_Optimal();                    // 多景点最优游览路线

// 维护功能
void Maintain();                                        // 维护地图信息

// 文件加载函数
int load_attractions_to_graph();                        // 从文件加载景点信息到邻接表
int load_roads_to_graph();                              // 从文件加载道路信息到邻接表

// 景点操作函数
void add_attractions_to_graph(const char *id, const char *name, const char *introduction);  // 添加景点到图
int find_attraction_index(const char *id);              // 根据景点编号查找索引
int id_int(const char *id);//将字符串转换为整数

// 道路操作函数
void add_road_to_graph(const char *start_id, const char *end_id, int length, const char *type, const char *direction);  // 添加道路到图

// 增量加载函数
int add_new_attractions();                              // 增量加载新景点
int add_new_roads();                                    // 增量加载新道路

// 获取信息函数
int get_attraction_count();                             // 获取所有景点的数量
int get_road_count();                                    // 获取所有道路的数量

//导航操作函数
int inspect_mode(int flag,char *mode);//检查模式1

char *direction_q(char *pre,char *now);//方向确定
void PathPrint();//路径输出

/*多文件引用*/
#include "查询景点信息.h"
#include "查询任意两景点间所有路径.h"
#include "查询任意两景点间最短路径.h"
#include "维护地图信息.h"
#include "多景点最优游览路线.h"

/*主函数*/
int main(){
     // 切换到指定目录
    if (_chdir("D:\\学校\\c++\\数据结构\\人工一班王家辉-校园导游系统\\output1") != 0) {//他老是乱搞
        printf("无法切换到指定目录，将在当前目录运行\n");
    } else {
        printf("已切换到数据目录\n");
    }
    g = (Graph*)malloc(sizeof(Graph));  // 分配内存
    int flag = load_all_data_to_graph();  // 只加载一次数据
    
    if(flag == -1){
        printf("景点加载失败!\n");
        return 0;
    }
    int instruction;
    printf("⬆ 直行 200米\t⬅ 左转 进入钟楼路\t➡ 右转 到达图书馆\n");
    
    while (1) {  // 无限循环
        // 菜单放在循环开头，每次都会显示
        printf("\n写入初始数据请按“1”\t查询景点信息请按“2”\t查询任意两景点间所有路径请按“3”\n");
        printf("查询任意两景点间最短路径请按“4”\t维护地图信息请按“5”\t多景点最优游览路线请按“6”\n");
        printf("退出系统请按“0”\n\n");
        printf("请选择：");
        
        if(scanf("%d", &instruction) != 1) {
            printf("输入错误！请输入数字\n");
            while(getchar() != '\n');  // 清空输入缓冲区
            continue;
        }
        
        switch (instruction) {
        case 1:
            start();
            break;
        case 2:
            Inquire_attraction();
            break;
        case 3:
            Inquire_road_sum();
            break;
        case 4:
            Inquire_road_min();
            break;
        case 5:
            Maintain();  // 进入维护模式
            // Maintain()返回后，循环会继续，重新显示菜单
            break;
        case 6:
            Multiple_attractions_Optimal();
            break;
        case 0:
            printf("你已退出系统\n");
            free_graph_memory();
            free(g);  // 释放图结构本身的内存
            return 0;
        default:
            printf("你在乱来，或者说，你不是人类？！\n");
            break;
        }  
    }
}

/*函数定义*/

/* 初始化图 */
void init_graph() {
    g->attraction_count = 0;
    g->road_count=0;
    for (int i = 0; i < MAX_ATTRACTIONS; i++) {
        g->attractions[i].first_road = NULL;
    }
}

/*写入初始数据*/
void start(){
    char ID[20], password[20]; 
    
    printf("管理员登录\n");
    printf("请输入账号：");
    scanf("%s", ID);
    
    // 检查账号 
    if(strcmp(ID, "wjh7878") != 0) {  // 如果不相等
        printf("账号错误！\n");
        printf("写入初始数据请按“1”\t查询景点信息请按“2”\t查询任意两景点间所有路径请按“3”\n查询任意两景点间最短路径请按“4”\t维护地图信息请按“5”\t多景点最优游览路线请按“6”\n退出系统请按“0”\n\n");
        return;
    }
    
    printf("请输入密码：");
    scanf("%s", password);
    
    // 检查密码
    if(strcmp(password, "1234567890") != 0) {  // 如果不相等
        printf("密码错误！\n");
        printf("\n写入初始数据请按“1”\t查询景点信息请按“2”\t查询任意两景点间所有路径请按“3”\n查询任意两景点间最短路径请按“4”\t维护地图信息请按“5”\t多景点最优游览路线请按“6”\n退出系统请按“0”\n\n");
        return;
    }
    
    // 登录成功
    printf("\n登录成功！欢迎管理员 wjh7878\n\n");

    // 写入 attractions.csv
    FILE* fp0 = fopen("attractions.csv", "w");
    if(NULL==fp0){
        printf("attractions.csv 创建失败！！\n");
        exit(-1);
    }
    printf("attractions.csv 创建成功.\n");
    
    // 使用 fprintf 逐行写入
    fprintf(fp0, "景点编号,景点名称,景点简介\n");
    fprintf(fp0, "001,图书馆,\"校园主图书馆，藏书百万册\"\n");
    fprintf(fp0, "002,钟楼,\"校园标志性建筑，建于1921年\"\n");
    fprintf(fp0, "003,实验楼,\"综合性实验大楼，配备先进设备\"\n");
    fprintf(fp0,"004,宿舍,\"元谋人住处\"\n");
    fprintf(fp0,"005,办公楼,\"牛马居住地\"\n");
    fprintf(fp0,"006,疯人院,\"你已到达湘南学院最深处\"\n");
    fprintf(fp0,"007,历史馆,\"湘南学院的历史\"\n");
    
    fclose(fp0);
    printf("attractions.csv 写入完成\n");
    
    // 写入 roads.csv
    FILE* fp1 = fopen("roads.csv", "w");
    if(NULL==fp1){
        printf("roads.csv 创建失败！！\n");
        exit(-1);
    }
    printf("roads.csv 创建成功.\n");
    
    fprintf(fp1, "起点编号,终点编号,路径长度(米),道路类型,方向(起点相对于终点)\n");
    fprintf(fp1, "001,002,300,mixed,南\n");
    fprintf(fp1, "001,003,600,car,东\n");
    fprintf(fp1, "003,004,300,walk,东\n");
    fprintf(fp1, "001,005,600,car,西\n");
    fprintf(fp1, "001,007,150,car,北\n");
    fprintf(fp1, "006,007,800,car,南\n");
    
    fclose(fp1);
    printf("roads.csv 写入完成\n");
    
    // 验证文件是否创建成功
    FILE* check = fopen("attractions.csv", "r");
    if(check) {
        printf("✓ attractions.csv 已创建\n");
        fclose(check);
    } else {
        printf("✗ attractions.csv 创建失败！\n");
    }
    
    check = fopen("roads.csv", "r");
    if(check) {
        printf("✓ roads.csv 已创建\n");
        fclose(check);
    } else {
        printf("✗ roads.csv 创建失败！\n");
    }
    
    printf("初始数据写入成功！\n");
}

/*来补课....服了

fgets 函数详解
1.函数原型
char *fgets(char *str, int n, FILE *stream);
2.参数说明
str: 指向字符数组的指针，用于存储读取的字符串
n: 要读取的最大字符数（包括最后的空字符 '\0'）
stream: 文件指针，指定要读取的文件
3.返回值
成功: 返回 str（指向缓冲区的指针）
失败或到达文件末尾: 返回 NULL
4.功能特点
逐行读取：读取文件中的一行，包括换行符
安全控制：最多读取 n-1 个字符，自动添加 '\0'
5.停止条件（满足任一即停止）：
读取到换行符 '\n'
读取了 n-1 个字符
到达文件末尾 

strcspn 函数详解
1.函数原型
size_t strcspn(const char *str, const char *reject);
2.参数说明
str: 要检查的字符串
reject: 包含要匹配的字符集合的字符串
3.返回值
返回字符串 str 开头连续不包含 reject 中任何字符的字符数。
4.通俗理解
strcspn = String Complement Span（字符串互补跨度）
从左到右扫描字符串
直到遇到 reject 中的任意字符为止
返回这段的长度

strtok 函数详解
1.函数原型
char *strtok(char *str, const char *delim);
2.参数说明
str: 要分割的字符串（第一次调用时传入），后续调用传入 NULL
delim: 分隔符集合（字符串），指定在哪些字符处分割
3.返回值
成功: 返回指向当前分割出的令牌（token）的指针
无更多令牌: 返回 NULL
4.功能特点
字符串分割：将字符串按照指定的分隔符分割成多个子串
状态保持：内部使用静态变量记录位置，后续调用传入 NULL 继续分割
修改原字符串：将分隔符替换为 '\0'，原字符串会被修改

Windows文件（\r\n）
text
原字符串: "001,图书馆,\"简介\"\r\n"
位置:      0 1 2 ...            ^  ^
                                \r \n
strcspn(line, "\r\n") 找到第一个 \r 的位置
line[strcspn] = 0 后:
"001,图书馆,\"简介\"\0\n"  ← \r 被替换为 \0
*/

void add_attractions_to_graph(const char *id,const char *name,const char *introduction){
    strcpy(g->attractions[g->attraction_count].ID, id);
    strcpy(g->attractions[g->attraction_count].Name, name);
    strcpy(g->attractions[g->attraction_count].Introduction, introduction);
    // 初始化道路链表头指针
    g->attractions[g->attraction_count].first_road = NULL;
    g->attraction_count++;
}

/* 从文件加载景点信息到邻接表 */
int load_attractions_to_graph() {
    FILE *fp = fopen("attractions.csv", "r");
    if (fp == NULL) {
        return -1;
    }
    
    char line[100];
    int load_count = 0;
    
    // 跳过标题行
    if (fgets(line, sizeof(line), fp) == NULL) {//下一行为空
        fclose(fp);
        return -1;
    }
    
    // 读取景点数据
    while (fgets(line, sizeof(line), fp) != NULL && g->attraction_count < MAX_ATTRACTIONS) {//一行一行读取
        // 去除换行符
        line[strcspn(line, "\r\n")] = 0;
        
        // 跳过空行
        if (strlen(line) == 0) {
            continue;
        }
        
        // 解析CSV行 - 使用 strtok
        char *token;
        int field = 0;
        char id[4] = "", name[20] = "", introduction[50] = "";
        
        token = strtok(line, ",");//定位到第一个逗号前的字符串
        
        while (token != NULL && field < 3) {
            // 去除前后空格和引号
            while (*token == ' ' || *token == '\"') token++;// 过滤头部的空格和引号
            char *end = token + strlen(token) - 1;//字符串末尾
            while (end > token && (*end == ' ' || *end == '\"')) {//end > token表示end在token后边
                *end = '\0';// 过滤尾部的空格和引号
                end--;
            }
            
            switch (field) {
                case 0:// 第0列：景点编号
                    strcpy(id, token);
                    break;
                case 1:// 第1列：景点名称
                    strcpy(name, token);
                    break;
                case 2:// 第2列：景点介绍
                    strcpy(introduction, token);
                    break;
            }
            
            field++;
            token = strtok(NULL, ",");// 后续调用 strtok 必须传 NULL，表示继续处理同一个字符串
            /*当你传入 NULL 时，函数不会去看任何新字符串。
            它直接翻开上次留下的**“书签”**，从那个位置开始继续向后扫描，寻找下一个逗号。
            找到后，重复替换 \0 和移动“书签”的动作。*/
        }
        
        // 只有在解析完一行所有字段后才添加景点
        if (strlen(id) > 0 && strlen(name) > 0) {//id和name要合法
            add_attractions_to_graph(id, name, introduction);
            load_count++;
            printf("加载景点：%s - %s\n", id, name);  
        }
    }
    
    fclose(fp);
    printf("共加载 %d 个景点\n", load_count);
    return load_count;
}

/* 根据景点编号查找景点在数组中的索引 */
int find_attraction_index(const char *id) {
    for (int i = 0; i < g->attraction_count; i++) {
        if (strcmp(g->attractions[i].ID, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* 向邻接表添加道路信息（无向图） */
void add_road_to_graph( const char *start_id, const char *end_id, 
                       int length, const char *type,const char *direction) {//这个函数只读取这些字符串，不会修改它们.自我文档化
    int start_index = find_attraction_index(start_id);
    int end_index = find_attraction_index(end_id);
    
    if (start_index == -1 || end_index == -1) {//找不到景点
        return;
    }
    
    // 创建从start到end的道路节点
    roadlink new_road = (roadlink)malloc(sizeof(roads));

    if (new_road == NULL) {//分配空间失败
        return;
    }
    strcpy(new_road->Start_ID, start_id);
    strcpy(new_road->End_ID, end_id);
    new_road->Length = length;
    strcpy(new_road->Type, type);
    strcpy(new_road->direction, direction);
    
    // 头插法插入邻接表
    new_road->next = g->attractions[start_index].first_road;
    g->attractions[start_index].first_road = new_road;
    
    // 无向图，添加反向道路
    roadlink new_road_reverse = (roadlink)malloc(sizeof(roads));
    if (new_road_reverse == NULL) {
        return;
    }
    strcpy(new_road_reverse->Start_ID, end_id);
    strcpy(new_road_reverse->End_ID, start_id);
    new_road_reverse->Length = length;
    strcpy(new_road_reverse->Type, type);
    strcpy(new_road_reverse->direction,disdirection(direction));//方向需要改变
    
    // 头插法插入到end景点的邻接表
    new_road_reverse->next = g->attractions[end_index].first_road;
    g->attractions[end_index].first_road = new_road_reverse;
}

/* 从文件加载道路信息到邻接表 */
int load_roads_to_graph() {
    FILE *fp = fopen("roads.csv", "r");
    if (fp == NULL) {
        return -1;
    }
    
    char line[100];
    int road_count = 0;
    
    // 跳过标题行
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return -1;
    }
    
    // 读取道路数据
    while (fgets(line, sizeof(line), fp) != NULL) {
        // 去除换行符
        line[strcspn(line, "\r\n")] = 0;
        
        // 跳过空行
        if (strlen(line) == 0) {
            continue;
        }
        
        // 解析CSV行 - 使用 strtok
        char *token;
        int field = 0;
        char start_id[10] = "", end_id[10] = "", type[20] = "";
        int length = 0;
        char direction[5]="";
        
        token = strtok(line, ",");
        
        while (token != NULL && field < 5) {
            // 去除前后空格
            while (*token == ' ') token++;
            char *end = token + strlen(token) - 1;
            while (end > token && *end == ' ') {
                *end = '\0';
                end--;
            }
            
            switch (field) {
                case 0:
                    strcpy(start_id, token);
                    break;
                case 1:
                    strcpy(end_id, token);
                    break;
                case 2:
                    length = id_int(token);//将字符串转换为整数
                    break;
                case 3:
                    strcpy(type, token);
                    break;
                case 4:
                    strcpy(direction,token);
                    break;
            }
            
            field++;
            token = strtok(NULL, ",");
        }
        
        // 添加到邻接表
        if (strlen(start_id) > 0 && strlen(end_id) > 0 && length > 0 && strlen(direction)>0) {
            add_road_to_graph( start_id, end_id, length, type,direction);
            road_count++;
        }
    }
    
    fclose(fp);
    g->road_count = road_count;
    return road_count;
}

/* 主加载函数 - 加载所有数据到邻接表 */
int load_all_data_to_graph() {
    // 初始化图
    init_graph();
    
    // 先加载景点
    int attraction_count = load_attractions_to_graph();
    if (attraction_count < 0) {
        return -1;
    }
    
    // 再加载道路
    int road_count = load_roads_to_graph();
    if (road_count < 0) {
        return -1;
    }
    return 0;
}

/* 增量加载新景点 */
int add_new_attractions() {
    return load_attractions_to_graph();
}

/* 增量加载新道路 */
int add_new_roads() {
    return load_roads_to_graph();
}

/* 获取所有景点的数量 */
int get_attraction_count() {
    return g->attraction_count;
}

/* 获取所有道路的数量（无向图，每条道路只计一次） */
int get_road_count() {
    int count = 0;
    for (int i = 0; i < g->attraction_count; i++) {
        roadlink current = g->attractions[i].first_road;
        while (current != NULL) {
            // 只计数起点编号小于终点编号的，避免重复计数
            if (strcmp(current->Start_ID, current->End_ID) < 0) {
                count++;
            }
            current = current->next;
        }
    }
    return count;
}

/* 释放图占用的内存 */
void free_graph_memory() {
    for (int i = 0; i < g->attraction_count; i++) {
        roadlink current = g->attractions[i].first_road;
        while (current != NULL) {
            roadlink temp = current;
            current = current->next;
            free(temp);
        }
        g->attractions[i].first_road = NULL;
    }
    g->attraction_count = 0;
}

const char *disdirection(const char *direction){
    if(strcmp(direction,"东")==0) return "西";
    if(strcmp(direction,"西")==0) return "东";
    if(strcmp(direction,"北")==0) return "南";
    if(strcmp(direction,"南")==0) return "北";
    return direction;  
}

//将字符串转换为整数
int id_int(const char *id){
    int num;
    int n1=(id[0]-'0')*100;
    int n2=(id[1]-'0')*10;
    int n3=(id[2]-'0');
    num=n1+n2+n3;

    return num;
}

//检查模式
int inspect_mode(int flag,char *mode){
    if(flag==1){
        if(strcmp(mode,"car")==0||strcmp(mode,"mixed")==0) return 1;
    }
    if(flag==2){
        if(strcmp(mode,"walk")==0||strcmp(mode,"mixed")==0) return 1;
    }
    return 0;
}

//方向确定（转向）
char *direction_q(char *pre, char *now){
    if(pre == NULL || now == NULL) return "⬆ 直行";
    if(strcmp(pre, "无") == 0) return "⬆ 直行";  // 第一步默认直行
    
    if(strcmp(pre, now) == 0) return "⬆ 直行";
    
    if(strcmp(pre, "东") == 0 && strcmp(now, "北") == 0) return "⬅ 左转";
    if(strcmp(pre, "东") == 0 && strcmp(now, "南") == 0) return "➡ 右转";
    
    if(strcmp(pre, "南") == 0 && strcmp(now, "东") == 0) return "⬅ 左转";
    if(strcmp(pre, "南") == 0 && strcmp(now, "西") == 0) return "➡ 右转";
    
    if(strcmp(pre, "西") == 0 && strcmp(now, "南") == 0) return "⬅ 左转";
    if(strcmp(pre, "西") == 0 && strcmp(now, "北") == 0) return "➡ 右转";
    
    if(strcmp(pre, "北") == 0 && strcmp(now, "西") == 0) return "⬅ 左转";
    if(strcmp(pre, "北") == 0 && strcmp(now, "东") == 0) return "➡ 右转";
    
    return "⬆ 直行";
}

