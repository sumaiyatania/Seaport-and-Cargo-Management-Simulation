#include <windows.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <time.h>

const float PI=3.1415926f;

// GLOBAL VARIABLES
float shipX=-450,cloudX=0,waveX=0,truckX=-250;
float hookY=390,containerY=310;
float loadX=550,loadY=205;
int signalColor=0,portPhase=0,loadingStep=0;
bool paused=false;

// GAME VARIABLES
bool gameMode=false,gameOver=false,gameWon=false;
int gameScore=0,gameTicks=0;
const int BIRD_COUNT=6,BULLET_COUNT=20;
float playerX=600,playerStep=0;
float birdX[BIRD_COUNT],birdY[BIRD_COUNT],birdSpeed[BIRD_COUNT];
float bulletX[BULLET_COUNT],bulletY[BULLET_COUNT];
bool bulletActive[BULLET_COUNT];

// BASIC DRAW FUNCTIONS
void drawCircle(float x,float y,float r) {
    glBegin(GL_POLYGON);
    for(int i=0;i<360;i++) {
        float a=i*PI/180;
        glVertex2f(x+r*cos(a),y+r*sin(a));
    }
    glEnd();
}

void drawRect(float x,float y,float w,float h) {
    glBegin(GL_QUADS);
    glVertex2f(x,y);
    glVertex2f(x+w,y);
    glVertex2f(x+w,y+h);
    glVertex2f(x,y+h);
    glEnd();
}

void drawLine(float x1,float y1,float x2,float y2) {
    glBegin(GL_LINES);
    glVertex2f(x1,y1);
    glVertex2f(x2,y2);
    glEnd();
}

void drawText(float x,float y,const char text[]) {
    glRasterPos2f(x,y);
    for(int i=0;text[i]!='\0';i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,text[i]);
}

// BACKGROUND
void drawBackground() {
    glColor3f(0.55,0.82,0.96);
    drawRect(0,0,1200,700);
    glColor3f(1,0.85,0.1);
    drawCircle(1050,600,45);
}

// CLOUDS
void drawCloud(float x,float y) {
    glColor3f(1,1,1);
    drawCircle(x,y,25);
    drawCircle(x+25,y+10,30);
    drawCircle(x+55,y,25);
    drawCircle(x+30,y-10,25);
}

void drawClouds() {
    drawCloud(150+cloudX,600);
    drawCloud(450+cloudX,530);
    drawCloud(800+cloudX,620);
}

// BUILDINGS
void drawBuildings() {
    glColor3f(0.75,0.78,0.82);
    drawRect(0,300,230,170);
    glColor3f(0.35,0.4,0.48);
    drawRect(0,460,230,15);

    for(int i=0;i<4;i++) {
        for(int j=0;j<3;j++) {
            glColor3f(0.3,0.75,0.9);
            drawRect(20+i*50,330+j*40,25,25);
        }
    }

    glColor3f(0.7,0.75,0.8);
    drawRect(230,300,160,120);
    glColor3f(0.2,0.35,0.5);
    drawRect(250,330,35,45);
    drawRect(300,330,35,45);

    glColor3f(0.1,0.2,0.3);
    drawRect(30,480,180,35);
    glColor3f(1,1,1);
    drawText(55,492,"CARGO PORT");
}

// WATER
void drawWater() {
    glColor3f(0.1,0.55,0.8);
    drawRect(0,0,1200,300);
    glColor3f(0.4,0.8,0.95);

    for(int i=0;i<20;i++) {
        float x=i*70+waveX;
        if(x>1200) x-=1200;
        drawLine(x,50,x+35,50);
        drawLine(x,100,x+35,100);
        drawLine(x,150,x+35,150);
        drawLine(x,220,x+35,220);
    }
}

// CONTAINER
void drawContainer(float x,float y,float w,float h) {
    glColor3f(0.8,0.15,0.1);
    drawRect(x,y,w,h);
    glColor3f(0.1,0.1,0.1);

    glBegin(GL_LINE_LOOP);
    glVertex2f(x,y);
    glVertex2f(x+w,y);
    glVertex2f(x+w,y+h);
    glVertex2f(x,y+h);
    glEnd();

    for(int i=10;i<w;i+=15)
        drawLine(x+i,y+5,x+i,y+h-5);
}

