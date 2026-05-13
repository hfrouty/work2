#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
using namespace std;

// ================= 遊戲參數 =================
const int WIDTH = 40;
const int HEIGHT = 20;
const int MAX_SIZE = 1000;

bool gameOver;
int score;
int snakeX[MAX_SIZE], snakeY[MAX_SIZE], nTail;
int fruitX, fruitY;
int dir;
enum eDirecton { STOP=0, LEFT, RIGHT, UP, DOWN };

// ================= 排行榜資料 =================
char rankNames[5][20];
int rankScores[5];

// ================= 控制台功能 =================
void HideCursor() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100; info.bVisible = FALSE;
    SetConsoleCursorInfo(h, &info);
}

void ShowCursor() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100; info.bVisible = TRUE;
    SetConsoleCursorInfo(h, &info);
}

void GotoXY(int x,int y){
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD c; c.X=x; c.Y=y;
    SetConsoleCursorPosition(h,c);
}

// ================= 排行榜功能 =================
void InitRank() {
    for(int i=0;i<5;i++){
        rankScores[i]=0;
        for(int j=0;j<20;j++) rankNames[i][j]='\0';
    }
}

void LoadRank(){
    FILE* f = fopen("leaderboard.txt","r");
    if(!f){ InitRank(); return; }
    for(int i=0;i<5;i++) fscanf(f,"%s %d",rankNames[i],&rankScores[i]);
    fclose(f);
}

void SaveRank(){
    FILE* f=fopen("leaderboard.txt","w");
    for(int i=0;i<5;i++) fprintf(f,"%s %d\n",rankNames[i],rankScores[i]);
    fclose(f);
}

void ShowRank(){
    cout << "\n===== LEADERBOARD =====\n";
    printf("%-5s%-8s%-10s\n","Rank","Score","Name");
    for(int i=0;i<5;i++)
        printf("%-5d%-8d%-10s\n",i+1,rankScores[i],rankNames[i]);
    cout << "=======================\n";
}

void UpdateRank(int currentScore){
    int idx=-1;
    for(int i=0;i<5;i++) if(currentScore>rankScores[i]){ idx=i; break;}
    if(idx!=-1){
        ShowCursor();
        cout<<"\nEnter your name (no spaces): ";
        char name[20];
        cin>>name;
        for(int i=4;i>idx;i--){
            rankScores[i]=rankScores[i-1];
            for(int j=0;j<20;j++) rankNames[i][j]=rankNames[i-1][j];
        }
        rankScores[idx]=currentScore;
        for(int j=0;j<20;j++) rankNames[idx][j]=name[j];
        SaveRank();
        ShowRank();
    } else ShowRank();
}

// 新增：重置排行榜
void ResetRank() {
    InitRank();
    SaveRank();
}

// ================= 遊戲初始化 =================
void Setup(){
    gameOver=false;
    dir=STOP;
    score=0;
    nTail=1;
    snakeX[0]=WIDTH/2;
    snakeY[0]=HEIGHT/2;
    srand((unsigned)time(0));
    fruitX=rand()%(WIDTH-2)+1;
    fruitY=rand()%(HEIGHT-2)+1;
    HideCursor();
}

// ================= 遊戲繪圖 =================
void Draw(){
    GotoXY(0,0);
    for(int i=0;i<WIDTH+2;i++) cout<<"#"; cout<<"\n";
    for(int i=0;i<HEIGHT;i++){
        for(int j=0;j<WIDTH;j++){
            if(j==0) cout<<"#";
            if(i==snakeY[0] && j==snakeX[0]) cout<<"&";
            else if(i==fruitY && j==fruitX) cout<<"$";
            else{
                bool print=false;
                for(int k=1;k<nTail;k++)
                    if(snakeX[k]==j && snakeY[k]==i){cout<<"o";print=true;break;}
                if(!print) cout<<" ";
            }
            if(j==WIDTH-1) cout<<"#";
        }
        cout<<"\n";
    }
    for(int i=0;i<WIDTH+2;i++) cout<<"#"; cout<<"\n";
    cout<<"Score: "<<score<<"\nPress 'x' to quit.\n";
}

