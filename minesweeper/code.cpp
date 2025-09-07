#include<iostream>
#include<conio.h>
#include<dos.h>
#include<stdlib.h>
#include<string.h>
#include <windows.h>
#include <time.h>
#include <vector>
#include <thread>
#include <fstream>
#include <set>
#include <queue>
using namespace std;
HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD CursorPosition;
/////////////////////////////////////
bool lang; // 0 - english, 1 - vietnamese
string username;
string setting_x,setting_y,setting_mines, setting_lang;
string setting_text1,setting_text2,setting_text3,setting_text4;
string menu_play,menu_settings,menu_exit;
string game_choice1,game_choice2,game_choice3;
string game_text1,game_text2,game_text3,game_text4,game_text5;
string your_choice;
/////////////////////////////////////
int x,y,mines;
set <pair<int,int>> flagged;
set <pair<int,int>> mines_pos;
void gotoxy(int x, int y)
{
	CursorPosition.X = x;
	CursorPosition.Y = y;
	SetConsoleCursorPosition(console, CursorPosition);
}
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void setColor(int foreground, int background) {
    int color = (background << 4) | foreground;
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(consoleHandle, &info);
    info.bVisible = FALSE;  // ẩn con trỏ
    SetConsoleCursorInfo(consoleHandle, &info);
}