// SHIP
void drawShip() {
    glColor3f(0.15,0.18,0.25);
    glBegin(GL_POLYGON);
    glVertex2f(shipX,180);
    glVertex2f(shipX+420,180);
    glVertex2f(shipX+370,110);
    glVertex2f(shipX+60,110);
    glEnd();

    glColor3f(0.75,0.1,0.1);
    drawRect(shipX+40,180,330,25);
    glColor3f(0.9,0.25,0.1);
    drawRect(shipX+340,180,70,20);

    drawContainer(shipX+60,205,75,55);
    drawContainer(shipX+140,205,75,55);
    drawContainer(shipX+220,205,75,55);

    if(portPhase<2)
        drawContainer(shipX+300,205,75,55);

    drawContainer(shipX+100,260,75,45);
    drawContainer(shipX+180,260,75,45);
    drawContainer(shipX+260,260,75,45);

    glColor3f(0.85,0.85,0.85);
    drawRect(shipX+20,180,55,65);
    glColor3f(0.2,0.65,0.85);
    drawRect(shipX+30,215,15,15);
    drawRect(shipX+50,215,15,15);

    glColor3f(1,1,1);
    drawText(shipX+100,145,"CARGO SHIP");
}

// CRANE
void drawCrane() {
    glColor3f(0.3,0.3,0.35);
    drawRect(720,300,70,25);

    glColor3f(0.95,0.65,0.1);
    drawRect(740,325,30,300);

    glColor3f(0.2,0.2,0.2);
    for(int i=0;i<5;i++) {
        drawLine(740,330+i*55,770,380+i*55);
        drawLine(770,330+i*55,740,380+i*55);
    }

    // EXTENDED CRANE BEAM
    glColor3f(0.95,0.65,0.1);
    drawRect(550,620,370,25);

    glColor3f(0.3,0.3,0.3);
    drawRect(810,645,15,35);

    if(portPhase==2) {
        glColor3f(0.3,0.3,0.3);
        drawRect(loadX+40,608,20,12);

        glColor3f(0.1,0.1,0.1);
        drawLine(loadX+50,608,loadX+50,loadY+60);

        glColor3f(0.25,0.25,0.25);
        drawLine(loadX+50,loadY+60,loadX+50,loadY+35);
        drawLine(loadX+50,loadY+35,loadX+70,loadY+35);
        drawLine(loadX+70,loadY+35,loadX+70,loadY+50);

        drawContainer(loadX,loadY,100,60);
    } else {
        glColor3f(0.1,0.1,0.1);
        drawLine(700,620,700,hookY+60);
        glColor3f(0.25,0.25,0.25);
        drawLine(700,hookY+60,700,hookY+35);
        drawLine(700,hookY+35,720,hookY+35);
        drawLine(720,hookY+35,720,hookY+50);
    }
}

// TRUCK
void drawTruck() {
    glColor3f(0.1,0.1,0.1);
    drawCircle(truckX+30,70,22);
    drawCircle(truckX+100,70,22);
    drawCircle(truckX+210,70,22);

    glColor3f(0.6,0.6,0.6);
    drawCircle(truckX+30,70,10);
    drawCircle(truckX+100,70,10);
    drawCircle(truckX+210,70,10);

    glColor3f(0.15,0.45,0.8);
    drawRect(truckX,90,150,45);
    glColor3f(0.9,0.25,0.1);
    drawRect(truckX+150,90,75,60);
    glColor3f(0.5,0.8,0.95);
    drawRect(truckX+165,115,40,25);

    if(portPhase==3)
        drawContainer(truckX+25,135,100,60);
}

// ROAD
void drawRoad() {
    glColor3f(0.25,0.25,0.28);
    drawRect(0,40,1200,70);
    glColor3f(1,1,1);
    for(int i=0;i<1200;i+=100)
        drawRect(i,72,50,5);
}

// SIGNAL
void drawSignal() {
    glColor3f(0.15,0.15,0.15);
    drawRect(1080,300,30,100);
    glColor3f(0.1,0.1,0.1);
    drawCircle(1095,380,12);

    if(signalColor==0) glColor3f(1,0,0);
    else glColor3f(0,1,0);
    drawCircle(1095,380,9);
}

// TITLE
void drawTitle() {
    glColor3f(0.25,0.28,0.32);
    drawText(20,675,"SEAPORT AND CARGO MANAGEMENT SIMULATION");
}

// RESET GAME
void resetBird(int i) {
    birdX[i]=50+rand()%1100;
    birdY[i]=410+rand()%190;
    birdSpeed[i]=2.0f+(rand()%25)/10.0f;
}

void resetGame() {
    gameScore=0;
    gameTicks=0;
    gameOver=false;
    gameWon=false;
    playerX=600;
    playerStep=0;

    for(int i=0;i<BIRD_COUNT;i++)
        resetBird(i);

    for(int i=0;i<BULLET_COUNT;i++)
        bulletActive[i]=false;
}

