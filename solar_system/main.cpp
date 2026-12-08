#include <GL/glew.h>
#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <string>

// ------------------------ Planet Data ------------------------
struct Planet {
    std::string name;
    float radius;
    float distance;
    float orbitPeriod;
    float rotationPeriod;
    float r, g, b;
    float orbitAngle = 0;
    float rotationAngle = 0;
};

std::vector<Planet> planets;
bool paused = false, showOrbit = true;
float speed = 1.0f, cameraDist = 120.0f;
float lastTime = 0.0f;
int selectedPlanet = -1;

// ------------------------ Utility: Text Drawing ------------------------
void drawBitmapText(const std::string& text, float x, float y, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (char c : text)
        glutBitmapCharacter(font, c);
}

// ------------------------ Initialize Planets ------------------------
void initPlanets() {
    planets = {
        {"Mercury", 0.5f, 8.0f, 10.0f, 58.0f, 0.7f, 0.6f, 0.5f},
        {"Venus",   0.9f, 12.0f, 22.0f, -243.0f, 0.9f, 0.7f, 0.4f},
        {"Earth",   1.0f, 16.0f, 36.0f, 1.0f, 0.2f, 0.5f, 1.0f},
        {"Mars",    0.8f, 20.0f, 68.0f, 1.03f, 0.9f, 0.3f, 0.3f},
        {"Jupiter", 2.6f, 28.0f, 150.0f, 0.41f, 0.9f, 0.8f, 0.6f},
        {"Saturn",  2.3f, 38.0f, 250.0f, 0.45f, 0.9f, 0.8f, 0.5f},
        {"Uranus",  1.8f, 48.0f, 450.0f, -0.72f, 0.5f, 0.8f, 0.9f},
        {"Neptune", 1.6f, 58.0f, 650.0f, 0.67f, 0.3f, 0.4f, 0.9f}
    };
}

// ------------------------ Lighting ------------------------
void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat lightPos[] = { 0, 0, 0, 1 };
    GLfloat diffuse[]  = { 1, 1, 1, 1 };
    GLfloat ambient[]  = { 0.1f, 0.1f, 0.1f, 1 };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
}

// ------------------------ Orbit Drawing ------------------------
void drawOrbit(float distance) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 120; i++) {
        float ang = i * 2 * M_PI / 120;
        glVertex3f(cos(ang) * distance, 0, sin(ang) * distance);
    }
    glEnd();
}

// ------------------------ Draw Planet Info Panel ------------------------
void drawInfoPanel(int width, int height) {
    if (selectedPlanet == -1) return;

    // Switch to 2D orthographic mode
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    Planet& p = planets[selectedPlanet];

    // Background box (semi-transparent)
    glColor4f(0.05f, 0.05f, 0.1f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(width - 320, height - 160);
    glVertex2f(width - 20, height - 160);
    glVertex2f(width - 20, height - 20);
    glVertex2f(width - 320, height - 20);
    glEnd();

    // Planet info text
    glColor3f(p.r, p.g, p.b);
    drawBitmapText("Planet Information", width - 300, height - 40);

    glColor3f(1, 1, 0.8f);
    drawBitmapText("Name: " + p.name, width - 300, height - 70);
    drawBitmapText("Orbit Distance: " + std::to_string(p.distance) + " (visual)", width - 300, height - 90);
    drawBitmapText("Radius: " + std::to_string(p.radius) + " (visual)", width - 300, height - 110);
    drawBitmapText("Orbit Period: " + std::to_string(p.orbitPeriod) + " (relative)", width - 300, height - 130);
    drawBitmapText("Rotation Period: " + std::to_string(p.rotationPeriod) + " (relative)", width - 300, height - 150);

    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);

    // Restore matrices
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

// ------------------------ Scene Rendering ------------------------
void drawScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0, 50, cameraDist, 0, 0, 0, 0, 1, 0);

    // Sun
    glPushMatrix();
    GLfloat emission[] = { 1.0f, 0.8f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, emission);
    glColor3f(1.0f, 0.8f, 0.2f);
    glutSolidSphere(5.0, 40, 40);
    GLfloat noEmission[] = { 0, 0, 0, 1 };
    glMaterialfv(GL_FRONT, GL_EMISSION, noEmission);
    glPopMatrix();

    // Planets
    for (auto& p : planets) {
        if (showOrbit) {
            glDisable(GL_LIGHTING);
            glColor3f(0.4f, 0.4f, 0.4f);
            drawOrbit(p.distance);
            glEnable(GL_LIGHTING);
        }

        float rad = p.orbitAngle * M_PI / 180.0f;
        float x = cos(rad) * p.distance;
        float z = sin(rad) * p.distance;

        glPushMatrix();
        glTranslatef(x, 0, z);
        glColor3f(p.r, p.g, p.b);
        glutSolidSphere(p.radius, 30, 30);
        glPopMatrix();

        glDisable(GL_LIGHTING);
        glColor3f(1, 1, 1);
        glRasterPos3f(x - p.radius * 0.8f, p.radius * 3.0f, z);
        for (char c : p.name) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
        glEnable(GL_LIGHTING);
    }

    // Info panel (top-right corner)
    int viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    drawInfoPanel(viewport[2], viewport[3]);

    glutSwapBuffers();
}