// ================= 輸入偵測 =================
void Input(){
    if(_kbhit()){
        switch(_getch()){
            case 'a': if(dir!=RIGHT) {dir=LEFT; break;}
            case 'd': if(dir!=LEFT) {dir=RIGHT; break;}
            case 'w': if(dir!=DOWN) {dir=UP; break;}
            case 's': if(dir!=UP) {dir=DOWN; break;}
            case 'x': gameOver=true; break;
        }
    }
}

// ================= 遊戲邏輯 =================
void Logic(){
    if(dir==STOP) return;

    for(int i=nTail-1;i>0;i--){snakeX[i]=snakeX[i-1]; snakeY[i]=snakeY[i-1];}

    switch(dir){
        case LEFT: snakeX[0]--; break;
        case RIGHT: snakeX[0]++; break;
        case UP: snakeY[0]--; break;
        case DOWN: snakeY[0]++; break;
    }

    if(snakeX[0]<0 || snakeX[0]>=WIDTH || snakeY[0]<0 || snakeY[0]>=HEIGHT) gameOver=true;
    for(int i=1;i<nTail;i++) if(snakeX[i]==snakeX[0] && snakeY[i]==snakeY[0]) gameOver=true;

    if(snakeX[0]==fruitX && snakeY[0]==fruitY){
        score+=10;
        if(nTail<MAX_SIZE){snakeX[nTail]=snakeX[nTail-1]; snakeY[nTail]=snakeY[nTail-1]; nTail++;}

        bool onSnake=true;
        while(onSnake){
            onSnake=false;
            fruitX=rand()%WIDTH; fruitY=rand()%HEIGHT;
            for(int k=0;k<nTail;k++)
                if(snakeX[k]==fruitX && snakeY[k]==fruitY) onSnake=true;
        }

        for(int i=0;i<nTail/2;i++){
            int tx=snakeX[i]; snakeX[i]=snakeX[nTail-1-i]; snakeX[nTail-1-i]=tx;
            int ty=snakeY[i]; snakeY[i]=snakeY[nTail-1-i]; snakeY[nTail-1-i]=ty;
        }

        if(nTail>1){
            int diffIndex=-1;
            for(int k=1;k<nTail;k++){
                if(snakeX[k]!=snakeX[0] || snakeY[k]!=snakeY[0]){ diffIndex=k; break;}
            }
            if(diffIndex!=-1){
                if(snakeX[0]>snakeX[diffIndex]) dir=RIGHT;
                else if(snakeX[0]<snakeX[diffIndex]) dir=LEFT;
                else if(snakeY[0]>snakeY[diffIndex]) dir=DOWN;
                else if(snakeY[0]<snakeY[diffIndex]) dir=UP;
            }
        }

        if(nTail>=WIDTH*HEIGHT) gameOver=true;
    }
}

// ================= 主程式 =================
int main(){
    LoadRank();
    char choice='y';
    while(choice=='y' || choice=='Y'){
        Setup();
        int speed=200; // <-- 改成 200，速度比較慢
        while(!gameOver){
            Draw();
            Input();
            Logic();
            Sleep(speed);
        }
        GotoXY(0, HEIGHT+4);
        cout<<"GAME OVER! Score: "<<score<<"\n";
        UpdateRank(score);

        // 新增：結束選項
        cout << "\n[y] Play again  [r] Reset rank  [n] Exit : ";
        choice = _getch();
        cout << choice << "\n";

        if (choice == 'r' || choice == 'R') {
            ResetRank();
            cout << "Leaderboard reset!\n";
            choice = 'y'; // 重置後自動再玩一次
        }
    }
    return 0;
}