// DRAW BIRD
void drawBird(float x,float y,int i) {
    float wing=sin(gameTicks*0.25f+i)*10;

    glColor3f(0.25,0.18,0.12);
    drawCircle(x,y,12);
    glColor3f(0.35,0.25,0.16);
    drawCircle(x+12,y+5,8);

    glColor3f(1,0.65,0.05);
    glBegin(GL_TRIANGLES);
    glVertex2f(x+18,y+7);
    glVertex2f(x+30,y+5);
    glVertex2f(x+18,y+2);
    glEnd();

    glColor3f(1,1,1);
    drawCircle(x+14,y+8,2);
    glColor3f(0,0,0);
    drawCircle(x+15,y+8,1);

    glColor3f(0.55,0.36,0.18);
    glBegin(GL_TRIANGLES);
    glVertex2f(x-5,y+5);
    glVertex2f(x-25,y+15+wing);
    glVertex2f(x-10,y-5);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex2f(x-10,y);
    glVertex2f(x-25,y+8);
    glVertex2f(x-22,y-8);
    glEnd();
}

// PLAYER
void drawPlayer() {
    glPushMatrix();
    glTranslatef(playerX,110,0);
    float legMove=sin(playerStep)*8;

    glColor3f(0.1,0.1,0.15);
    glLineWidth(5);
    drawLine(-5,25,-10+legMove,0);
    drawLine(5,25,10-legMove,0);

    glColor3f(0.05,0.05,0.05);
    glLineWidth(6);
    drawLine(-10+legMove,0,legMove,0);
    drawLine(10-legMove,0,18-legMove,0);
    glLineWidth(1);

    glColor3f(0.1,0.35,0.8);
    drawRect(-13,25,26,65);

    glColor3f(0.9,0.68,0.52);
    drawCircle(0,80,15);
    glColor3f(0.12,0.09,0.08);
    drawCircle(-3,88,13);

    glColor3f(0.9,0.68,0.52);
    glLineWidth(4);
    drawLine(-10,58,-20,38);
    drawLine(10,58,25,48);
    glLineWidth(1);

    glColor3f(0.12,0.12,0.12);
    drawRect(20,46,28,12);
    drawLine(28,52,28,65);
    glPopMatrix();
}

// DRAW BULLETS
void drawBullets() {
    for(int i=0;i<BULLET_COUNT;i++) {
        if(bulletActive[i]) {
            glColor3f(1,0.9,0.1);
            drawCircle(bulletX[i],bulletY[i],5);
            glColor3f(1,0.45,0.05);
            drawLine(bulletX[i],bulletY[i]-8,
                     bulletX[i],bulletY[i]-15);
        }
    }
}

// FIRE BULLET
void fireBullet() {
    if(gameOver) return;

    for(int i=0;i<BULLET_COUNT;i++) {
        if(!bulletActive[i]) {
            bulletX[i]=playerX+49;
            bulletY[i]=162;
            bulletActive[i]=true;
            break;
        }
    }
}

// GAME DISPLAY
void drawGame() {
    for(int i=0;i<BIRD_COUNT;i++)
        drawBird(birdX[i],birdY[i],i);

    drawPlayer();
    drawBullets();

    glColor3f(0.25,0.28,0.32);
    drawText(20,605,"BIRD SHOOTING GAME");

    char scoreText[80];
    sprintf(scoreText,"SCORE: %d / 10",gameScore);
    drawText(20,575,scoreText);

    int secondsLeft=45-gameTicks/33;
    if(secondsLeft<0) secondsLeft=0;

    char timeText[80];
    sprintf(timeText,"TIME LEFT: %d SECONDS",secondsLeft);
    drawText(20,545,timeText);

    glColor3f(0.25,0.28,0.32);
    drawText(20,22,"SPACE: SHOOT   LEFT/RIGHT: MOVE   G: RESTART   P: PAUSE   S: SEAPORT MODE");

    if(gameOver) {
        glColor3f(0.25,0.28,0.32);
        if(gameWon)
            drawText(455,365,"YOU WIN! GREAT SHOOTING!");
        else
            drawText(440,365,"GAME OVER! TRY AGAIN!");
        drawText(455,330,"PRESS G TO PLAY AGAIN");
    }
}

// DISPLAY
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawBackground();
    drawClouds();
    drawBuildings();
    drawWater();
    drawRoad();
    drawShip();
    drawCrane();
    drawTruck();
    drawSignal();
    drawTitle();

    if(gameMode) {
        drawGame();
        glColor3f(0.25,0.28,0.32);
        drawText(1050,22,"ESC: EXIT");
    } else {
        glColor3f(0.25,0.28,0.32);

        if(portPhase==0)
            drawText(450,590,"SHIP APPROACHING PORT");
        else if(portPhase==1)
            drawText(450,590,"TRUCK APPROACHING CRANE");
        else if(portPhase==2)
            drawText(450,590,"CRANE LOADING CONTAINER");
        else if(portPhase==3)
            drawText(450,590,"SHIP AND TRUCK DEPARTING");

        drawText(20,22,"G: START GAME   S: SEAPORT MODE   P: PAUSE");
    }

    if(paused) {
        glColor3f(0.25,0.28,0.32);
        drawText(550,350,"PAUSED");
    }

    glutSwapBuffers();
}