// ------------------------ Time Update ------------------------
void update(int) {
    float now = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    if (lastTime == 0) lastTime = now;
    float dt = now - lastTime;
    lastTime = now;

    if (!paused) {
        for (auto& p : planets) {
            p.orbitAngle += (360.0f / p.orbitPeriod) * dt * speed;
            if (p.orbitAngle > 360.0f) p.orbitAngle -= 360.0f;
            p.rotationAngle += (360.0f / p.rotationPeriod) * dt * speed;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// ------------------------ Mouse ------------------------
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        GLint viewport[4];
        GLdouble modelview[16], projection[16];
        GLfloat winX, winY, winZ;
        GLdouble posX, posY, posZ;

        glGetDoublev(GL_MODELVIEW_MATRIX, modelview);
        glGetDoublev(GL_PROJECTION_MATRIX, projection);
        glGetIntegerv(GL_VIEWPORT, viewport);

        winX = (float)x;
        winY = (float)viewport[3] - (float)y;
        glReadPixels(x, int(winY), 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &winZ);
        gluUnProject(winX, winY, winZ, modelview, projection, viewport, &posX, &posY, &posZ);

        selectedPlanet = -1;
        double minDist = 1e9;

        for (int i = 0; i < planets.size(); i++) {
            float rad = planets[i].orbitAngle * M_PI / 180.0f;
            float px = cos(rad) * planets[i].distance;
            float pz = sin(rad) * planets[i].distance;
            float dx = posX - px, dy = posY, dz = posZ - pz;
            float dist = sqrt(dx*dx + dy*dy + dz*dz);
            if (dist < planets[i].radius * 2.0f && dist < minDist) {
                minDist = dist;
                selectedPlanet = i;
            }
        }
        glutPostRedisplay();
    }
}

// ------------------------ Keyboard ------------------------
void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 27: exit(0);
        case ' ': paused = !paused; break;
        case 'o': showOrbit = !showOrbit; break;
        case '+': speed *= 1.2f; break;
        case '-': speed /= 1.2f; break;
    }
}

void specialKeys(int key, int, int) {
    if (key == GLUT_KEY_UP) cameraDist -= 3;
    if (key == GLUT_KEY_DOWN) cameraDist += 3;
}

// ------------------------ Setup ------------------------
void reshape(int w, int h) {
    if (h == 0) h = 1;
    float asp = (float)w / h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, asp, 1.0, 600.0);
    glMatrixMode(GL_MODELVIEW);
}

void initGL() {
    glewInit();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_SMOOTH);
    glClearColor(0.02f, 0.02f, 0.05f, 1);
    setupLighting();
    initPlanets();
}

// ------------------------ Main ------------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(1400, 900);
    glutCreateWindow("Solar System - Click a Planet for Info");

    initGL();
    glutDisplayFunc(drawScene);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}
