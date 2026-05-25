#include <raylib.h>
#include <iostream>
#include <fstream>

using namespace std;

enum Block {BarBlock, BoxBlock, TBlock, LBlock, JBlock, ZBlock, SBlock};
enum Orientation {Up, Right, Down, Left};

const int BOARD_WIDTH = 300;
const int BOARD_HEIGHT = 600;
const int ROWS = 20;
const int COLS = 10;
const int CELL_WIDTH = BOARD_WIDTH / COLS;
const int CELL_HEIGHT = BOARD_HEIGHT / ROWS;
int SCORE = 0;
bool GAMEOVER = false;
int HIGHSCORE = 0;  

const int INFO_AREA_WIDTH = 250;

const Color WINDOW_BG_COLOR = WHITE;
const Color GRID_LINE_COLOR = LIGHTGRAY;
const Color LOCKED_CELL_COLOR = DARKGRAY;

struct ActiveBlock {
    Block block;
    Orientation orientation;
    int x;
    int y;
    Color color;
};

int cellInfo[ROWS][COLS];

void drawScore();
void checkAndRemoveFullRows();
void init();
void initCells();

void spawnBlock(ActiveBlock &activeBlock);
int findMiddle(Block block, Orientation Orientation);

Block chooseRandomBlock();
Orientation chooseRandomOrientation();

void drawGrid();

void playGame(ActiveBlock &activeBlock, ActiveBlock &nextBlock);
void drawNextBlockName(ActiveBlock nextBlock);

void drawActiveBlock(ActiveBlock activeBlock);
void drawBarBlock(ActiveBlock activeBlock);
void drawBoxBlock(ActiveBlock activeBlock);
void drawTBlock(ActiveBlock activeBlock);
void drawLBlock(ActiveBlock activeBlock);
void drawJBlock(ActiveBlock activeBlock);
void drawSBlock(ActiveBlock activeBlock);
void drawZBlock(ActiveBlock activeBlock);

void drawLockedCells();
void lockActiveBlock(ActiveBlock activeBlock);
void lockBarBlock(ActiveBlock activeBlock);
void lockBoxBlock(ActiveBlock activeBlock);
void lockTBlock(ActiveBlock activeBlock);
void lockLBlock(ActiveBlock activeBlock);
void lockJBlock(ActiveBlock activeBlock);
void lockSBlock(ActiveBlock activeBlock);
void lockZBlock(ActiveBlock activeBlock);

bool canBlockGoDown(ActiveBlock activeBlock);
bool canBarGoDown(ActiveBlock activeBlock);
bool canBoxGoDown(ActiveBlock activeBlock);
bool canTGoDown(ActiveBlock activeBlock);
bool canLGoDown(ActiveBlock activeBlock);
bool canJGoDown(ActiveBlock activeBlock);
bool canSGoDown(ActiveBlock activeBlock);
bool canZGoDown(ActiveBlock activeBlock);

bool canBlockGoLeft(ActiveBlock activeBlock);
bool canBarGoLeft(ActiveBlock activeBlock);
bool canBoxGoLeft(ActiveBlock activeBlock);
bool canTGoLeft(ActiveBlock activeBlock);
bool canLGoLeft(ActiveBlock activeBlock);
bool canJGoLeft(ActiveBlock activeBlock);
bool canSGoLeft(ActiveBlock activeBlock);
bool canZGoLeft(ActiveBlock activeBlock);

bool canBlockGoRight(ActiveBlock activeBlock);
bool canBarGoRight(ActiveBlock activeBlock);
bool canBoxGoRight(ActiveBlock activeBlock);
bool canTGoRight(ActiveBlock activeBlock);
bool canLGoRight(ActiveBlock activeBlock);
bool canJGoRight(ActiveBlock activeBlock);
bool canSGoRight(ActiveBlock activeBlock);
bool canZGoRight(ActiveBlock activeBlock);

