#include <iostream>
#include <iomanip>
#include <conio.h>
#include <cctype>
#include <windows.h>
#include <fstream>
#include<string>

using namespace std;
const int Size = 10;
// function prototypes
void initialization(char arr[][Size]);
int continu();
void HNMp2();
void HNMp1();
void board(char arr[][Size]);
void starting();
void shipCoords1();
void shipCoords2();
void player1();
void player2();
void instructions();
void playteim();
void checkmate();
void rwfile();
// global variables

char arr[Size][Size];
char arr2[Size][Size];
char arr3[Size][Size];
char arr4[Size][Size];
int row,col;
int hitp1=0, hitp2=0;
int missesp1=0, missesp2=0;
ofstream wgameLog;
ifstream rgameLog;
 HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
struct shipdata
{
  char placement;
  int r, c,r1,c1,r2,c2;
};
shipdata p1sd[3], p2sd[3];


// INTRO FUNCTIONS
void starting()
{
    cout << setw(30) << right << "BATTLESHIP" << endl << endl;
    cout << "Place your ship without showing it to your opponent." << endl;
    cout << "And take turns guessing your opponent's ship location."<<endl<< endl;
    cout<<"Press any key to continue: ";
    getche();
              system("CLS"); // used for clear screen
        initialization(arr);
}
int continu()
{
    char a;
    cout << endl << "Click any key to play again, or enter ! to quit: ";
    a=getche();
    if (a == '!')
    {
       cout << endl << "Game exited successfully. ";
       return 0;
    }
    else
    {
        system("CLS"); // used for clear screen
        initialization(arr);
        return 1;
    }
}
void instructions()
{
    cout << "INSTRUCTIONS: " <<endl<< endl;
    cout << "1) You have 3 ships, each one being 1x3 or 3x1 in length. " << endl;
    cout << "2) Enter 'H' for horizontal placement or 'V' for vertical placement." << endl;
    cout << "3) Enter the coordinates of the row number first, followed by the column number. " << endl;
    cout << "NOTE: Your ship will be placed horizontally right for 'H' and vertically downward for 'V'" << endl<<endl;
}
void checkmate()
{
      if(hitp2==9)
    {
        board(arr4);
        cout << "PLAYER 2 CONQUERED THE SEAS! " << endl;
        cout << "Player 1 has no aura points left." << endl;
        cout << setw(20) << "MATCH OVER" <<endl<<endl;
        wgameLog << "==== WINNER: PLAYER 2 ===="<< endl;
        wgameLog << "==========================" << endl;
        rwfile();
    }
     else if(hitp1==9)
    {
        board(arr3);
        cout << "PLAYER 1 CONQUERED THE SEAS! " << endl;
        cout << "Player 2 has no aura points left." << endl;
        cout << setw(20) << "MATCH OVER" <<endl<<endl;
        wgameLog << "==== WINNER: PLAYER 1 ===="<< endl;
        wgameLog << "==========================" << endl;
        rwfile();
    }
}
void rwfile()
{
     string line;
        wgameLog << "Player 1" << endl;
        wgameLog << "Total moves: " << hitp1+missesp1 << endl;
        wgameLog << "Total hits: " << hitp1 << endl;
        wgameLog << "Total misses: " << missesp1 << endl<<endl;
        wgameLog << "Player 2 " << endl;
        wgameLog << "Total moves: " << hitp2+missesp2 << endl;
        wgameLog << "Total hits: " << hitp2 << endl;
        wgameLog << "Total misses: " << missesp2 << endl;
        wgameLog << "==========================" << endl;
        while(!rgameLog.eof())
        {
          getline(rgameLog, line);
          cout << line<<endl;
        }
}
// BOARDS AND INITIALIZATIONS

