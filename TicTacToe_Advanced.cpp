
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

char board[3][3];
char currentPlayer='X';

void resetBoard(){
    char c='1';
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j]=c++;
    currentPlayer='X';
}

void displayBoard(){
    cout<<"\n-------------\n";
    for(int i=0;i<3;i++){
        cout<<"| ";
        for(int j=0;j<3;j++) cout<<board[i][j]<<" | ";
        cout<<"\n-------------\n";
    }
}

bool makeMove(int pos,char p){
    if(pos<1||pos>9) return false;
    int r=(pos-1)/3,c=(pos-1)%3;
    if(board[r][c]=='X'||board[r][c]=='O') return false;
    board[r][c]=p;
    return true;
}

bool win(){
    for(int i=0;i<3;i++)
        if(board[i][0]==board[i][1]&&board[i][1]==board[i][2]) return true;
    for(int i=0;i<3;i++)
        if(board[0][i]==board[1][i]&&board[1][i]==board[2][i]) return true;
    if(board[0][0]==board[1][1]&&board[1][1]==board[2][2]) return true;
    if(board[0][2]==board[1][1]&&board[1][1]==board[2][0]) return true;
    return false;
}

bool draw(){
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j]!='X'&&board[i][j]!='O') return false;
    return true;
}

void computerMove(){
    int pos;
    do{
        pos=rand()%9+1;
    }while(!makeMove(pos,'O'));
    cout<<"Computer chose: "<<pos<<"\n";
}

void playerVsPlayer(){
    resetBoard();
    while(true){
        displayBoard();
        int p;
        cout<<"Player "<<currentPlayer<<" enter position: ";
        cin>>p;
        if(!makeMove(p,currentPlayer)){ cout<<"Invalid move!\n"; continue; }
        if(win()){ displayBoard(); cout<<"Player "<<currentPlayer<<" Wins!\n"; break; }
        if(draw()){ displayBoard(); cout<<"Match Draw!\n"; break; }
        currentPlayer=(currentPlayer=='X')?'O':'X';
    }
}

void playerVsComputer(){
    resetBoard();
    while(true){
        displayBoard();
        int p;
        cout<<"Your move (X): ";
        cin>>p;
        if(!makeMove(p,'X')){ cout<<"Invalid move!\n"; continue; }
        if(win()){ displayBoard(); cout<<"You Win!\n"; break; }
        if(draw()){ displayBoard(); cout<<"Draw!\n"; break; }
        computerMove();
        if(win()){ displayBoard(); cout<<"Computer Wins!\n"; break; }
        if(draw()){ displayBoard(); cout<<"Draw!\n"; break; }
    }
}

int main(){
    srand(time(0));
    char again='Y';
    while(again=='Y'||again=='y'){
        int ch;
        cout<<"\n===== TIC TAC TOE =====\n";
        cout<<"1. Player vs Computer\n";
        cout<<"2. Player vs Player\n";
        cout<<"3. Exit\n";
        cout<<"Enter choice: ";
        cin>>ch;
        if(ch==1) playerVsComputer();
        else if(ch==2) playerVsPlayer();
        else break;
        cout<<"\nPlay Again? (Y/N): ";
        cin>>again;
    }
    cout<<"Thanks for playing!\n";
    return 0;
}