bool canBlockRotate(ActiveBlock activeBlock);
bool canBarRotate(ActiveBlock activeBlock);
bool canBoxRotate(ActiveBlock activeBlock);
bool canTRotate(ActiveBlock activeBlock);
bool canLRotate(ActiveBlock activeBlock);
bool canJRotate(ActiveBlock activeBlock);
bool canSRotate(ActiveBlock activeBlock);
bool canZRotate(ActiveBlock activeBlock);
void rotateBlock(ActiveBlock &activeBlock);
int main(){
    init();
    initCells();
    ifstream inFile("highscore.txt");
    if(inFile.is_open()){
    inFile >> HIGHSCORE;
    inFile.close();
    }
    ActiveBlock activeBlock;
    ActiveBlock nextBlock;
    spawnBlock(activeBlock);
    spawnBlock(nextBlock);
    while(!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(WINDOW_BG_COLOR);
            drawGrid();
            playGame(activeBlock, nextBlock);
            drawNextBlockName(nextBlock);
        EndDrawing();
    }
ofstream outFile("highscore.txt"); 
if(outFile.is_open()){
    outFile << HIGHSCORE;
    outFile.close();
}
    CloseWindow();
    return 0;
}

void init(){
    InitWindow(BOARD_WIDTH + INFO_AREA_WIDTH, BOARD_HEIGHT, "TETRIS");
}

void initCells(){
    for(int row = 0; row < ROWS; row ++){
        for(int col = 0; col < COLS; col ++){
            cellInfo[row][col] = 0;
        }
    }
}

void spawnBlock(ActiveBlock &activeBlock){
    activeBlock.block = chooseRandomBlock();
    activeBlock.orientation = chooseRandomOrientation();
    activeBlock.x = findMiddle(activeBlock.block, activeBlock.orientation);
    activeBlock.y = 0;
    activeBlock.color = GetRandomValue(0,1) == 0 ? RED : MAGENTA;
}

int findMiddle(Block block, Orientation orientation) {
    switch(block) {
        case BarBlock:
            if(orientation == Up || orientation == Down) 
                return COLS / 2;       
            else 
                return (COLS / 2) - 2; 

        case BoxBlock:
        case TBlock:
        case LBlock:
        case JBlock:
        case ZBlock:
        case SBlock:
            return (COLS / 2) - 1;     
    }
    return 0; 
}

Block chooseRandomBlock(){
  return Block(GetRandomValue(BarBlock, SBlock));
 }

Orientation chooseRandomOrientation(){
    return Orientation(GetRandomValue(Up,Left));
}

void drawNextBlockName(ActiveBlock nextBlock){
    string name;
    switch(nextBlock.block){
        case BarBlock: name = "Bar"; break;
        case BoxBlock: name = "Box"; break;
        case TBlock:   name = "T"; break;
        case LBlock:   name = "L"; break;
        case JBlock:   name = "J"; break;
        case SBlock:   name = "S"; break;
        case ZBlock:   name = "Z"; break;
    }
    DrawText(("Next: " + name).c_str(), BOARD_WIDTH + 20, 60, 20, BLACK);
}

void drawGrid(){
    int verticalLineStart = 0;
    int horizontalLineStart = 0;

    for(int row = 0; row <= ROWS; row ++){
        DrawLine(horizontalLineStart, row * CELL_HEIGHT, BOARD_WIDTH, row * CELL_HEIGHT, GRID_LINE_COLOR);
    }

    for(int col = 0; col <= COLS; col ++){
        DrawLine(col * CELL_WIDTH, verticalLineStart, col * CELL_WIDTH, BOARD_HEIGHT, GRID_LINE_COLOR);
    }
}

bool isGameOver(ActiveBlock activeBlock) {
    
    if (cellInfo[activeBlock.y][activeBlock.x] == 1) 
        return true;
    
    return false;
}