void initialization(char arr[][Size]) //initialize board for player ship entry
{
    int r, c;
    for (r = 0; r < Size; r++)
    {
        for (c = 0; c < Size; c++)
        {
            arr[r][c] = '.';
        }
    }
}
void board(char arr[][Size])     // board display for player
{
    for (int c = 0; c < Size; c++)
    {
        cout << setw(4) << c;  // extra space for separation
    }
    cout << endl;

    // Print top border
    cout << "  +";
    for (int c = 0; c < Size; c++)
        cout << "---+";
    cout << endl;

    // Print rows
    for (int r = 0; r < Size; r++)
    {
        cout << r << " |";  // row number
        for (int c = 0; c < Size; c++)
        {
            if(arr[r][c]=='x')
            {
                SetConsoleTextAttribute(h,12);
                cout << setw(3) << arr[r][c];
                SetConsoleTextAttribute(h,7);
            }
            else if(arr[r][c]=='O')
            {
                SetConsoleTextAttribute(h,9);
                cout << setw(3) << arr[r][c];
                SetConsoleTextAttribute(h,7);
            }
            else if(arr[r][c]=='X')
            {
                SetConsoleTextAttribute(h,4);
                cout << setw(3) << arr[r][c];
                SetConsoleTextAttribute(h,7);
            }
            else
            {
                cout << setw(3) << arr[r][c];
            }
            cout<<"|";
        }
        cout << endl;
        //row separator
        cout << "  +";
        for (int c = 0; c < Size; c++)
            cout << "---+";
        cout << endl;
    }
}
//----------------------------------------------------------------------------
//------------------PLAYER 1 FUNCTIONS----------------------------------------
//----------------------------------------------------------------------------
void shipCoords1()
{
    for(int shipno=0; shipno<=2; shipno++)
    {
        cout << "Ship "<<shipno+1 << endl;
        do
        {
            cout << "Enter 'H' or 'V':";
            cin >> p1sd[shipno].placement;
            cin.ignore(100,'\n'); //to ignore multiple inputs
            p1sd[shipno].placement=toupper(p1sd[shipno].placement);
        } while (!(p1sd[shipno].placement == 'H' || p1sd[shipno].placement == 'V'));

        if (p1sd[shipno].placement == 'H')
        {
            do
            {
                do
                {
                inputrh1: // for horizontal row
                    cout << "Enter row number(0-9): ";
                    cin >> p1sd[shipno].r;
                    if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputrh1;
                    }
                    cin.ignore(100,'\n');
                }while (p1sd[shipno].r > 9 || p1sd[shipno].r < 0);

                do
                {
                inputch1: //for horizontal column
                    cout << "Enter column number(0-7): ";
                    cin >> p1sd[shipno].c;
                     if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputch1;
                    }
                    cin.ignore(100,'\n');
                } while (p1sd[shipno].c > 7 || p1sd[shipno].c < 0);
                if(arr[p1sd[shipno].r][p1sd[shipno].c] == 'x' || arr[p1sd[shipno].r][p1sd[shipno].c+1] == 'x' || arr[p1sd[shipno].r][p1sd[shipno].c+2] == 'x')
                {
                    cout << "ERROR: Ship overlaps another ship! Try again.\n\n";
                }
            }while(arr[p1sd[shipno].r][p1sd[shipno].c] == 'x' || arr[p1sd[shipno].r][p1sd[shipno].c+1] == 'x' || arr[p1sd[shipno].r][p1sd[shipno].c+2] == 'x');

            p1sd[shipno].r1=p1sd[shipno].r;
            p1sd[shipno].r2=p1sd[shipno].r;
            p1sd[shipno].c1=p1sd[shipno].c+1;
            p1sd[shipno].c2=p1sd[shipno].c1+1;

            arr[p1sd[shipno].r][p1sd[shipno].c]='x';
            arr[p1sd[shipno].r1][p1sd[shipno].c1]='x';
            arr[p1sd[shipno].r2][p1sd[shipno].c2]='x';
        }
        else
        {
           do
           {
            do
            {
            inputrv1: //for vertical row
                cout << "Enter row number(0-7): ";
                cin >> p1sd[shipno].r;
                 if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputrv1;
                    }
                    cin.ignore(100,'\n');
            } while (p1sd[shipno].r > 7 || p1sd[shipno].r < 0);
            do
            {
            inputcv1:
                cout << "Enter column number(0-9): ";
                cin >> p1sd[shipno].c;
                 if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputcv1;
                    }
                    cin.ignore(100,'\n');
            } while (p1sd[shipno].c > 9 || p1sd[shipno].c < 0);
            if(arr[p1sd[shipno].r][p1sd[shipno].c] == 'x' || arr[p1sd[shipno].r+1][p1sd[shipno].c] == 'x' || arr[p1sd[shipno].r+2][p1sd[shipno].c] == 'x')

                {
                    cout << "ERROR: Ship overlaps another ship! Try again.\n\n";
                }
        }while(arr[p1sd[shipno].r][p1sd[shipno].c] == 'x' || arr[p1sd[shipno].r+1][p1sd[shipno].c] == 'x' || arr[p1sd[shipno].r+2][p1sd[shipno].c] == 'x');

            p1sd[shipno].r1=p1sd[shipno].r+1;
            p1sd[shipno].r2=p1sd[shipno].r1+1;
            p1sd[shipno].c1=p1sd[shipno].c;
            p1sd[shipno].c2=p1sd[shipno].c;

            arr[p1sd[shipno].r][p1sd[shipno].c]='x';
            arr[p1sd[shipno].r1][p1sd[shipno].c1]='x';
            arr[p1sd[shipno].r2][p1sd[shipno].c2]='x';
        }

}
}
void player1()
{
    cout << setw(50) << right << "HIDE YOUR SCREEN FROM PLAYER 2" << endl;
    instructions();
    board(arr);
    cout<<"Place your ships"<<endl<<endl;
    shipCoords1();
    board(arr);
    cout << "Press any key to continue: ";
    char c;
    c=getche();
    system("CLS");
}
void HNMp1()
{
    board(arr3);
    cout << setw(20) << "PLAYER 1" << endl;
    while (true)   // for validation
    {
        do {
            hitrw1:
            cout << "Enter row(0-9): ";
            cin >> row;
              if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto hitrw1;
                    }
            cin.ignore(100,'\n');
        } while (row > 9 || row < 0);

        do {
        hitcw1:
            cout << "Enter column(0-9): ";
            cin >> col;
              if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto hitcw1;
                    }
            cin.ignore(100,'\n');
        } while (col > 9 || col < 0);

        if (arr3[row][col] == 'O' || arr3[row][col] == 'X') // already selected cells validation
        {
            cout << "You already fired at this location. Try again.\n";
            continue;   // go back and ask again
        }
        break;
    }
    if (arr2[row][col] == 'x')
    {
        cout << "GOALLLL" << endl<<endl;

        arr3[row][col] = 'O';
        hitp1++;

    }
    else
    {
        cout << "Missed. Better luck next time :( " <<endl<< endl;
        arr3[row][col] = 'X';
        missesp1++;

    }
}

