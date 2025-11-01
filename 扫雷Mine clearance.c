#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define row 11
#define col 11

char arr[row][col];
char brr[row][col];

void game();
void setMine();
void mineBoard();
void showBoard();
int  play();
int  checkMine();


void game(){
	
	printf("游戏开始(一共有十个雷)！\n");
	
	for(int i=0;i<row;i++){
		
		for(int j=0;j<col;j++){
			arr[i][j]='0';
			brr[i][j]='*';
		}
	}
	
	setMine();
	//printf("当前扫雷情况：\n"); 
	//mineBoard();
	
	int GG=0;
	while(1){
        printf("\n当前扫雷情况：\n");
        showBoard();
        
        if(checkMine()){
            printf("恭喜你，扫雷成功！\n");
            break;
        }
        
        if(GG){break;}
        
        GG=play();
    }
	return;
}

void setMine(){
	
	int mines=10;
	
	while(mines){
		
		int random1=rand()%(row-2)+1;
	    int random2=rand()%(col-2)+1;
		
		if(arr[random1][random2]=='0'){arr[random1][random2]='1';mines--;}	
	}	
	return;
}

void mineBoard(){
	
	for(int j=0;j<col-1;j++){
        printf(" %d ",j);
    }
    printf("\n");
    
    for(int i=1;i<row-1;i++){
        printf("%d  ",i); 
        for(int j=1;j<col-1;j++){
            printf(" %c ",arr[i][j]);
        }
        printf("\n");
    }
	printf("\n");
	
	return;
}


void showBoard(){
	
	for(int j=0;j<col-1;j++){
        printf(" %d  ",j);
    }
    printf("(列坐标)");
    printf("\n");
    
    for(int i=1;i<row-1;i++){
        printf("%d  ",i); 
        for(int j=1;j<col-1;j++){
            printf("  %c ",brr[i][j]);
        }
        printf("\n\n");
    }
    printf("(行坐标)");
	printf("\n\n");
	return;
}

int countMines(int x,int y){
    int count=0;
    for(int i=x-1;i<=x+1;i++){
        for(int j=y-1;j<=y+1;j++){
            if(i>=1 && i<row-1 && j>=1 && j<col-1){
                if(arr[i][j]=='1'){
                    count++;
                }
            }
        }
    }
    return count;
}


int play(){
	
	int x,y;
	
	printf("请摸非雷坐标点，直至只剩下所有雷没有摸以赢下游戏\n");
	printf(">>>\"Ctrl\"+鼠标滚轮 可以调节页面大小<<<\n");
	printf("请输入要扫雷位置坐标(行 列)(空格隔开)：\n");
	scanf("%d %d",&x,&y);
	
    if(x<1 || x>=row-1 || y<1 || y>=col-1){
        printf("坐标超出范围，请重新输入！\n");
        return 0;}
    
    if(brr[x][y]!='*'){
        printf("该位置已经扫过，请重新选择！\n");
        return 0;}
    
    if(arr[x][y]=='1'){
    
        for(int i=1;i<row-1;i++){
            for(int j=1;j<col-1;j++){
                if(arr[i][j]=='1'){
                    brr[i][j]='#';}
            }
        }
		showBoard();
		printf("摸到雷了，你被炸死了，游戏结束！\n");
		printf("摸到雷了，你被炸死了，游戏结束！\n");
		return 1;
	
	}else {
        int mineCount=countMines(x,y);
        brr[x][y]=mineCount+'0';
        
        if(mineCount==0){
            for(int i=x-1;i<=x+1;i++){
                for(int j=y-1;j<=y+1;j++){
                    if(i>=1 && i<row-1 && j>=1 && j<col-1 && brr[i][j]=='*'){
                        int newCount=countMines(i,j);
                        brr[i][j]=newCount+'0';
                    }
                }
            }
        }
        return 0;
}
     
	return 0;
}

int checkMine(){
	
	int unget=0;
    for(int i=1;i<row-1;i++){
        for(int j=1;j<col-1;j++){
            if(brr[i][j]=='*' && arr[i][j]!='1'){
                unget++;
            }
        }
    }
    return unget==0;	
}

int main(){
	
	srand((unsigned int)time(NULL));
	
	int n=1;
	
	do{
		
	printf("*****************>>> 扫雷 <<<******************\n");
	printf("***************** ① 开始游戏  *****************\n");
	printf("***************** ② 退出游戏  *****************\n");
	
	printf("\n请选择*(输入对应的数字)：\n");
	scanf("%d",&n);
	
	switch(n){
		
		case 1:
			game();
			break;
		case 2:
			printf("已退出游戏\n");
			n=0;
			break; 
		default:
			printf("输入无效，请重新输入\n");
			continue;
	}
	
	}while(n);
	
	return 0;
} 
