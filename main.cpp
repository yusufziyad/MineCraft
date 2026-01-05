#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>

#ifdef __APPLE__
    #include <OpenGL/gl.h>
    #include <GLUT/glut.h>
#else
    #include <GL/freeglut.h>
#endif


const int WIDTH  = 1024;
const int HEIGHT = 768;
const int TERRAIN_SIZE = 40; 
const float PI = 3.14159265f;

bool keyState[256] = {false};
int lastMouseX = -1, lastMouseY = -1;
float cameraPitch = 20.0f; 

struct Player {
    float x, y, z;        
    float currentAngle;   
    float walkAnimAngle;
    
    float dy;       
    bool onGround;  
};

Player steve = {0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, false};

float sunAngle = 0.5f; 
float terrainHeight[TERRAIN_SIZE][TERRAIN_SIZE]; 
int objectMap[TERRAIN_SIZE][TERRAIN_SIZE]; 

float camX = 0.0f, camY = 5.0f, camZ = 5.0f;


float toRad(float degree) {
    return degree * PI / 180.0f;
}


void generateTerrain() {
    for(int i = 0; i < TERRAIN_SIZE; i++) {
        for(int j = 0; j < TERRAIN_SIZE; j++) {
            if(i > 12 && i < 28 && j > 12 && j < 28) {
                terrainHeight[i][j] = 0.0f;
                objectMap[i][j] = 0; 
            } else {
                terrainHeight[i][j] = floor((rand() % 40) / 10.0f); 
                int rnd = rand() % 100;
                if(rnd < 5)
                    objectMap[i][j] = 1;      
                else if(rnd < 15)
                    objectMap[i][j] = 2; 
                else objectMap[i][j] = 0;
            }
        }
    }
}


void init() {
    generateTerrain();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_SMOOTH); 
    glEnable(GL_NORMALIZE); 

    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogf(GL_FOG_DENSITY, 0.012f); 
}


void setGrassColor(int i, int j) {
    float r = 0.05f + ((i * j) % 10) / 100.0f;
    float g = 0.5f + ((i + j) % 5) / 15.0f; 
    glColor3f(r, g, 0.1f);
}

void drawCube() {
    glutSolidCube(1.0f);
}

void drawLimb(float x, float y, float z, float sx, float sy, float sz, float rotX) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotX, 1.0f, 0.0f, 0.0f); 
    glTranslatef(0.0f, -sy / 2, 0.0f);
    glScalef(sx, sy, sz);
    drawCube();
    glPopMatrix();
}

void drawTree(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(0.4f, 0.26f, 0.13f);
    glPushMatrix(); glTranslatef(0.0f, 1.5f, 0.0f); glScalef(0.6f, 3.0f, 0.6f); drawCube(); glPopMatrix();
    glColor3f(0.0f, 0.5f, 0.0f);
    glPushMatrix(); glTranslatef(0.0f, 3.0f, 0.0f); glScalef(2.5f, 1.0f, 2.5f); drawCube(); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 4.0f, 0.0f); glScalef(1.5f, 1.2f, 1.5f); drawCube(); glPopMatrix();
    glPopMatrix();
}

void drawFlower(float x, float y, float z, int type) {
    glPushMatrix();
    glTranslatef(x, y + 0.3f, z); 
    glColor3f(0.0f, 0.8f, 0.0f); 
    glPushMatrix(); glScalef(0.1f, 0.6f, 0.1f); drawCube(); glPopMatrix();
    if(type == 0)
        glColor3f(1.0f, 0.0f, 0.0f);
    else
        glColor3f(1.0f, 1.0f, 0.0f);
    glPushMatrix(); glTranslatef(0.0f, 0.3f, 0.0f); glScalef(0.3f, 0.3f, 0.3f); drawCube(); glPopMatrix();
    glPopMatrix();
}

void drawCloud(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(1.0f, 1.0f, 1.0f); 
    glScalef(4.0f, 1.0f, 3.0f);  
    drawCube();
    glPopMatrix();
}

