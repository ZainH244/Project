#include<iostream>
#include<deque>
#include<vector>
#include<raylib.h>
#include<raymath.h>
using namespace std;
Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};
int CellSize = 30;
int Cellcount = 25;
double lastUpdateTime =0;
bool evenTriggered(double interval){
    double currentTime = GetTime(); 
    if((currentTime-lastUpdateTime)>=interval){
       lastUpdateTime = currentTime;
       return true; 
    }
    return false;
}
class Gameobject{
    public:
    virtual void draw()=0;
    virtual ~Gameobject() {};
};
class Snake:public Gameobject{
    public:
    deque<Vector2> body = {Vector2{6,9}, Vector2{5,9}, Vector2{4,9}};
    Vector2 direction = {1,0};
        bool addSegment = false;
    void draw() override{
        for(unsigned int i =0; i<body.size(); i++){
          float x = body[i].x;
          float y = body[i].y;

          Rectangle segment = Rectangle{x*CellSize, y*CellSize, float(CellSize), float(CellSize)};
          DrawRectangleRounded(segment, 0.5, 6, darkGreen);
        }
    }
    void Update(){
        body.push_front(Vector2Add(body[0],direction));
        if (addSegment == true) {
        addSegment = false;
    } 
        else {
        body.pop_back();
    }
    }

};
class Score {
public:
    int value = 0;
    Score& operator++() {
        value++;
        return *this;
    }
};
class Food:public Gameobject{
    public:
    Vector2 position ;
    Texture2D texture;
    Food(){
        Image image = LoadImage("graphic/food.png");
        ImageResize(&image, CellSize, CellSize);
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
        position = GenerateRandomPos();
    }
    ~Food(){
        UnloadTexture(texture);
    }
    void draw() override{
       DrawTexture(texture, position.x*CellSize, position.y*CellSize, WHITE);
    }
    Vector2 GenerateRandomPos(){
      float x = GetRandomValue(0, Cellcount-1);
      float y = GetRandomValue(0, Cellcount-1);
      return Vector2{x,y};

    }
};
class Game{
    public:
    Snake snake = Snake();
    Food food = Food();
    Score score;
    bool running = true;
void draw() {
     Gameobject* entities[2] = {&snake, &food};
    for (int i = 0; i < 2; i++) {
    entities[i]->draw();
    }
    DrawText(TextFormat("Score: %i", score.value), 20, 20, 30, darkGreen);
    if (!running) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(green, 0.5f)); 
        DrawText("GAME OVER", CellSize * 5, CellSize * 10, 60, darkGreen);
        DrawText("Press SPACE to Restart", CellSize * 4, CellSize * 13, 20, darkGreen);
    }
}
    void Update(){
        if(running){
            snake.Update();
            CheckCollisionWithFood();
            CheckCollisionWithTail();
            CheckEdgeCollision(); 
        }
    }
        void CheckCollisionWithFood(){
        if (Vector2Equals(snake.body[0], food.position)) {
            food.position = food.GenerateRandomPos(); 
            snake.addSegment = true;    
            ++score;             
        }
        }
        void CheckCollisionWithTail() {
        for (unsigned int i = 1; i < snake.body.size(); i++) {
        if (Vector2Equals(snake.body[0], snake.body[i])) {
            GameOver();
            break; 
        }
     }
    }
        void GameOver() {
        running = false; 
    }
        void Reset(){
        snake.body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        snake.direction = {1, 0};
        food.position = food.GenerateRandomPos();
        score.value = 0; 
        running = true; 
    }
    void CheckEdgeCollision(){
        if (snake.body[0].x >= Cellcount || snake.body[0].x < 0 || 
            snake.body[0].y >= Cellcount || snake.body[0].y < 0) {
            GameOver();
        }
    }

};
    int main(){
    cout<<" starting the game"<<endl;
    InitWindow(CellSize*Cellcount, CellSize*Cellcount, " retro snakes");
    SetTargetFPS(60);
    Game game = Game();
    while(WindowShouldClose()==false){
        BeginDrawing();
        if (IsKeyPressed(KEY_SPACE) && !game.running) {
            game.Reset();
        }
        if(evenTriggered(0.2)){
            game.Update();
        }
        if(IsKeyPressed(KEY_UP) && game.snake.direction.y!=1){
            game.snake.direction = {0, -1};
        }
        if(IsKeyPressed(KEY_DOWN) && game.snake.direction.y!=-1){
            game.snake.direction = {0,1};
        }
        if(IsKeyPressed(KEY_LEFT) && game.snake.direction.x!=1){
            game.snake.direction = {-1,0};
        }
        if(IsKeyPressed(KEY_RIGHT)&& game.snake.direction.x!=-1){
            game.snake.direction = {1,0};
        }
        ClearBackground(green);
        game.draw();
        EndDrawing();

    }
    CloseWindow();
    return 0;
}