//----------------------------------------------------------------------
//----------------PLAYER 2 FUNCTIONS------------------------------------
//----------------------------------------------------------------------


void shipCoords2()
{
    for(int shipno=0; shipno<=2; shipno++)
    {
        cout << "Ship "<<shipno+1 << endl;
        do
        {
            cout << "Enter 'H' or 'V':";
            cin >> p2sd[shipno].placement;
            cin.ignore(100,'\n');
            p2sd[shipno].placement=toupper(p2sd[shipno].placement); // to minimize validation incase user enters lowercase
        } while (!(p2sd[shipno].placement == 'H' || p2sd[shipno].placement == 'V'));
        if (p2sd[shipno].placement == 'H')
        {
            do
            {
            do
            {
            inputrh2:
                cout << "Enter row number(0-9): ";
                cin >> p2sd[shipno].r;
                 if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputrh2;
                    }
                cin.ignore(100,'\n');
            } while (p2sd[shipno].r > 9 || p2sd[shipno].r < 0);
            do
            {
            inputch2:
                cout << "Enter column number(0-7): ";
                cin >> p2sd[shipno].c;
                 if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputch2;
                    }
                cin.ignore(100,'\n');
            } while (p2sd[shipno].c > 7 || p2sd[shipno].c < 0);
                      if(arr2[p2sd[shipno].r][p2sd[shipno].c] == 'x' || arr2[p2sd[shipno].r][p2sd[shipno].c+1] == 'x' || arr2[p2sd[shipno].r][p2sd[shipno].c+2] == 'x')

                {
                    cout << "ERROR: Ship overlaps another ship! Try again.\n\n";
                }
        }while(arr2[p2sd[shipno].r][p2sd[shipno].c] == 'x' || arr2[p2sd[shipno].r][p2sd[shipno].c+1] == 'x' || arr2[p2sd[shipno].r][p2sd[shipno].c+2] == 'x');

                p2sd[shipno].r1=p2sd[shipno].r;
                p2sd[shipno].r2=p2sd[shipno].r;
                p2sd[shipno].c1=p2sd[shipno].c+1;
                p2sd[shipno].c2=p2sd[shipno].c1+1;

            arr2[p2sd[shipno].r][p2sd[shipno].c]='x';
            arr2[p2sd[shipno].r1][p2sd[shipno].c1]='x';
            arr2[p2sd[shipno].r2][p2sd[shipno].c2]='x';
        }
        else
        {
           do
           {
            do
            {
            inputrv2:
                cout << "Enter row number(0-7): ";
                cin >> p2sd[shipno].r;
                 if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputrv2;
                    }
                cin.ignore(100,'\n');
            } while (p2sd[shipno].r > 7 || p2sd[shipno].r < 0);
            do
            {
            inputcv2:
                cout << "Enter column number(0-9): ";
                cin >> p2sd[shipno].c;
                 if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto inputcv2;
                    }
                cin.ignore(100,'\n');
            } while (p2sd[shipno].c > 9 || p2sd[shipno].c < 0);
            if(arr2[p2sd[shipno].r][p2sd[shipno].c] == 'x' || arr2[p2sd[shipno].r+1][p2sd[shipno].c] == 'x' || arr2[p2sd[shipno].r+2][p2sd[shipno].c] == 'x')

                {
                    cout << "ERROR: Ship overlaps another ship! Try again.\n\n";
                }
        }while(arr2[p2sd[shipno].r][p2sd[shipno].c] == 'x' || arr2[p2sd[shipno].r+1][p2sd[shipno].c] == 'x' || arr2[p2sd[shipno].r+2][p2sd[shipno].c] == 'x');

            p2sd[shipno].r1=p2sd[shipno].r+1;
            p2sd[shipno].r2=p2sd[shipno].r1+1;
            p2sd[shipno].c1=p2sd[shipno].c;
            p2sd[shipno].c2=p2sd[shipno].c;

            arr2[p2sd[shipno].r][p2sd[shipno].c]='x';
            arr2[p2sd[shipno].r1][p2sd[shipno].c1]='x';
            arr2[p2sd[shipno].r2][p2sd[shipno].c2]='x';
        }

}
}