void playGame(ActiveBlock &activeBlock, ActiveBlock &nextBlock){
       if (GAMEOVER) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),BLACK);
        DrawText("GAME OVER", BOARD_WIDTH / 2 - 70, BOARD_HEIGHT / 2 - 50, 40, RED);
        DrawText(("Final Score: " + to_string(SCORE)).c_str(),BOARD_WIDTH / 2 - 60,BOARD_HEIGHT / 2,20,WHITE);
        
        return; 
    }
    drawActiveBlock(activeBlock);
    drawLockedCells();
    drawScore();
    drawNextBlockName(nextBlock);
    float gameSpeed = 0.5;
    static float fallDelay = 0;
    fallDelay += GetFrameTime();
      if(fallDelay > gameSpeed){
        if(canBlockGoDown(activeBlock)){
            activeBlock.y++;
            fallDelay = 0;
        }
        else {
            lockActiveBlock(activeBlock);
            checkAndRemoveFullRows();
            if(SCORE > HIGHSCORE){
            HIGHSCORE = SCORE;
            }      
            activeBlock = nextBlock;          
            spawnBlock(nextBlock); 
            fallDelay = 0;

            if (isGameOver(activeBlock)) {
                GAMEOVER = true;
        }
    }
}

    if(IsKeyPressed(KEY_LEFT)){
        if(canBlockGoLeft(activeBlock))
            activeBlock.x--;
    }

    if(IsKeyPressed(KEY_RIGHT)){
        if(canBlockGoRight(activeBlock))
            activeBlock.x++;
    }

    if(IsKeyPressed(KEY_UP)){
        if(canBlockRotate(activeBlock)){
            rotateBlock(activeBlock);
        }
    }
}

void drawActiveBlock(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: drawBarBlock(activeBlock); break;
        case BoxBlock: drawBoxBlock(activeBlock); break;
        case TBlock: drawTBlock(activeBlock); break;
        case LBlock: drawLBlock(activeBlock); break;
        case JBlock: drawJBlock(activeBlock); break;
        case ZBlock: drawZBlock(activeBlock); break;
        case SBlock: drawSBlock(activeBlock); break;
    }
}

void drawBarBlock(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int y = 0; y < barCells; y++){
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    } else {
        for(int x = 0; x < barCells; x++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawBoxBlock(ActiveBlock activeBlock){
    DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
}

void drawTBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){ 
        case Up:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Down:
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Left:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Right:
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
    }
}

void drawLBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){
        case Up:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Down:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Left:
            DrawRectangle((activeBlock.x+2) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y+1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y+1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Right:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x  * CELL_WIDTH, (activeBlock.y+1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
    }
}

void drawJBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){
        case Up:
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Down:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Left:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x+2) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, activeBlock.y* CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Right:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y+1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y+1)* CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
    }
}

void drawZBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){
        case Up:
        case Down:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Left:
        case Right:
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
    }
}


void drawSBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){
        case Up:
        case Down:
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
        case Left:
        case Right:
            DrawRectangle(activeBlock.x * CELL_WIDTH, activeBlock.y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle(activeBlock.x * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
            break;
    }
}

bool canBlockGoDown(ActiveBlock activeBlock) {
    switch (activeBlock.block) {
        case BarBlock: return canBarGoDown(activeBlock);
        case BoxBlock: return canBoxGoDown(activeBlock);
        case TBlock:   return canTGoDown(activeBlock);
        case LBlock:   return canLGoDown(activeBlock);
        case JBlock:   return canJGoDown(activeBlock);
        case SBlock:   return canSGoDown(activeBlock);
        case ZBlock:   return canZGoDown(activeBlock);
        default:       return false; 
    }
}

bool canBarGoDown(ActiveBlock activeBlock){
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + barCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + barCells][activeBlock.x] == 1) return false;
    }
    else {
        if(activeBlock.y + 1 >= ROWS) return false;
        for(int x = 0; x < barCells; x ++){
            if(cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1) return false;
        }
    }
    return true;
}
bool canBoxGoDown(ActiveBlock activeBlock) {
    if(activeBlock.y + 2 >= ROWS) return false;
    if(cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
    if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
    return true;
}

bool canTGoDown(ActiveBlock activeBlock) {
    int x = activeBlock.x;
    int y = activeBlock.y;

    switch(activeBlock.orientation) {
        case Up: 
            if(y + 2 >= ROWS) return false;
            if(cellInfo[y + 1][x] == 1) return false;    
            if(cellInfo[y + 2][x + 1] == 1) return false; 
            if(cellInfo[y + 1][x + 2] == 1) return false; 
            break;

        case Right:
            if(y + 3 >= ROWS) return false;
            if(cellInfo[y + 2][x] == 1) return false;     
            if(cellInfo[y + 3][x + 1] == 1) return false; 
            break;

        case Down:
          
            if(y + 2 >= ROWS) return false;
            if(cellInfo[y + 2][x] == 1) return false;     
            if(cellInfo[y + 2][x + 1] == 1) return false; 
            if(cellInfo[y + 2][x + 2] == 1) return false; 
            break;

        case Left:
            if(y + 3 >= ROWS) return false;
            if(cellInfo[y + 3][x] == 1) return false;     
            if(cellInfo[y + 2][x + 1] == 1) return false; 
            break;
    }
    return true;
}

bool canLGoDown(ActiveBlock activeBlock) {
    int x = activeBlock.x;
    int y = activeBlock.y;

    switch(activeBlock.orientation) {
        case Up: 
            if (y + 3 >= ROWS) return false;
            if (cellInfo[y + 3][x] == 1) return false;     
            if (cellInfo[y + 3][x + 1] == 1) return false; 
            break;

        case Right:
            
            if (y + 2 >= ROWS) return false;
            if (cellInfo[y + 2][x] == 1) return false;     
            if (cellInfo[y + 1][x + 1] == 1) return false; 
            if (cellInfo[y + 1][x + 2] == 1) return false; 
            break;

        case Down:
            
            if (y + 3 >= ROWS) return false;
            if (cellInfo[y + 1][x] == 1) return false;     
            if (cellInfo[y + 3][x + 1] == 1) return false; 
            break;

        case Left:
            
            if (y + 2 >= ROWS) return false;
            if (cellInfo[y + 2][x] == 1) return false;     
            if (cellInfo[y + 2][x + 1] == 1) return false; 
            if (cellInfo[y + 2][x + 2] == 1) return false; 
            break;
    }
    return true;
}

bool canJGoDown(ActiveBlock activeBlock) {
    int x = activeBlock.x;
    int y = activeBlock.y;

    switch(activeBlock.orientation) {
        case Up: 
            
            if (y + 3 >= ROWS) return false;
            if (cellInfo[y + 3][x] == 1) return false;     
            if (cellInfo[y + 3][x + 1] == 1) return false; 
            break;

        case Right:
            
            if (y + 2 >= ROWS) return false;
            if (cellInfo[y + 2][x] == 1) return false; 
            if (cellInfo[y + 2][x + 1] == 1) return false;
            if (cellInfo[y + 2][x + 2] == 1) return false;
            break;

        case Down:
    
            if (y + 3 >= ROWS) return false;
            if (cellInfo[y + 3][x] == 1) return false;     
            if (cellInfo[y + 1][x + 1] == 1) return false;
            break;

        case Left:
           
            if (y + 2 >= ROWS) return false;
            if (cellInfo[y + 2][x] == 1) return false;     
            if (cellInfo[y + 1][x] == 1) return false; 
            if (cellInfo[y + 1][x + 1] == 1) return false; 
            break;
    }
    return true;
}

bool canSGoDown(ActiveBlock activeBlock) {
    int x = activeBlock.x;
    int y = activeBlock.y;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down) {
        // vertical
        if(y + 2 >= ROWS) return false;
        if(cellInfo[y + 2][x]== 1) return false;
        if(cellInfo[y + 2][x + 1] == 1) return false;
        if(cellInfo[y + 1][x + 2] == 1) return false;
    } else {
        // horizontal
        if(y + 3 >= ROWS) return false;
        if(cellInfo[y + 3][x+1] == 1) return false;
        if(cellInfo[y + 2][x] == 1) return false;
    }
    return true;
}

bool canZGoDown(ActiveBlock activeBlock) {
    int x = activeBlock.x;
    int y = activeBlock.y;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down) {
        
        if(y + 2 >= ROWS) return false;
        if(cellInfo[y + 1][x] == 1) return false;
        if(cellInfo[y + 2][x + 1] == 1) return false;
        if(cellInfo[y + 2][x + 2] == 1) return false;
    } else {
       
        if(y + 3>= ROWS) return false;
        if(cellInfo[y + 3][x] == 1) return false;
        if(cellInfo[y + 2][x + 1] == 1) return false;
    }
    return true;
}


void lockActiveBlock(ActiveBlock activeBlock){
    switch (activeBlock.block){
      
        case BarBlock:lockBarBlock(activeBlock);break;
        case BoxBlock:lockBoxBlock(activeBlock);break;
        case TBlock:lockTBlock(activeBlock);break;
        case LBlock:lockLBlock(activeBlock);break;
        case JBlock:lockJBlock(activeBlock);break;
        case SBlock:lockSBlock(activeBlock);break;
        case ZBlock:lockZBlock(activeBlock);break;
    }
}
void lockBarBlock(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int y = 0; y < barCells; y++){
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
    }
    else {
        for(int x = 0; x < barCells ; x++){
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
    }
}