pair <int, int> cursor={0,0};
int field[30][30];
void set_up_mines(int cnt, int x,int y){
    // 0 - unknown
    // 1 - mine
    // 2 - revealed
    srand(time(0));
    for (int i=0;i<=x;i++){
        for (int j=0;j<=y;j++){
            field[i][j]=0;
        }
    }
    while (cnt--){
        int a=rand()%x;
        int b=rand()%y;
        if (field[a][b]==1){
            cnt++;
        }
        field[a][b]=1;
        mines_pos.insert({a,b});
    }
}
void get_lang() {
    ifstream fin("setting.txt");
    fin >> lang;
    fin.close();
}
void language(bool &lang){
    if (lang==0){
        your_choice="Your choice: ";
        setting_lang="Language: English";
        menu_play="Play";
        menu_settings="Settings";
        menu_exit="Exit";
        setting_x="Width: ";
        setting_y="Height: ";
        setting_mines="Mines: ";
        setting_text1="Press 1 to change language";
        setting_text2="Press 2 to change width and height";
        setting_text3="Press 3 to change mines";
        setting_text4="press any other key to return menu";
        game_text1="Use wasd to move cursor";
        game_text2="Use space to inspect";
        game_text3="mines count: ";
        game_text4="flagged: ";
        game_text5="press K to end game";
        game_choice1="1. reveal";
        game_choice2="2. flag/unflag";
        game_choice3="3. exit";
    }
    else{
        your_choice="Lua chon cua ban: ";
        setting_lang="Ngon ngu: Tieng Viet";
        menu_play="Choi";
        menu_settings="Cai dat";
        menu_exit="Thoat";
        setting_x="Chieu rong: ";
        setting_y="Chieu cao: ";
        setting_mines="So bom: ";
        setting_text1="Nhan 1 de doi ngon ngu";
        setting_text2="Nhan 2 de doi chieu rong va chieu cao";
        setting_text3="Nhan 3 de doi so bom";
        setting_text4="Nhan phim bat ky de tro ve menu";
        game_text1="Su dung wasd de di chuyen con tro";
        game_text3="so bom: ";
        game_text4="da danh dau: ";
        game_text2="Su dung phim space de mo o";
        game_text5="Nhan K de ket thuc tro choi";
        game_choice1="1. mo";
        game_choice2="2. danh dau/bo danh dau";
        game_choice3="3. thoat";
    }
}
void bfs_reveal(int sx, int sy) {
    queue<pair<int,int>> q;
    q.push({sx, sy});
    field[sx][sy] = 2;
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [x0, y0] = q.front();
        q.pop();

        int cnt = 0;
        for (int dx2 = -1; dx2 <= 1; dx2++) {
            for (int dy2 = -1; dy2 <= 1; dy2++) {
                if (dx2 == 0 && dy2 == 0) continue;
                int nx = x0 + dx2, ny = y0 + dy2;
                if (nx >= 0 && nx < x && ny >= 0 && ny < y) {
                    if (field[nx][ny] == 1) cnt++;
                }
            }
        }
        if (cnt == 0) {
            for (int dir = 0; dir < 4; dir++) {
                int nx = x0 + dx[dir], ny = y0 + dy[dir];
                if (nx >= 0 && nx < x && ny >= 0 && ny < y) {
                    if (field[nx][ny] == 0) {
                        field[nx][ny] = 2;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
}
void victory(){
	system("cls");
    string sign;
	if (lang==0){
        sign="shift accomplished";
    }
    else{
        sign="ca lam viec ket thuc";
    }
	gotoxy(5,3);
	for (int i=0;i<sign.length();i++){
		cout<<sign[i];
		Sleep(150);
	}
	Sleep(1500);
	system("cls");
	cout<<endl;
	cout<<"\t\t--------------------------"<<endl;
	cout<<"\t\t-------- You Win! -------"<<endl;
	cout<<"\t\t--------------------------"<<endl<<endl;
	Sleep(1000);
    cout<<"\t\tPress any key to go back to menu.";
    getch();
}
void config(){
    system("cls");
    ifstream fin("setting.txt");
    fin >> lang;
    int x,y,mines;
    fin >> x >> y >> mines;
    fin.close();
    language(lang);
    gotoxy (3,3); cout << setting_lang;
    gotoxy (3,5); cout << setting_x<<x;
    gotoxy (3,6); cout << setting_y<<y;
    gotoxy (3,7); cout << setting_mines<<mines;
    gotoxy (3,9); cout << setting_text1;
    gotoxy (3,10); cout << setting_text2;
    gotoxy (3,11); cout << setting_text3;
    gotoxy (3,12); cout << setting_text4;
    char c=getch();
    if (c=='1'){
        lang=!lang;
        ofstream fout("setting.txt");
        fout << lang << endl;
        fout << x << endl;
        fout << y << endl;
        fout << mines << endl;
        fout.close();
    }
    else if (c=='2'){
        system("cls");
        if (lang==0){
            cout <<"Enter width and height with ab xy format\n";
            cin >> x >> y;
        }
        else{
            cout <<"Nhap chieu rong va chieu cao voi dinh dang ab xy\n";
            cin >> x >> y;
        }
        if (x<5) x=5;
        if (y<5) y=5;
        if (x>30) x=30;
        if (y>30) y=30;
        ofstream fout("setting.txt");
        fout << lang << endl;
        fout << x << endl;
        fout << y << endl;
        fout << mines << endl;
        fout.close();
    }
    else if (c=='3'){
        system("cls");
        if (lang==0){
            cout <<"Enter number of mines\n";
            cin >> mines;
        }
        else{
            cout <<"Nhap so bom\n";
            cin >> mines;
        }
        if (mines<1) mines=1;
        if (mines> (x*y-1)) mines=x*y-1;
        ofstream fout("setting.txt");
        fout << lang << endl;
        fout << x << endl;
        fout << y << endl;
        fout << mines << endl;
        fout.close();
    }
    
}
void print() {
    system("cls");
    for (int j = 0; j < y; j++) {
        for (int i = 0; i < x; i++) {
            int bg = 0; // mặc định nền đen
            if (i == cursor.first && j == cursor.second) {
                bg = 14; // nền vàng cho con trỏ
            }

            if (flagged.count({i, j}) > 0) {
                setColor(2, bg); // F: chữ xanh lá sáng
                cout << 'F';
            }
            else if (field[i][j] == 0 || field[i][j] == 1) {
                setColor(7, bg); // ô chưa mở
                cout << '.';
            }
            else if (field[i][j] == 2) {
                int cnt = 0;
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (i + dx >= 0 && i + dx < x && j + dy >= 0 && j + dy < y) {
                            if (field[i + dx][j + dy] == 1) cnt++;
                        }
                    }
                }
                if (cnt == 0) {
                    setColor(7, bg);
                    cout << ' ';
                }
                else {
                    setColor(7, bg);
                    cout << cnt;
                }
            }

            cout << ' ';
            setColor(7, 0); // reset về mặc định (trắng trên đen)
        }
        cout << endl;
    }
    gotoxy(0, y + 2);
    cout << game_text1;
    gotoxy(0, y + 3);
    cout << game_text2;
}

void gameover() {
    system("cls");
	Sleep(3000);
    for (int j = 0; j < y; j++) {
        for (int i = 0; i < x; i++) {
            int bg = 0;
            if (i == cursor.first && j == cursor.second) {
                bg = 14; // nền vàng cho con trỏ
            }

            if (flagged.count({i, j}) > 0) {
                setColor(2, bg); // F: chữ xanh lá sáng
                cout << 'F';
            }
            else if (field[i][j] == 1) {
                setColor(12, bg); // bom: đỏ sáng
                cout << 'O';
            }
            else if (field[i][j] == 0) {
                setColor(7, bg);
                cout << '.';
            }
            else if (field[i][j] == 2) {
                int cnt = 0;
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (i + dx >= 0 && i + dx < x && j + dy >= 0 && j + dy < y) {
                            if (field[i + dx][j + dy] == 1) cnt++;
                        }
                    }
                }
                if (cnt == 0) {
                    setColor(7, bg);
                    cout << ' ';
                }
                else {
                    setColor(7, bg);
                    cout << cnt;
                }
            }

            cout << ' ';
            setColor(7, 0);
        }
        cout << endl;
    }
    Sleep(3000);
    system("cls");
    Sleep(3000);
}