void drawFarm(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.1f, z); 
    glColor3f(0.0f, 0.4f, 0.8f); 
    glPushMatrix(); glScalef(1.0f, 0.8f, 5.0f); drawCube(); glPopMatrix();
    for(int dx = -1; dx <= 1; dx += 2) {
        glColor3f(0.3f, 0.15f, 0.05f); 
        glPushMatrix(); glTranslatef((float)dx * 1.2f, 0.0f, 0.0f); glScalef(1.4f, 0.9f, 5.0f); drawCube(); glPopMatrix();
        glColor3f(0.8f, 0.9f, 0.2f); 
        for(int k = -2; k <= 2; k++) {
            glPushMatrix(); glTranslatef((float)dx * 1.2f, 0.8f, (float)k); glScalef(0.2f, 0.8f, 0.2f); drawCube(); glPopMatrix();
        }
    }
    glPopMatrix();
}

void drawHouse(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 1.0f, z); 
    glColor3f(0.55f, 0.27f, 0.07f); 
    glPushMatrix(); glScalef(3.0f, 2.5f, 3.0f); drawCube(); glPopMatrix();
    glColor3f(0.8f, 0.2f, 0.2f); 
    glPushMatrix(); glTranslatef(0.0f, 1.75f, 0.0f); glScalef(3.4f, 1.0f, 3.4f); drawCube(); glPopMatrix();
    glColor3f(0.0f, 0.0f, 0.0f); 
    glPushMatrix(); glTranslatef(0.0f, -0.5f, 1.51f); glScalef(0.8f, 1.5f, 0.1f); drawCube(); glPopMatrix();
    glPopMatrix();
}

void drawVillager(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 1.5f, z);
    glColor3f(0.4f, 0.2f, 0.05f); 
    glPushMatrix(); glScalef(0.6f, 1.4f, 0.4f); drawCube(); glPopMatrix();
    glColor3f(0.9f, 0.7f, 0.5f); 
    glPushMatrix(); glTranslatef(0.0f, 1.0f, 0.0f); glScalef(0.5f, 0.7f, 0.5f); drawCube(); glPopMatrix();
    glColor3f(0.8f, 0.6f, 0.4f); 
    glPushMatrix(); glTranslatef(0.0f, 0.9f, 0.3f); glScalef(0.15f, 0.3f, 0.2f); drawCube(); glPopMatrix();
    glPopMatrix();
}