void lockBoxBlock(ActiveBlock activeBlock){
    cellInfo[activeBlock.y][activeBlock.x] = 1;
    cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
    cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
    cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
}

void lockTBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){

        case Up:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            break;

        case Down:
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 2] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            break;

        case Left:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            break;

        case Right:
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            break;
    }
}

void lockLBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){

        case Up:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
            break;

        case Down:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
            break;

        case Left:
            cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 2] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            break;

        case Right:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            break;
    }
}

void lockJBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){

        case Up:
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
            break;

        case Down:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            break;

        case Left:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 2] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
            break;

        case Right:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 2] = 1;
            break;
    }
}

void lockZBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){

        case Up:
        case Down:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 2] = 1;
            break;

        case Left:
        case Right:
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
            break;
    }
}

void lockSBlock(ActiveBlock activeBlock){
    switch(activeBlock.orientation){

        case Up:
        case Down:
            cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            break;

        case Left:
        case Right:
            cellInfo[activeBlock.y][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
            cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
            cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
            break;
    }
}

void drawLockedCells(){
    for(int row = 0; row < ROWS; row++){
        for( int col = 0; col < COLS; col++){
            if(cellInfo[row][col] == 1){
                DrawRectangle(col * CELL_WIDTH, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, LOCKED_CELL_COLOR);
            }
        }
    }
}

bool canBlockGoLeft(ActiveBlock activeBlock){
    switch(activeBlock.block){

        case BarBlock:return canBarGoLeft(activeBlock);
        case BoxBlock:return canBoxGoLeft(activeBlock);
        case TBlock:return canTGoLeft(activeBlock);
        case LBlock:return canLGoLeft(activeBlock);
        case JBlock:return canJGoLeft(activeBlock);
        case SBlock:return canSGoLeft(activeBlock);
        case ZBlock:return canZGoLeft(activeBlock);
    }

    return false; 
}

bool canBarGoLeft(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1) return false;
        }
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
    }
    return true;
}

bool canBoxGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;
    if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
    if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
    return true;
}

bool canTGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;

    switch(activeBlock.orientation){
        case Up:
            if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
            break;
        case Down:
            if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
            break;
        case Left:
            if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x - 1] == 1) return false;
            break;
        case Right:
            if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
            break;
    }
    return true;
}

bool canLGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;

    switch(activeBlock.orientation){
        case Up:
            for(int y = 0; y < 3; y++){
                if(cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1) return false;
            }
            break;
        case Down:
            if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
            break;
        case Left:
            if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
            break;
        case Right:
            if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y+1][activeBlock.x - 1] == 1) return false;
            break;
    }
    return true;
}

bool canJGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;

    switch(activeBlock.orientation){
        case Up:
            if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x - 1] == 1) return false;
            break;
        case Down:
         if(cellInfo[activeBlock.y ][activeBlock.x - 1] == 1) return false;
         if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false; 
         if(cellInfo[activeBlock.y + 2][activeBlock.x - 1] == 1) return false;
            break;
        case Left:
            if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
            if(cellInfo[activeBlock.y+1][activeBlock.x +1] == 1) return false;
            break;
        case Right:
            for(int y = 0; y < 2; y++){
                if(cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1) return false;
            }
            break;
    }
    return true;
}

bool canSGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;

    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
    } else {
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
        if(cellInfo[activeBlock.y+1][activeBlock.x - 1] == 1) return false;
        if(cellInfo[activeBlock.y+2][activeBlock.x] == 1) return false;
    }
    return true;
}

bool canZGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;

    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
    } else {
        if(cellInfo[activeBlock.y ][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x - 1] == 1) return false;
    }
    return true;
}


bool canBlockGoRight(ActiveBlock activeBlock){
    switch(activeBlock.block){

        case BarBlock:return canBarGoRight(activeBlock);
        case BoxBlock:return canBoxGoRight(activeBlock);
        case TBlock:return canTGoRight(activeBlock);
        case LBlock:return canLGoRight(activeBlock);
        case JBlock:return canJGoRight(activeBlock);
        case SBlock:return canSGoRight(activeBlock);
        case ZBlock:return canZGoRight(activeBlock);
    }

    return false; 
}