// UPDATE ANIMATION
void update(int value) {
    if(!paused) {
        cloudX+=0.65f;
        if(cloudX>400) cloudX=-300;

        waveX+=2;
        if(waveX>70) waveX=0;

        signalColor++;
        if(signalColor>1) signalColor=0;

        // AUTOMATIC SHIP AND TRUCK SYSTEM
        if(!gameMode) {
            if(portPhase==0) {
                shipX+=3.0f;
                if(shipX>=250) {
                    shipX=250;
                    portPhase=1;
                }
            }
            else if(portPhase==1) {
                truckX+=5.0f;
                if(truckX>=550) {
                    truckX=550;
                    loadX=shipX+300;
                    loadY=205;
                    loadingStep=0;
                    portPhase=2;
                }
            }
            else if(portPhase==2) {
                if(loadingStep==0) {
                    loadY+=3.0f;
                    if(loadY>=340) {
                        loadY=340;
                        loadingStep=1;
                    }
                }
                else if(loadingStep==1) {
                    loadX+=3.0f;
                    if(loadX>=575) {
                        loadX=575;
                        loadingStep=2;
                    }
                }
                else if(loadingStep==2) {
                    loadY-=3.0f;
                    if(loadY<=135) {
                        loadY=135;
                        hookY=195;
                        portPhase=3;
                    } } }

            else if(portPhase==3) {
                shipX+=3.5f;
                truckX+=5.0f;

                if(shipX>1250 && truckX>1250) {
                    shipX=-450;
                    truckX=-250;
                    hookY=390;
                    containerY=310;
                    loadX=550;
                    loadY=205;
                    loadingStep=0;
                    portPhase=0;
                } } }

        // SHOOTING GAME
        if(gameMode && !gameOver) {
            gameTicks++;

            for(int i=0;i<BIRD_COUNT;i++) {
                birdX[i]+=birdSpeed[i];
                if(birdX[i]>1200) birdX[i]=-30;
                if(birdX[i]<-30) birdX[i]=1200;
            }

            for(int i=0;i<BULLET_COUNT;i++) {
                if(bulletActive[i]) {
                    bulletY[i]+=12;
                    if(bulletY[i]>700)
                        bulletActive[i]=false;
                } }

            for(int i=0;i<BULLET_COUNT;i++) {
                if(bulletActive[i]) {
                    for(int j=0;j<BIRD_COUNT;j++) {
                        float dx=bulletX[i]-birdX[j];
                        float dy=bulletY[i]-birdY[j];
                        float distance=sqrt(dx*dx+dy*dy);

                        if(distance<25) {
                            bulletActive[i]=false;
                            gameScore++;
                            resetBird(j);

                            if(gameScore>=10) {
                                gameOver=true;
                                gameWon=true;
                            }
                            break;
                        } }
                    } }

            if(gameTicks>=1485 && !gameOver) {
                gameOver=true;
                gameWon=false;
            } } }

    glutPostRedisplay();
    glutTimerFunc(30,update,0);
}

// KEYBOARD
void keyboard(unsigned char key,int x,int y) {
    if(key=='p'||key=='P') {
        paused=!paused;
    }

    if(key=='s'||key=='S') {
        gameMode=false;
        paused=false;
    }

    if(key=='g'||key=='G') {
        gameMode=true;
        paused=false;
        resetGame();
    }

    if(key==32 && gameMode && !gameOver && !paused)
        fireBullet();

    if((key=='f'||key=='F') && gameMode && !gameOver && !paused)
        fireBullet();

    if(key==27)
        exit(0);

    glutPostRedisplay();
}

// SPECIAL KEYBOARD
void specialKeys(int key,int x,int y) {
    if(gameMode && !gameOver && !paused) {
        if(key==GLUT_KEY_LEFT) {
            playerX-=35;
            playerStep+=1;
        }

        if(key==GLUT_KEY_RIGHT) {
            playerX+=35;
            playerStep+=1;
        }

        if(playerX<40) playerX=40;
        if(playerX>1130) playerX=1130;
    }

    glutPostRedisplay();
}

// INITIALIZATION
void init() {
    glClearColor(0,0,0,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,1200,0,700);
    glMatrixMode(GL_MODELVIEW);
    srand((unsigned int)time(NULL));
    resetGame();
}

// MAIN FUNCTION
int main(int argc,char** argv) {
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(1200,700);
    glutInitWindowPosition(50,30);
    glutCreateWindow("Seaport and Cargo Management Simulation");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(30,update,0);
    glutMainLoop();
    return 0;
}