void drawSteve() {
    glPushMatrix();
    glTranslatef(steve.x, 1.5f + steve.y, steve.z); 
    glRotatef(steve.currentAngle, 0.0f, 1.0f, 0.0f);

    float bob = sin(steve.walkAnimAngle * 2.0f) * 0.05f;
    glTranslatef(0.0f, bob, 0.0f);

    glColor3f(0.0f, 0.4f, 0.8f); 
    glPushMatrix(); glScalef(0.5f, 0.75f, 0.25f); drawCube(); glPopMatrix();

    glColor3f(1.0f, 0.8f, 0.6f); 
    glPushMatrix(); glTranslatef(0.0f, 0.65f, 0.0f); glScalef(0.4f, 0.4f, 0.4f); drawCube(); glPopMatrix();

    float swing = sin(steve.walkAnimAngle) * 45.0f;
    glColor3f(0.9f, 0.7f, 0.5f); 
    drawLimb(0.35f, 0.35f, 0.0f, 0.15f, 0.7f, 0.15f, swing);
    drawLimb(-0.35f, 0.35f, 0.0f, 0.15f, 0.7f, 0.15f, -swing);
    glColor3f(0.2f, 0.2f, 0.6f); 
    drawLimb(0.15f, -0.375f, 0.0f, 0.18f, 0.75f, 0.18f, -swing);
    drawLimb(-0.15f, -0.375f, 0.0f, 0.18f, 0.75f, 0.18f, swing);
    
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(0.0f, -0.95f, 0.0f); 
    glScalef(0.6f, 0.01f, 0.6f);
    glColor3f(0.0f, 0.0f, 0.0f); 
    drawCube(); 
    glPopMatrix();
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void display() {
    float orbitRadius = 140.0f;
    float sunX = -cos(sunAngle) * orbitRadius;
    float sunY = sin(sunAngle) * orbitRadius;
    float sunZ = sin(sunAngle) * 40.0f; 

    float nightR = 0.05f, nightG = 0.05f, nightB = 0.15f;
    float sunsetR = 0.8f, sunsetG = 0.4f, sunsetB = 0.1f;
    float dayR = 0.4f, dayG = 0.7f, dayB = 1.0f;
    float skyR, skyG, skyB, lightR, lightG, lightB;

    if(sunY < -30.0f) { 
        skyR = nightR; skyG = nightG; skyB = nightB;
        lightR = 0.05f; lightG = 0.05f; lightB = 0.1f;
    } else if(sunY < 0.0f) { 
        float t = (sunY + 30.0f) / 30.0f; 
        skyR = nightR*(1-t) + sunsetR*t; skyG = nightG*(1-t) + sunsetG*t; skyB = nightB*(1-t) + sunsetB*t;
        lightR = 0.05f*(1-t) + 0.8f*t; lightG = 0.05f*(1-t) + 0.3f*t; lightB = 0.1f*(1-t) + 0.1f*t;
    } else if(sunY < 50.0f) { 
        float t = sunY / 50.0f;
        skyR = sunsetR*(1-t) + dayR*t; skyG = sunsetG*(1-t) + dayG*t; skyB = sunsetB*(1-t) + dayB*t;
        lightR = 1.0f; lightG = 0.5f*(1-t) + 1.0f*t; lightB = 0.2f*(1-t) + 1.0f*t;
    } else { 
        skyR = dayR; skyG = dayG; skyB = dayB;
        lightR = 1.0f; lightG = 1.0f; lightB = 1.0f;
    }

    GLfloat skyColor[] = {skyR, skyG, skyB, 1.0f};
    glClearColor(skyR, skyG, skyB, 1.0f);
    glFogfv(GL_FOG_COLOR, skyColor);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float brightness = 0.15f;
    if(sunY > -20.0f) { 
        float hF = (sunY + 20.0f) / 100.0f; if (hF > 1.0f) hF = 1.0f;
        brightness = 0.15f + (0.75f * hF);
    }
    GLfloat lAmb[] = {lightR*brightness, lightG*brightness, lightB*brightness, 1.0f};
    GLfloat lDif[] = {lightR*0.8f, lightG*0.8f, lightB*0.8f, 1.0f};
    GLfloat lPos[] = {steve.x+sunX, sunY, steve.z+sunZ, 1.0f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, lAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lDif);
    glLightfv(GL_LIGHT0, GL_POSITION, lPos);

    float currentDist = 8.0f;
    if(cameraPitch < 0.0f) {
        float maxAllowedDist = -1.2f / sin(toRad(cameraPitch));
        if(currentDist > maxAllowedDist)
            currentDist = maxAllowedDist;
    }
    float tCX = steve.x - sin(toRad(steve.currentAngle)) * (currentDist * cos(toRad(cameraPitch)));
    float tCZ = steve.z - cos(toRad(steve.currentAngle)) * (currentDist * cos(toRad(cameraPitch)));
    float tCY = (1.5f + steve.y) + currentDist * sin(toRad(cameraPitch));
    if(tCY < steve.y + 0.2f)
        tCY = steve.y + 0.2f;

    camX += (tCX - camX) * 0.1f; camZ += (tCZ - camZ) * 0.1f; camY += (tCY - camY) * 0.1f;
    gluLookAt(camX, camY, camZ, steve.x, 1.5f + steve.y, steve.z, 0.0f, 1.0f, 0.0f);

    if(sunY > -20.0f) { 
        glPushMatrix(); glTranslatef(steve.x+sunX, sunY, steve.z+sunZ); 
        glDisable(GL_LIGHTING); glColor3f(1.0f, 1.0f, 0.0f); glutSolidSphere(6.0, 16, 16); glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    for(int c = -2; c <= 2; c++) {
        drawCloud(steve.x + c * 15.0f, 20.0f, steve.z + (c%2)*10.0f);
    }

    for(int i = 0; i < TERRAIN_SIZE; i++) {
        for(int j = 0; j < TERRAIN_SIZE; j++) {
            float x = i - 20.0f;
            float z = j - 20.0f;
            float y = terrainHeight[i][j];

            glPushMatrix();
            glTranslatef(x, y, z);
            setGrassColor(i, j);
            drawCube();
            glPopMatrix();

            if(objectMap[i][j] == 1)
                drawTree(x, y, z);
            if(objectMap[i][j] == 2)
                drawFlower(x, y, z, (i+j)%2);
        }
    }

    drawHouse(8.0f, 8.0f);
    drawHouse(-8.0f, 5.0f);
    drawFarm(-12.0f, 5.0f);
    drawVillager(6.0f, 6.0f);
    drawVillager(-6.0f, 3.0f);

    drawSteve();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    if(h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 0.1, 300.0);
    glMatrixMode(GL_MODELVIEW);
}

void mouseMotion(int x, int y) {
    if(lastMouseX == -1) {
        lastMouseX = x;
        lastMouseY = y;
        return;
    }
    int dx = x - lastMouseX;
    int dy = y - lastMouseY;
    steve.currentAngle -= dx * 0.5f; 
    cameraPitch += dy * 0.5f;    
    if(cameraPitch > 85.0f)
        cameraPitch = 85.0f;
    if(cameraPitch < -85.0f)
        cameraPitch = -85.0f; 
    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay();
}

void keyboardDown(unsigned char key, int x, int y) {
    keyState[key] = true; 
    if(key == 27)
        exit(0); 
    
    if(key == 32 && steve.onGround) {
        steve.dy = 0.25f; 
        steve.onGround = false;
    }
}
void keyboardUp(unsigned char key, int x, int y) {
    keyState[key] = false;
}

void timer(int v) {
    sunAngle += 0.001f; 
    if(sunAngle > 2 * PI)
        sunAngle -= 2 * PI;
    
    steve.dy -= 0.015f; 
    steve.y += steve.dy;

    int gridX = round(steve.x + 20.0f);
    int gridZ = round(steve.z + 20.0f);
    float groundHeight = 0.0f;
    
    if(gridX >= 0 && gridX < TERRAIN_SIZE && gridZ >= 0 && gridZ < TERRAIN_SIZE) {
        groundHeight = terrainHeight[gridX][gridZ];
    }
    
    if(steve.y < groundHeight) {
        steve.y = groundHeight;
        steve.dy = 0.0f;
        steve.onGround = true;
    } else {
        steve.onGround = false;
    }
    
    bool isMoving = false; float speed = 0.15f;
    float nextX = steve.x;
    float nextZ = steve.z;

    if(keyState['w'] || keyState['W']) {
        nextX += sin(toRad(steve.currentAngle)) * speed;
        nextZ += cos(toRad(steve.currentAngle)) * speed;
        isMoving = true;
    }
    if(keyState['s'] || keyState['S']) {
        nextX -= sin(toRad(steve.currentAngle)) * speed;
        nextZ -= cos(toRad(steve.currentAngle)) * speed;
        isMoving = true;
    }
    if(keyState['a'] || keyState['A']) { 
        nextX += sin(toRad(steve.currentAngle + 90)) * speed;
        nextZ += cos(toRad(steve.currentAngle + 90)) * speed;
        isMoving = true;
    }
    if(keyState['d'] || keyState['D']) {
        nextX += sin(toRad(steve.currentAngle - 90)) * speed;
        nextZ += cos(toRad(steve.currentAngle - 90)) * speed;
        isMoving = true;
    }

    int nextGridX = round(nextX + 20.0f);
    int nextGridZ = round(nextZ + 20.0f);
    float nextHeight = groundHeight;
    
    if(nextGridX >= 0 && nextGridX < TERRAIN_SIZE && nextGridZ >= 0 && nextGridZ < TERRAIN_SIZE) {
        nextHeight = terrainHeight[nextGridX][nextGridZ];
    }
    

    if(nextHeight <= steve.y + 0.5f) {
        steve.x = nextX;
        steve.z = nextZ;
    }

    if(isMoving)
        steve.walkAnimAngle += 0.2f;
    else
        steve.walkAnimAngle = 0.0f;

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); 
}

int main(int argc, char** argv) {
    srand(time(0)); 
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Minecraft");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardDown);
    glutKeyboardUpFunc(keyboardUp);
    glutPassiveMotionFunc(mouseMotion);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}