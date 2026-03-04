#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NUM 5

int menu();
void establish();
void display();
void add();
void cart();
int cart_menu();
void display_json();


//     char   char  float float  int 
//商品: 名字    ID   进价   售价   库存数量
struct item{//商品
    char brand[20]; //商品名字
    char id[10];
    float in_price;
    float out_price;
    int storage;
};

//购物车类型
struct item_node{
    struct item wanted;
    int amount;
    struct item_node *next;
};



struct item goods[NUM]; //该数组可以存储5条商品的信息
struct item_node* cart_head;


//开始菜单
int menu(){
    int select;
    printf("Please enter a number to proceed:\n");
    printf("1. Set up inventory information\n");
    printf("2. Check the inventory information\n");
    printf("3. Shooping cart\n");
    printf("4. Check out\n");
    printf("5. Quit\n");
    printf("Please select the corresponding number from 1 to 5:\n");
    
    while(1){
        scanf("%d", &select); //从键盘获取一个数据 存入变量
    
        if(select <1 || select > 5){
            printf("Invalid input, please try again:\n");
        }
        else{
            break;
        }
    }

    return select;
}

//建立库存信息
void establish(){
    FILE* fp; //创建了指向文件的指针
    printf("Please enter the goods information in sequence.\n");
    printf("-----------------------------------------------------\n");
    //输入5条商品信息存入goods数组
    for (int i = 0; i < NUM; i++)
    {
        printf("brand ");
        fflush(stdin);//旨在避免后续数据读取受缓冲区残留内容影响
        scanf("%s",goods[i].brand);

        printf("id ");
        fflush(stdin);
        scanf("%s",goods[i].id); // 

        printf("purchase price ");
        fflush(stdin);
        scanf("%f",&goods[i].in_price);//数量售价进价是普通变量

        printf("Selling price ");
        fflush(stdin);
        scanf("%f",&goods[i].out_price);
                    
        printf("Storage ");
        fflush(stdin);
        scanf("%d",&goods[i].storage);
        printf("\n");
    }
            
    //判断文件是否可以创建
    if((fp = fopen("goods","w")) == NULL){
        printf("Failed to create file!\n");
    }
    //将goods数组的内容写入文件
    fwrite(goods, sizeof(struct item), NUM, fp);
    fclose(fp); //关闭文件  
}            

//显示库存信息
void display(){
    system("clear"); //清屏

    FILE *fp; //创建了指向文件的指针
    fp = fopen("goods","r"); //以只读方式打开文件
    printf("----------------------------------------------------------\n");
    printf("%-12s %-10s %-12s %-8s\n", "Brand", "ID", "Sell price", "Stock Quantity");
    printf("----------------------------------------------------------\n");
    for(int i = 0; (fread(goods + i, sizeof(struct item), 1, fp)) != 0; i++){
                
        printf("%-12s %-10s %-12.2f %-8d\n", 
        goods[i].brand, 
        goods[i].id, 
        goods[i].out_price, 
        goods[i].storage);
    }
    fclose(fp); //关闭文件  
}

//以 JSON 格式输出库存信息，便于 FastAPI 解析
void display_json(){
    FILE *fp;
    struct item temp;
    int first = 1;

    fp = fopen("goods","r");
    if(fp == NULL){
        printf("{\"success\":false,\"error\":\"failed to open goods file\"}\n");
        return;
    }

    printf("{\"success\":true,\"goods\":[");

    // 逐条读取商品信息并输出为 JSON 对象数组
    while(fread(&temp, sizeof(struct item), 1, fp) == 1){
        if(!first){
            printf(",");
        }
        first = 0;
        printf("{\"brand\":\"%s\",\"id\":\"%s\",\"in_price\":%.2f,\"out_price\":%.2f,\"storage\":%d}",
               temp.brand,
               temp.id,
               temp.in_price,
               temp.out_price,
               temp.storage);
    }

    printf("]}\n");
    fclose(fp);
}

//添加商品
void add(){
    FILE* fp;
    char str[20];//获取物品名字编号的字符串
    int n; //需要商品数量
    int i;
    char choice, choice2;
    struct item_node *p, *p1;

    do{
        printf("Please enter the name or ID of the item:\n");
        fflush(stdin);
        scanf("%s", str);
        if((fp = fopen("goods","r")) == NULL){
            printf("Failed to open the 'goods' file\n");
            continue;
        }
        for(i = 0; fread(goods+i,sizeof(struct item),1, fp) != 0; i++){
            //编号 名称 我们可以match并商品的库存必须比0大
            if ((strcmp(goods[i].brand, str) == 0 || strcmp(goods[i].id,str) == 0)
            && goods[i].storage != 0)
            {
                printf("The required items have been located:\n");
                printf("--------------------------------------------------\n");
                printf("%-12s %-10s %-12s %-8s\n", "Brand", "ID", "Sell price", "Stock Quantity");
                printf("%-12s %-10s %-12.2f %-8d\n", 
                goods[i].brand, 
                goods[i].id, 
                goods[i].out_price, 
                goods[i].storage);

                printf("Please enter the quantity to purchase:\n");
                scanf("%d", &n);
                if(n > goods[i].storage)//若商品数量大于库存数
                {
                    printf("purchase quantity exceeds inventory quantity.\n");
                    break;
                }
                printf("Confirm purchase(Y/N)\n");
                fflush(stdin);
                scanf("%c", &choice);
                //双引号 "Y" 表示字符串，单引号 'y' 表示字符
                //choice 是 char 类型，不能直接和字符串比较，这会导致逻辑永远为假
                if(choice == 'Y'|| choice == 'y'){ 
                     
                    //添加到购物车
                    //开辟内存
                    //带有强制类型转换，告诉编译器“请把这个地址看作是一个指向 item_node 结构体的指针”
                    p1 = (struct item_node*)malloc(sizeof(struct item_node)); 
                    if (p1 == NULL){
                        printf("Memory allocation failed\n");
                        exit(1);
                    }
                    p1 -> amount = n; //存入需要购物的商品数量
                    p1 -> wanted = goods[i];
                    p1 -> next = NULL;
                    
                    p = cart_head;
                    if(cart_head == NULL)
                        cart_head = p1;
                    else{
                        while(p->next != NULL){
                            p = p->next;
                            p1 -> next = p -> next;
                            p -> next = p1;
                        }
                    }
                }
                break;               
            }

        }
        if(i == NUM){
            printf("The item you are looking for was not found.\n");
        }
        fclose(fp);//关闭文件
        printf("Do you wish to continue shopping?(Y/N):\n");
        fflush(stdin);
        scanf("%c", &choice2);
    }while(choice2 == 'Y'|| choice2 =='y');
}

