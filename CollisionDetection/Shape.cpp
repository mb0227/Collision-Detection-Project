#include <gl/glut.h>
#include "app.h"
#include <cmath>
#include <iostream>
#include <vector>

// Forward declarations
class Shape;
class Sphere;
class Triangle;

// Base Shape class
class Shape {
protected:
    float x, y;
    float xStep, yStep;

public:
    Shape(float x, float y, float xStep, float yStep)
        : x(x), y(y), xStep(xStep), yStep(yStep) {
    }

    virtual ~Shape() {}
    virtual void draw() = 0;
    virtual void update(float windowWidth, float windowHeight) = 0;

    float getX() const { return x; }
    float getY() const { return y; }
    float getXStep() const { return xStep; }
    float getYStep() const { return yStep; }

    void setPosition(float newX, float newY) {
        x = newX;
        y = newY;
    }

    void setVelocity(float newXStep, float newYStep) {
        xStep = newXStep;
        yStep = newYStep;
    }
};

// Sphere class
class Sphere : public Shape {
private:
    int radius;
    unsigned char red, green, blue;

public:
    Sphere(float x, float y, float xStep, float yStep, int radius,
        unsigned char r, unsigned char g, unsigned char b)
        : Shape(x, y, xStep, yStep), radius(radius), red(r), green(g), blue(b) {
    }

    int getRadius() const { return radius; }

    void draw() override {
        glPushMatrix();
        glTranslatef(x, y, 0.0f);
        glColor3ub(red, green, blue);
        glutSolidSphere(radius, 30, 30);
        glPopMatrix();
    }

    void update(float windowWidth, float windowHeight) override {
        x += xStep;
        y += yStep;

        float xAxisCollision = windowWidth - 130.0f;
        float yAxisCollision = windowHeight - 130.0f;

        if (x <= -xAxisCollision) { x = -xAxisCollision; xStep = fabs(xStep); }
        if (x >= xAxisCollision) { x = xAxisCollision;  xStep = -fabs(xStep); }
        if (y <= -yAxisCollision) { y = -yAxisCollision; yStep = fabs(yStep); }
        if (y >= yAxisCollision) { y = yAxisCollision;  yStep = -fabs(yStep); }
    }

    bool checkCollision(const Sphere& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float distanceSquared = dx * dx + dy * dy;
        float radiusSum = radius + other.radius;
        return distanceSquared <= radiusSum * radiusSum;
    }

    void handleCollision(Sphere& other) {
        float dx = other.x - x;
        float dy = other.y - y;
        float dist = sqrt(dx * dx + dy * dy);

        if (dist < 1e-6f) return;

        float nx = dx / dist;
        float ny = dy / dist;

        float overlap = (radius + other.radius - dist) * 0.5f;
        if (overlap > 0) {
            x -= overlap * nx;
            y -= overlap * ny;
            other.x += overlap * nx;
            other.y += overlap * ny;
        }

        float rvx = other.xStep - xStep;
        float rvy = other.yStep - yStep;
        float normalVelocity = rvx * nx + rvy * ny;

        if (normalVelocity > 0) return;

        float impulse = normalVelocity * 0.6f;

        xStep += impulse * nx;
        yStep += impulse * ny;
        other.xStep -= impulse * nx;
        other.yStep -= impulse * ny;
    }
};

float distToSegment(float px, float py, float x1, float y1, float x2, float y2, float& nx, float& ny) {
    float A = px - x1;
    float B = py - y1;
    float C = x2 - x1;
    float D = y2 - y1;

    float dot = A * C + B * D;
    float len_sq = C * C + D * D;
    float param = -1;
    if (len_sq != 0) param = dot / len_sq;

    float xx, yy;

    if (param < 0) {
        xx = x1;
        yy = y1;
    }
    else if (param > 1) {
        xx = x2;
        yy = y2;
    }
    else {
        xx = x1 + param * C;
        yy = y1 + param * D;
    }

    float dx = px - xx;
    float dy = py - yy;
    float dist = sqrt(dx * dx + dy * dy);

    // Calculate normal if we're close enough
    if (dist > 0) {
        nx = dx / dist;
        ny = dy / dist;
    }

    return dist;
}


// Triangle class
class Triangle : public Shape {
private:
    float x1, y1, x2, y2, x3, y3;
    unsigned char red, green, blue;

public:
    Triangle(float centerX, float centerY,
        float width, float height,
        unsigned char r, unsigned char g, unsigned char b)
        : Shape(centerX, centerY, 0, 0),
        red(r), green(g), blue(b) {
        x1 = -width / 2;
        y1 = -height / 2;
        x2 = width / 2;
        y2 = -height / 2;
        x3 = 0;
        y3 = height / 2;
    }

