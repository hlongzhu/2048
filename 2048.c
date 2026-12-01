// ldd: -lncurses
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>
typedef struct { // touche clavier 
  int up;
  int down;
  int left;
  int right;
  int backspace;
} key;

unsigned int score=0;
unsigned int board[4][4];
void INIT_2048 () { // ecran 
initscr();
raw();// 设置输入模式为原始模式
keypad(stdscr, TRUE);// 启用特殊按键的捕捉
noecho();// 关闭输入回显
srand(time(NULL)); // 初始化随机数种子
}

void DONE_2048() {// 结束 2048 游戏 
endwin(); // 关闭 屏幕
exit(0);// 退出程序
}


void init_board(){ 
  
  for(int ligne=0;ligne<4;ligne++){
    for(int colonne=0;colonne<4;colonne++){
      board[ligne][colonne]=0;// rempli tab 0
    }
  } 
}

void display_board(){//tableau
  move(0,0); //	déplace le curseur dans le coin supérieur gauche du terminal
  printw("== 2048 =============================\n");
  printw("====================== score: %7i\n", score);
  printw("\n");
  printw("+--------+--------+--------+--------+\n");
  for (int row=0; row<4; row++) {
    printw("|        |        |        |        |\n");
    printw("|");
    for (int col=0; col<4; col++) {
      if (board[row][col]) { // tableau différent de 0 ,écrit sa valeur dans les cases 输出每个格子的值
        printw(" %5i  |", board[row][col]);
      } else { // si valeur =0; affiché vide 输出空格子
        printw("        |");
      }
    }
    printw("\n");
    printw("|        |        |        |        |\n");
    printw("+--------+--------+--------+--------+\n");
  }
  printw("\n");
  refresh();// 刷新屏幕
}
int count_empty(){//renvoie case libre
  int valeur=0;// nb case vide 记录空格子的数量 
  for(int ligne=0;ligne<4;ligne++){
    for(int colonne=0;colonne<4;colonne++){
     if(board[ligne][colonne]==0){ // 检查当前格子是否为空（值为0）
       valeur=valeur+1;//计算空格子的数量
     }
    }
  }
  return valeur;
}

void add_two(int empty){//ajouter un deux au tableau
  int num=0;
  srand(time(NULL));//prendre heure pour alétoire 设置随机数种子
  int n=rand() % empty;//Le nb max de valeur aléatoire ex empty 10 empty 9 div eucle  生成一个随机数
  for(int ligne=0;ligne<4;ligne++){
    for(int colonne=0;colonne<4;colonne++){
      if(board[ligne][colonne]==0){ // verifer si c'est case vide
        if(num==n){//n eme case
          board[ligne][colonne]=2;//transforme case en 2 在随机选择的空格子中生成一个2
        }
        num=num+1;//comté case vide 记录空格子的数量
      }
    }
  }
}
 
int game_over(int add){ 
  int vide=count_empty(); // 计算空格子的数量
  if(vide==0){ // 如果没有空格子了，游戏结束
    return 1;
  }
  else if(add==1){
    add_two(vide);// 在空格子中添加一个2
    display_board();// 当游戏没有结束时，不断循环
  }
  return 0;
}

int shift_board(){ //décale
  int resultat=0;//用于标记游戏板是否发生了变化的变量，初始值为0
  for(int i=0;i<4;i++){ //tab  à 4 case 遍历游戏板的每一行，以便对每一行的数字进行移动。
    for(int j=3;j>0;j--){//ligne de tableau comparé avec case precedant 从当前行的最后一个格子开始，向左遍历每一个格子，以便对当前行的数字进行移动。跳过第一列，因为无法向左移动
      for(int k=0;k<3;k++){ // permet de corriger bug si y a +sieur val sur j 检查当前格子的左侧格子是否为空,避免将一个数字移动到左侧格子时，由于该格子的左侧格子不为空而无法继续移动
        if(board[i][j]!=0){  //首先检查当前格子是否不为0，即是否为数字。如果是数字，则检查左侧格子是否为空（值为0）。
          if(board[i][j-1]==0){ 
            board[i][j-1]=board[i][j];//如果左侧格子为空，则将当前格子的值移动到左侧格子，并将当前格子的值设为0，表示当前格子已经移动。
            board[i][j]=0;
            resultat=1; //设置为1，表示游戏板已经发生了变化
          }
        }
      }
    }
  }
  return resultat;//指示游戏板是否发生了变化。
}


 
  