//显示购物列表
void display_shoppinglist(){
    struct item_node *p = cart_head;
    if (p == NULL){
        printf("Shopping cart is empty.\n");
        return;
    }
    printf("\n--------- Your Shopping Cart ---------\n");
    printf("%-12s %-10s %-10.2s %-8s\n", "ID", "Brand", "Price", "Quantity");
    while (p != NULL){
        printf("%-12s %-10s %-10.2f %-8d\n", 
               p->wanted.id, 
               p->wanted.brand, 
               p->wanted.out_price, 
               p->amount);
               p = p->next; //跳转下一节点
    }
}

//购物车的菜单
int cart_menu(){
    int select; //获取选择
    printf("Please enter a number to proceed:\n");
    printf("--------------------------------------------------\n");
    printf("1. Display current shopping list\n");
    printf("2. Add item to shopping list\n");
    printf("3. Quit\n");
    printf("--------------------------------------------------\n");
    
    while(1){
        scanf("%d", &select); //从键盘获取一个数据 存入变量
    
        if(select <1 || select > 3){
            printf("Invalid input, please try again:\n");
        }
        else{
            break;
        }
    }

    return select;
}

//购物车
void cart(){

    system("clear"); //清屏
    while(1){
        switch(cart_menu()){
            case 1: //printf("1. Display current shopping list\n"); 
                display_shoppinglist();
                break;
            case 2:{
                //printf("2. Add item to shopping list\n"); 
                add();
                break;
            } 
            break;
            case 3: return; //退出购物车 
        }
    }
}

//结算功能
void checkout(){
    float total = 0.0, pay = 0.0;
    struct item_node *p;
    FILE *fp;

    if (cart_head == NULL) {
        printf("Shopping cart is empty!\n");
        return;
    }

    printf("Below is your shopping list:\n");
    display_shoppinglist();//显示购物车的内容

    if((fp = fopen("goods", "r")) == NULL){
        printf("Fail to open file!\n");
        return;
    }

    int count = 0;
    while(count < NUM && fread(goods + count, sizeof(struct item), 1, fp) != 0) {
        count++;
    }
    fclose(fp);
    p = cart_head;
    while(p != NULL){
        total += p ->wanted.out_price * p ->amount;
        for(int i = 0; i < count; i++){
            if(strcmp(goods[i].id, p->wanted.id)==0){
                goods[i].storage -= p->amount;
                break;
            }
        }
        p = p -> next;
        }
        
        printf("Total price:%7.2f", total);
        
        do{
            printf("\nEnter your payment amount: ");
            scanf("%f", &pay);
            if(pay < total){
                printf("Not enough! Remaining: %.2f", total - pay);
            }
        } while(pay < total);
            
        printf("Actual payment amount:%7.2f\t\tGive change:%7.2f",pay, pay - total );
        if ((fp = fopen("goods","w")) == NULL){
            printf("Fail to open file!\n");
        }
        fwrite(goods, sizeof(struct item), NUM, fp);
        fclose(fp);

        cart_head = NULL;
        printf("\nCheckout completed! Inventory updated.\n");
}


int main(int argc, char *argv[]){
    // 当以命令行参数方式调用时，提供机器可读的 JSON 输出模式
    // 例如： ./supermarket json_list
    if(argc >= 2){
        if(strcmp(argv[1], "json_list") == 0){
            display_json();
            return 0;
        }
    }

    printf("******************************************************\n");
    printf("\tWelcome to the SuperMarket Manage System!\n");
    printf("******************************************************\n");
    

    while(1){
    switch(menu()){
        case 1: //printf("1. Set up inventory information\n"); 
            establish();
            break;
        case 2: //printf("2. Check the inventory information\n");
            display();
            break;
        case 3: //printf("3. Shooping cart\n");
            cart();
            break;
        case 4: printf("4. Check out\n"); 
            checkout();
            break;
        case 5: //printf("5. Quit\n"); break;
            printf("Thank you for using the SuperMarket Manage System. Goodbye!\n");
            exit(0); //退出程序
    }

    }

    return 0; 
}