bool canBarGoRight(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 1 >= COLS) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1) return false;
        }
    }
    else {
        if(activeBlock.x + barCells >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + barCells] == 1) return false;
    }
    return true;
}

bool canBoxGoRight(ActiveBlock activeBlock){
    if(activeBlock.x + 2 >= COLS) return false;  
    if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;       
    if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;   
    return true;
}

bool canTGoRight(ActiveBlock activeBlock){
    switch(activeBlock.orientation){
        case Up:
            if(activeBlock.x + 3 >= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;   
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false; 
            break;
          case Right:
            if(activeBlock.x + 2 >= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
            break;
        case Down:
            if(activeBlock.x + 3 >= COLS) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false; 
            if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;     
            break;
        case Left:
            if(activeBlock.x + 2 >= COLS) return false;
            if(cellInfo[activeBlock.y ][activeBlock.x + 1] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
            break;
        
    }
    return true;
}

bool canLGoRight(ActiveBlock activeBlock){
    switch(activeBlock.orientation){
        case Up:
            if(activeBlock.x + 2 >= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
            break;
        case Down:
            if(activeBlock.x + 2 >= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
            break;
        case Left:
            if(activeBlock.x + 3>= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x+3] == 1) return false;
            break;
        case Right:
            if(activeBlock.x + 3 >= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
            break;
    }
    return true;
}

bool canJGoRight(ActiveBlock activeBlock){
    switch(activeBlock.orientation){
        case Up:
            if(activeBlock.x + 2 >= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
            if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
            break;
        case Down:
            if(activeBlock.x + 2 >= COLS) return false;
           if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
             if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
             if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
            
            break;
        case Left:
            if(activeBlock.x + 3 >= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
            if(cellInfo[activeBlock.y+1][activeBlock.x + 3] == 1) return false;
            break;
        case Right:
            if(activeBlock.x + 3>= COLS) return false;
            if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
            if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false;
            break;
    }
    return true;
}

bool canSGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
    } else {
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
         if(cellInfo[activeBlock.y +1][activeBlock.x + 2] == 1) return false;
         if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;   
    }
    return true;
}

bool canZGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false;
    } else {
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
         if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
          if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
    }
    return true;
}

bool canBlockRotate(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: return canBarRotate(activeBlock);
        case BoxBlock: return canBoxRotate(activeBlock);
        case TBlock:   return canTRotate(activeBlock);
        case LBlock:   return canLRotate(activeBlock);
        case JBlock:   return canJRotate(activeBlock);
        case SBlock:   return canSRotate(activeBlock);
        case ZBlock:   return canZRotate(activeBlock);
        default: return false; 
    }
}

bool canBarRotate(ActiveBlock activeBlock) {
    int barCells = 4;
    
    if (activeBlock.orientation == Up || activeBlock.orientation == Down) {
        if (activeBlock.x + 3 >= COLS) return false; 
        for (int i = 0; i < barCells; i++) {
            if (cellInfo[activeBlock.y][activeBlock.x + i] == 1) return false;
        }
    } 
    
    else {
        if (activeBlock.y + 3 >= ROWS) return false;
        for (int i = 0; i < barCells; i++) {
            if (cellInfo[activeBlock.y + i][activeBlock.x] == 1) return false;
        }
    }
    return true;
}

bool canBoxRotate(ActiveBlock activeBlock){
    return true;
}

bool canTRotate(ActiveBlock activeBlock) {
    switch (activeBlock.orientation) {

        case Up: 
            if (activeBlock.x + 1 >= COLS || activeBlock.y + 2 >= ROWS) return false;
            if (cellInfo[activeBlock.y][activeBlock.x+1] == 1 || cellInfo[activeBlock.y+1][activeBlock.x+1] == 1 || 
                cellInfo[activeBlock.y+2][activeBlock.x+1] == 1 || cellInfo[activeBlock.y+1][activeBlock.x] == 1) return false;
            break;
        case Right: 
            if (activeBlock.x +2>=COLS||activeBlock.y + 1 >= ROWS) return false;
            if (cellInfo[activeBlock.y+1][activeBlock.x] == 1 || cellInfo[activeBlock.y][activeBlock.x+1] == 1 || 
                cellInfo[activeBlock.y+1][activeBlock.x+1] == 1 || cellInfo[activeBlock.y+1][activeBlock.x+2] == 1) return false;
            break;
        case Down: 
            if (activeBlock.x +1 >=COLS || activeBlock.y + 2 >= ROWS) return false;
            if (cellInfo[activeBlock.y][activeBlock.x] == 1 || cellInfo[activeBlock.y+1][activeBlock.x] == 1 || 
                cellInfo[activeBlock.y+2][activeBlock.x] == 1 || cellInfo[activeBlock.y+1][activeBlock.x+1] == 1) return false;
            break;
        case Left: 
            if (activeBlock.x + 2 >= COLS || activeBlock.y +1>=ROWS) return false;
            if (cellInfo[activeBlock.y][activeBlock.x] == 1 || cellInfo[activeBlock.y][activeBlock.x+1] == 1 || 
                cellInfo[activeBlock.y][activeBlock.x+2] == 1 || cellInfo[activeBlock.y+1][activeBlock.x+1] == 1) return false;
            break;
    }
    return true;
}

bool canLRotate(ActiveBlock activeBlock) {
    switch (activeBlock.orientation) {

        case Up: 
            if (activeBlock.x + 2 >= COLS || activeBlock.y + 1 >= ROWS) return false;
            if (cellInfo[activeBlock.y][activeBlock.x] == 1 || cellInfo[activeBlock.y][activeBlock.x+1] == 1 || 
                cellInfo[activeBlock.y+1][activeBlock.x+1] == 1 || cellInfo[activeBlock.y][activeBlock.x+2] == 1) return false;
            break;
        case Right: 
            if (activeBlock.x +1>=COLS || activeBlock.y + 2 >= ROWS) return false;
            if (cellInfo[activeBlock.y][activeBlock.x] == 1 || cellInfo[activeBlock.y+2][activeBlock.x+2] == 1 || 
                cellInfo[activeBlock.y][activeBlock.x+1] == 1 || cellInfo[activeBlock.y+1][activeBlock.x+1] == 1) return false;
            break;
        case Down: 
            if (activeBlock.x +2>=COLS|| activeBlock.y + 1 >= ROWS) return false;
            if (cellInfo[activeBlock.y+1][activeBlock.x] == 1 || cellInfo[activeBlock.y+1][activeBlock.x+2] == 1 || 
                cellInfo[activeBlock.y+1][activeBlock.x+1] == 1 || cellInfo[activeBlock.y][activeBlock.x+2] == 1) return false;
            break;
        case Left: 
            if (activeBlock.x + 1 >= COLS || activeBlock.y +2>=ROWS) return false;
            if (cellInfo[activeBlock.y][activeBlock.x] == 1 || cellInfo[activeBlock.y+1][activeBlock.x] == 1 || 
                cellInfo[activeBlock.y+2][activeBlock.x+1] == 1 || cellInfo[activeBlock.y+2][activeBlock.x] == 1) return false;
            break;
    }
    return true;
}

bool canJRotate(ActiveBlock activeBlock) {
    switch (activeBlock.orientation) {

        case Up:
            if (activeBlock.x +3 >=COLS) return false;
            if (activeBlock.y +1>=ROWS) return false;

            if (cellInfo[activeBlock.y][activeBlock.x ] == 1) return false;
            if (cellInfo[activeBlock.y+1][activeBlock.x] == 1) return false;
            if (cellInfo[activeBlock.y +1][activeBlock.x +1] == 1) return false;
            if (cellInfo[activeBlock.y +1][activeBlock.x +2] == 1) return false;
            break;

        case Right:
            if (activeBlock.x + 1 >= COLS) return false;
            if (activeBlock.y +2 >=ROWS) return false;

            if (cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
            if (cellInfo[activeBlock.y +2][activeBlock.x ] == 1) return false;
            if (cellInfo[activeBlock.y][activeBlock.x+1 ] == 1) return false;
            break;

        case Down:
            if ( activeBlock.x + 2 >= COLS) return false;
            if (activeBlock.y + 1 >= ROWS) return false;

            if (cellInfo[activeBlock.y][activeBlock.x ] == 1) return false;
            if (cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
            if (cellInfo[activeBlock.y ][activeBlock.x + 2] == 1) return false;
if (cellInfo[activeBlock.y+1 ][activeBlock.x + 2] == 1) return false;
            break;

        case Left:
            if (activeBlock.x +1>COLS) return false;
            if (activeBlock.y + 2>= ROWS) return false;

            if (cellInfo[activeBlock.y][activeBlock.x+1] == 1) return false;
            if (cellInfo[activeBlock.y + 1][activeBlock.x+1] == 1) return false;
            if (cellInfo[activeBlock.y + 2][activeBlock.x +1] == 1) return false;
if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
            break;
    }

    return true;
}
bool canSRotate(ActiveBlock activeBlock) {
    switch (activeBlock.orientation) {

        case Up:
        case Down:
            
            if (activeBlock.x +1 >= COLS) return false;
            if( activeBlock.y + 2>= ROWS) return false;

            if (cellInfo[activeBlock.y ][activeBlock.x ] == 1) return false;
            if (cellInfo[activeBlock.y+1][activeBlock.x] == 1) return false;
            if (cellInfo[activeBlock.y +1][activeBlock.x+1] == 1) return false;
if (cellInfo[activeBlock.y +2][activeBlock.x+1] == 1) return false;
            break;

        case Right:
        case Left:
            if ( activeBlock.x + 2 >= COLS) return false;
            if (activeBlock.y + 1 >=ROWS) return false;

            if (cellInfo[activeBlock.y ][activeBlock.x+1] == 1) return false;
            if (cellInfo[activeBlock.y][activeBlock.x+2] == 1) return false;
            if (cellInfo[activeBlock.y+1][activeBlock.x] == 1) return false;
if (cellInfo[activeBlock.y+1][activeBlock.x+1] == 1) return false;
            break;
    }

    return true;
}

bool canZRotate(ActiveBlock activeBlock) {
    switch (activeBlock.orientation) {

        case Up:
        case Down:
            if (activeBlock.x + 1 >= COLS) return false;
            if (activeBlock.y +2 >=ROWS ) return false;

            if (cellInfo[activeBlock.y][activeBlock.x+1] == 1) return false;
            if (cellInfo[activeBlock.y+1][activeBlock.x + 1] == 1) return false;
            if (cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
if (cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
            break;

        case Right:
        case Left:
            if( activeBlock.x + 2 >= COLS) return false;
            if (activeBlock.y +1>=ROWS) return false;
    
            if (cellInfo[activeBlock.y][activeBlock.x ] == 1) return false;
            if (cellInfo[activeBlock.y ][activeBlock.x+1] == 1) return false;
            if (cellInfo[activeBlock.y+1 ][activeBlock.x + 1] == 1) return false;
if (cellInfo[activeBlock.y+1 ][activeBlock.x + 2] == 1) return false;
            break;
    }

    return true;
}
void rotateBlock(ActiveBlock &activeBlock){
    switch(activeBlock.orientation){
        case Up:    activeBlock.orientation = Right; break;
        case Right: activeBlock.orientation = Down;  break;
        case Down:  activeBlock.orientation = Left;  break;
        case Left:  activeBlock.orientation = Up;    break;
    }
}

void drawScore() {
    DrawRectangle(BOARD_WIDTH, 0, INFO_AREA_WIDTH, BOARD_HEIGHT, LIGHTGRAY);
    DrawText(("Score: " + to_string(SCORE)).c_str(), BOARD_WIDTH + 20, 20, 30, BLACK);
    DrawText(("HIGHSCORE: " + to_string(HIGHSCORE)).c_str(), BOARD_WIDTH + 20, 90, 20, BLACK);
}

void checkAndRemoveFullRows() {
    for (int row = ROWS - 1; row >= 0; row--) {
        bool isFull = true;
        for (int col = 0; col < COLS; col++) {
            if (cellInfo[row][col] == 0) {
                isFull = false; 
                break;
            }
        }
       
        if (isFull) {  

            for (int r = row; r > 0; r--) {
                for (int c = 0; c < COLS; c++) {
                    cellInfo[r][c] = cellInfo[r - 1][c];
                }
            }

            for (int c = 0; c < COLS; c++) {
                cellInfo[0][c] = 0;
            }

            SCORE += 100;
            row++;
        }
    }
}

