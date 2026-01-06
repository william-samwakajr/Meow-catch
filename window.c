#include <raylib.h>
#include <stdbool.h>


#define SCREENWIDTH 800
#define SCREENHEIGHT 600

  struct gameObj {
  int xPos;
  int yPos;
  int width;
  int height;
  int xvelc;
  int yvelc;
  bool isActive;
  Color bodyColor;
} player,enemy;

typedef enum Gamescene {
  START_SCREEN = 1 ,
  GAME_SCREEN ,
  END_SCREEN
} GameScene;
 enum Gamescene currentScreen = START_SCREEN;

int score = 0;



Texture2D backgroundboard(){

  Image checkedBackground = GenImageChecked(SCREENWIDTH,SCREENHEIGHT,40,40,BLUE,SKYBLUE);
  Texture2D backgroundimg = LoadTextureFromImage(checkedBackground);
  UnloadImage(checkedBackground);

  return backgroundimg;
}
 Texture2D texturebg;
 Sound meow;
 
void initGameObj(int xposition, int yposition, int width, int height,int xvel,int yvel,bool state, Color bodyColor, struct gameObj *box){
  box->xPos = xposition ;
  box->yPos = yposition;
  box->height = height;
  box->width = width;
  box->xvelc = xvel;
  box->yvelc = yvel;
  box->isActive = state;
  box->bodyColor = bodyColor;
}

 
void playerControls(){
   int velocity = 5;

   if (IsKeyDown(KEY_RIGHT)) player.xPos += velocity;
   if (IsKeyDown(KEY_LEFT))  player.xPos -= velocity;
   if (IsKeyDown(KEY_UP)) player.yPos -= velocity;
   if (IsKeyDown(KEY_DOWN)) player.yPos += velocity ;
}

void enemyCollision(){
   if (enemy.isActive &&
        player.xPos < enemy.xPos + enemy.width &&
        player.xPos + player.width > enemy.xPos &&
        player.yPos < enemy.yPos + enemy.height &&
        player.yPos + player.height > enemy.yPos) {
        
        // Collision response: push player back
         enemy.isActive = false;
         score++;
         PlaySound(meow);
         initGameObj(GetRandomValue(10,750),0,80,80,0,5,true,GREEN,&enemy);
        }

 }
void enemyFall(){
  enemy.yPos += enemy.yvelc;
  if(enemy.yPos + enemy.height >= SCREENHEIGHT && enemy.isActive){
    enemy.isActive = false;
    currentScreen = END_SCREEN;
  }else if(enemy.yPos + enemy.height >= SCREENHEIGHT){
    initGameObj(GetRandomValue(10,750),0,80,80,0,5,true,GREEN,&enemy);
  }
}
 

void wallCollison(){

    if(player.xPos + player.width >= SCREENWIDTH) player.xPos = SCREENWIDTH - player.width;
    else if (player.xPos <= 0) player.xPos = 0;

    if(player.yPos + player.height >= SCREENHEIGHT) player.yPos =SCREENHEIGHT - player.height;
    else if(player.yPos <= 0) player.yPos = 0;
}

int main(void){
  

  InitWindow(SCREENWIDTH,SCREENHEIGHT,"MeowCATCH"); 
  InitAudioDevice();
  texturebg = backgroundboard();
  SetTargetFPS(60);
  
  initGameObj( SCREENWIDTH / 2 - 40, SCREENHEIGHT - 80,80,80,5,5,true,RED,&player);
  initGameObj(GetRandomValue(10,750),0,80,80,0,5,true,GREEN,&enemy);
  Image playerImage = LoadImage("assets/player.png");
  ImageResize(&playerImage,player.width + 10,player.height + 10);
  Texture2D playerTexture = LoadTextureFromImage(playerImage);
  UnloadImage(playerImage);
  
   meow = LoadSound("assets/meow.mp3");

  Image enemyImage = LoadImage("assets/cat.png");
  ImageResize(&enemyImage,enemy.width + 10,enemy.height + 10 );
  Texture2D enemyTexture = LoadTextureFromImage(enemyImage);
  UnloadImage(enemyImage);

 if (playerTexture.id == 0){
    TraceLog(LOG_ERROR, "failed to load player.png");
  }  
 if (enemyTexture.id == 0){
    TraceLog(LOG_ERROR, "failed to load cat.png");
  } // Vector2 ballPosition = {(float)SCREENWIDTH/2, (float)SCREENWIDTH/2};

  while(!WindowShouldClose()){
     BeginDrawing();
     ClearBackground(RAYWHITE);


    switch (currentScreen) {
      case START_SCREEN:
       DrawTexture(texturebg,0,0,WHITE); 
       if (IsKeyDown(KEY_ENTER)) currentScreen = GAME_SCREEN;
       DrawText("Press ENTER to Sart",SCREENWIDTH / 4 ,SCREENHEIGHT /2, 35, RED);
      break;
      case GAME_SCREEN:
       playerControls();
       wallCollison();
       enemyCollision();
       enemyFall();
       ClearBackground(RAYWHITE);
       DrawTexture(texturebg,0,0,WHITE); 
       DrawTexture(playerTexture,player.xPos,player.yPos,WHITE);
       if(enemy.isActive){
         DrawTexture(enemyTexture,enemy.xPos,enemy.yPos,WHITE);
       }
       DrawText("Use arrows to move",10,10,20,DARKGRAY);
       DrawText(TextFormat("Score: %i", score),10,30,25,DARKGRAY);
      break;
      case END_SCREEN:
      DrawTexture(texturebg,0,0,WHITE); 
      DrawText("You Lost Press ENTER to Play Again",SCREENWIDTH / 8 ,SCREENHEIGHT /2 ,35, RED);
      DrawText(TextFormat("You Scored: %i", score),SCREENWIDTH/2.5,SCREENHEIGHT/2 - 40,30,DARKGRAY);
      if (IsKeyDown(KEY_ENTER)){
         
         currentScreen = GAME_SCREEN;
         score = 0;
         initGameObj(SCREENWIDTH / 2 - 40 / 2, SCREENHEIGHT - 80, 80,80, 5, 5, true, RED, &player);
         initGameObj(GetRandomValue(10, 750), 0, 80, 80, 0, 5, true, GREEN, &enemy);
        }
    }
    EndDrawing();
  }
  
  UnloadTexture(playerTexture);
  UnloadTexture(enemyTexture);
  UnloadTexture(texturebg);
  UnloadSound(meow);
  CloseAudioDevice();
  CloseWindow();
  return 0;
 }
