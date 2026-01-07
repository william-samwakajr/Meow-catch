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



Texture2D backgroundImageGen(char* imagePath){

  Image bgImage = LoadImage(imagePath);
  ImageResize(&bgImage,SCREENWIDTH,SCREENHEIGHT);
  Texture2D backgroundimg = LoadTextureFromImage(bgImage);
  UnloadImage(bgImage);

  return backgroundimg;
}
 Texture2D menubg,gamebg;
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

  menubg = backgroundImageGen("assets/game.jpg");
  gamebg = backgroundImageGen("assets/game.jpg");
  
  Font font = LoadFontEx("assets/Daydream.otf",96,0,0);
  Vector2 FontPosition = {(float)SCREENWIDTH/3.5 , (float)SCREENWIDTH/3.0};
  Vector2 endScreenfont = {(float)SCREENWIDTH/2.5,(float)SCREENHEIGHT/2 - 40};
  Vector2 endScreenfont2 ={(float)SCREENWIDTH / 8 ,(float)SCREENHEIGHT /2 };
  Vector2 howToplay = {10.0f,10.0f};
  Vector2 scorepos = {10.0f,30.0f}; 
  
  Music music = LoadMusicStream("assets/music2.mp3");
  PlayMusicStream(music);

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
     UpdateMusicStream(music);

    switch (currentScreen) {
      case START_SCREEN:
       DrawTexture(menubg,0,0,WHITE); 
       if (IsKeyDown(KEY_ENTER)) currentScreen = GAME_SCREEN;
       DrawTextEx(font, "Press ENTER to Sart",FontPosition, 35,0, ORANGE);
      break;
      case GAME_SCREEN:
       playerControls();
       wallCollison();
       enemyCollision();
       enemyFall();
       ClearBackground(RAYWHITE);
       DrawTexture(gamebg,0,0,WHITE); 
       DrawTexture(playerTexture,player.xPos,player.yPos,WHITE);
       if(enemy.isActive){
         DrawTexture(enemyTexture,enemy.xPos,enemy.yPos,WHITE);
       }
       DrawTextEx(font,"Use arrows to move",howToplay,20, 0,DARKGRAY);
       DrawTextEx(font,TextFormat("Score: %i", score),scorepos,25,0,DARKGRAY);
      break;
      case END_SCREEN:
      DrawTexture(menubg,0,0,WHITE); 
      DrawTextEx(font,"You Lost Press ENTER to Play Again",endScreenfont2 ,35,0, ORANGE);
      DrawTextEx(font,TextFormat("You Scored: %i", score),endScreenfont,30,0,DARKGRAY);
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
  UnloadTexture(menubg);
  UnloadTexture(gamebg);
  UnloadSound(meow);
  UnloadMusicStream(music);
  UnloadFont(font);
  CloseAudioDevice();
  CloseWindow();
  return 0;
 }