void player2()
{
    cout << setw(50) << right << "HIDE YOUR SCREEN FROM PLAYER 1" << endl;
    instructions();
    initialization(arr2);
    board(arr2);
    cout<<"Place your ships"<<endl<<endl;
    shipCoords2();
    board(arr2);
    cout << "Press any key to continue: ";
    char c;
    c=getche();
    system("CLS");
}
void HNMp2()
{
    board(arr4);
    cout <<setw(20)<< "PLAYER 2" << endl;
    while(true)
    {
        do{
        hitrw:
            cout << "Enter row(0-9): " ;
            cin >> row;
              if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto hitrw;
                    }
        cin.ignore(100,'\n');
        }while(row>9 || row<0);
        do{
        hitcw:
            cout << "Enter column(0-9): ";
            cin >> col;
          if(!cin)
                    {
                        cin.clear();
                        cin.ignore(100,'\n');
                        goto hitcw;
                    }
            cin.ignore(100,'\n');
        }while(col>9 || col<0);
        if (arr4[row][col] == 'O' || arr4[row][col] == 'X')
            {
                cout << "You already fired at this location. Try again.\n";
                continue;   // (skips break)
            }
        break;
    }
    if(arr[row][col]=='x')
    {
        cout << "GOALLLL" << endl<<endl;
        arr4[row][col]='O';
        hitp2++;

    }
    else
    {
        cout << "Missed. Better luck next time :( " <<endl<< endl;
        arr4[row][col]='X';
        missesp2++;

    }
}
//     PLAYTEIM
void playteim()
{
    while(!(hitp1==9 || hitp2==9))
    {
        cout << setw(27) <<"Player 1's turn" <<endl;
        HNMp1();
        checkmate();
        if(hitp1==9)
            break;
        cout << setw(27) <<"Player 2's turn" <<endl;
        HNMp2();
        checkmate();
    }
}

//----------------------------------------------------------------------
//------------------ MAIN FUNCTION -------------------------------------
//----------------------------------------------------------------------

int main()
{


    //for game stats in file
    wgameLog.open("Battleship_Game_Log.txt");
    rgameLog.open("Battleship_Game_Log.txt");
    wgameLog << "======= GAME STATS =======" << endl;
    wgameLog << "==========================" << endl;
    //-------------game--------
    starting();

playagain:
    hitp1=0;
    hitp2=0;
    missesp1=0;
    missesp2=0;
    player1();
    player2();
    cout << setw(32) << "Sink your enemies ship!" << endl << endl;
    initialization(arr3);
    initialization(arr4);
    playteim();
   int u=continu();
   if(u==0)
   {

       wgameLog.close();
       rgameLog.close(); //closing file
       return 0;
   }
goto playagain;
}