void show_stat(int flag, int mine_cnt){
    gotoxy(x*2 +3, 5); cout << game_text3 << mine_cnt;
    gotoxy(x*2 +3, 6); cout << game_text4 << flag;
}
void play(){
    ifstream fin("setting.txt");
    fin >> lang;
    fin >> x >> y >> mines;
    fin.close();
    flagged.clear();
    mines_pos.clear();
    set_up_mines(mines,x,y);
    cursor={0,0};
    int cnt_flag=0;
    int cnt_revealed=0;
    while (true){
        system("cls");
        print();
        show_stat(cnt_flag,mines);
        if (cnt_flag==mines){
            gotoxy(x*2 +3, 7);  cout <<game_text5;
        }
        char c=getch();
        if (c=='w' && cursor.second>0){
            cursor.second--;
        }
        if (c=='s' && cursor.second<y-1){
            cursor.second++;
        }
        if (c=='a' && cursor.first>0){
            cursor.first--;
        }
        if (c=='d' && cursor.first<x-1){
            cursor.first++;
        }
        if (c=='q'){
            break;
        }
        
        if (cnt_flag==mines&&c=='k'){
            if (flagged==mines_pos){
                victory();
                return;
            }
            else {
                gameover();
                return;
            }
        }
        if (c==' '){
            system("cls");
            gotoxy(3,3); cout <<game_choice1;
            gotoxy(3,4); cout <<game_choice2;
            gotoxy(3,5); cout <<game_choice3;
            char choice=getch();
            // 
            if (choice=='1'){
                if (field[cursor.first][cursor.second]==1){
                    gameover();
                    return;
                }
                else {
                    field[cursor.first][cursor.second]=2;
                    // expand:
                    bfs_reveal(cursor.first,cursor.second);
                }
            }
            else if (choice=='2'){
                if (flagged.count({cursor.first,cursor.second})>0){
                    flagged.erase({cursor.first,cursor.second});
                    cnt_flag--;
                }
                else{
                    if (cnt_flag<mines && field[cursor.first][cursor.second]!=2){
                        flagged.insert({cursor.first,cursor.second});
                        cnt_flag++;
                    }
                }
            }
            else if (choice=='3'){
                continue;
            }

        }
    }
}
int main(){
    hideCursor();
    while (true){
        get_lang();
        language(lang);
        system("cls");
        gotoxy (3,3); cout <<"--------------------";
        gotoxy (3,4); cout <<"|   MINESWEEPER    |";
        gotoxy (3,5); cout <<"--------------------";
        gotoxy (17,6); cout <<"c++";
        gotoxy (3,7); cout <<"1. " << menu_play;
        gotoxy (3,8); cout <<"2. " << menu_settings;
        gotoxy (3,9); cout <<"3. " << menu_exit;

        char c=getch();
        if (c=='1'){
            play();
        }
        if (c=='2'){
            config();
        }
        if (c=='3'){
            exit(0);
        }
    }

}