    void draw() override {
        glPushMatrix();
        glTranslatef(x, y, 0.0f);
        glColor3ub(red, green, blue);
        glBegin(GL_TRIANGLES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
        glEnd();
        glPopMatrix();
    }

    void update(float windowWidth, float windowHeight) override {
        // Triangle is static, no update needed
    }

    bool checkCollision(const Sphere& sphere, float& reflectX, float& reflectY) const {
        float px = sphere.getX() - x;
        float py = sphere.getY() - y;

        float nx1, ny1, nx2, ny2, nx3, ny3;
        float dist1 = distToSegment(px, py, x1, y1, x2, y2, nx1, ny1);
        float dist2 = distToSegment(px, py, x2, y2, x3, y3, nx2, ny2);
        float dist3 = distToSegment(px, py, x3, y3, x1, y1, nx3, ny3);

        if (dist1 <= sphere.getRadius() || dist2 <= sphere.getRadius() ||
            dist3 <= sphere.getRadius()) {
            if (dist1 <= dist2 && dist1 <= dist3) {
                reflectX = nx1;
                reflectY = ny1;
            }
            else if (dist2 <= dist1 && dist2 <= dist3) {
                reflectX = nx2;
                reflectY = ny2;
            }
            else {
                reflectX = nx3;
                reflectY = ny3;
            }

            float speed = sqrt(reflectX * reflectX + reflectY * reflectY);
            if (speed > 0) {
                reflectX /= speed;
                reflectY /= speed;
            }

            return true;
        }
        return false;
    }
};

// Main simulation class
class CollisionSimulation : public Application {
private:
    std::vector<Sphere*> spheres;
    Triangle* triangle;
    int windowWidth, windowHeight;

    static float distToSegment(float px, float py, float x1, float y1,
        float x2, float y2, float& nx, float& ny) {
        float A = px - x1;
        float B = py - y1;
        float C = x2 - x1;
        float D = y2 - y1;

        float dot = A * C + B * D;
        float len_sq = C * C + D * D;
        float param = -1;
        if (len_sq != 0) param = dot / len_sq;

        float xx, yy;
        if (param < 0) {
            xx = x1;
            yy = y1;
        }
        else if (param > 1) {
            xx = x2;
            yy = y2;
        }
        else {
            xx = x1 + param * C;
            yy = y1 + param * D;
        }

        float dx = px - xx;
        float dy = py - yy;
        float dist = sqrt(dx * dx + dy * dy);

        if (dist > 0) {
            nx = dx / dist;
            ny = dy / dist;
        }

        return dist;
    }

public:
    CollisionSimulation() : windowWidth(750), windowHeight(600) {
        int radius = 40;
        int speed = 25;

        // Create spheres with different colors and initial positions
        spheres.push_back(new Sphere(20, -320, speed, speed, radius, 255, 0, 0));
        spheres.push_back(new Sphere(150, -150, -speed, -speed, radius, 0, 0, 255));
        spheres.push_back(new Sphere(-255, -74, -speed, speed, radius, 0, 255, 0));
        spheres.push_back(new Sphere(200, -200, -speed, speed, radius, 102, 255, 255));

        // Create centered triangle
        triangle = new Triangle(0, 0, 200, 140, 255, 255, 0);
    }

    ~CollisionSimulation() {
        for (auto sphere : spheres) {
            delete sphere;
        }
        delete triangle;
    }

    void display() override {
        Application::display();

        // Draw all spheres
        for (auto sphere : spheres) {
            sphere->draw();
        }

        // Draw triangle
        triangle->draw();

        glutSwapBuffers();
    }

    void update() override {
        // Store previous positions
        std::vector<float> prevX, prevY;
        for (auto sphere : spheres) {
            prevX.push_back(sphere->getX());
            prevY.push_back(sphere->getY());
        }

        // Update positions
        for (auto sphere : spheres) {
            sphere->update(windowWidth, windowHeight);
        }

        // Check sphere-sphere collisions
        for (size_t i = 0; i < spheres.size(); i++) {
            for (size_t j = i + 1; j < spheres.size(); j++) {
                if (spheres[i]->checkCollision(*spheres[j])) {
                    spheres[i]->setPosition(prevX[i], prevY[i]);
                    spheres[j]->setPosition(prevX[j], prevY[j]);
                    spheres[i]->handleCollision(*spheres[j]);
                }
            }
        }

        // Check triangle collisions
        for (size_t i = 0; i < spheres.size(); i++) {
            float reflectX, reflectY;
            if (triangle->checkCollision(*spheres[i], reflectX, reflectY)) {
                spheres[i]->setPosition(prevX[i], prevY[i]);
                float speed = sqrt(spheres[i]->getXStep() * spheres[i]->getXStep() +
                    spheres[i]->getYStep() * spheres[i]->getYStep()) * 1.15f;
                spheres[i]->setVelocity(reflectX * speed, reflectY * speed);
            }
        }

        Application::update();
    }
};

Application* getApplication() {
    return new CollisionSimulation();
}