int update_board(){// 更新游戏棋盘，合并相邻相同数字并计分
  int resultat;// 用于标记游戏板是否发生了变化
  resultat=shift_board();// 先进行数字的移动，返回值表示是否有移动发生
  for(int i=0;i<4;i++){// 遍历游戏板的每个格子，检查是否有相邻的相同数字需要合并
    for(int j=0;j<4;j++){
        if(board[i][j]!=0){  // 如果当前格子不为空
          if(board[i][j+1]==board[i][j]){// 如果右边格子和当前格子的值相同
            board[i][j]=board[i][j]+board[i][j+1];// 将当前格子的值加上右边格子的值 combiné
            board[i][j+1]=0;// 将右边格子的值归0
            score +=board[i][j];// 更新分数
            resultat=1;// 标记游戏板发生了变化
          }
        }
    }
  }
    if (shift_board()==1) {// 再次进行数字的移动，确保合并后的数字能够靠边对齐 verifier 
    return resultat;}// 返回是否有更新发生

          
}
        
key get_key(){// touche clavier 
  key f;
  int tem=getch();
  if(tem==KEY_UP){
    f.up=1;
    return f;
  }
   if(tem==KEY_DOWN){
    f.down=1;
    return f;
   }
   if(tem==KEY_LEFT){
    f.left=1;
    return f;
   }
   if(tem==KEY_RIGHT){
    f.right=1;
    return f;
   }
   if(tem==KEY_BACKSPACE){
    f.backspace=1;
    return f;
   }
  return f;

}

void swap(int a1,int a2,int b1, int b2 ){ // échanger deux val  交换游戏棋盘中两个位置的值
  int temp = board[a1][a2];// 临时变量 temp 存储第一个位置的值
   board[a1][a2]= board[b1][b2]; // 将第一个位置的值替换为第二个位置的值
   board[b1][b2]=temp;// 将第二个位置的值替换为临时变量中存储的值
}
void mirror_board(){ //交换每一行的第一个和最后一个位置的值，以及第二个和倒数第二个位置的值
  int i,t;
  for(i=0;i<4;i++){
    swap(i,0,i,3);// 将当前行的第一个位置的值与最后一个位置的值交换
    swap(i,1,i,2);// 将当前行的第二个位置的值与倒数第二个位置的值交换
    
    
  }
}
void pivot_board(){// échange chaque case (i,j) du plateau avec la case (j,i)
  int i,j;
  for(i=0;i<3;i++){
    for(j=1+i;j<4;j++){
     
      swap(i,j,j,i);// 将当前位置的值与对角位置的值进行交换
    }
  }
}

int play(key dir){ // permet de utlise cree precedant pour jouer 
  int resultat=0;
  if(dir.left==1){// 如果选择的方向是向左
    resultat=update_board();// 更新游戏板，将值向左移动
  }
  else if (dir.right==1){// droite 
    mirror_board();// 对游戏板进行水平镜像
    resultat=update_board();// 更新游戏板，将值向左移动（镜像后）
    mirror_board();// 更新后恢复游戏板原样
  }else if(dir.up==1){ 
    mirror_board();//对游戏板进行水平镜像
    pivot_board();// 对游戏板进行顺时针旋转90度
    resultat=update_board();//更新游戏板，将值向左移动（镜像和旋转后）
    pivot_board();
    mirror_board();
  }else if (dir.down==1){ //bas
    pivot_board();
    mirror_board();
    resultat=update_board();//将值向左移动（旋转和镜像后）
    mirror_board();
    pivot_board();
  }
  return 1;// 返回1以表示游戏继续

}

  
    
 
int main(){
  INIT_2048();
  init_board();
  int add=1;//将新图块添加到游戏板中
  key button;// enregistre clavier appuyer 
  while(!game_over(add)){// 当游戏没有结束时，不断循环
     getch();// 获取键盘输入
    button=get_key();// 获取玩家按下的键盘按键信息
    play(button);// 根据玩家的按键信息执行游戏操作
     
    
  }
    
  
}