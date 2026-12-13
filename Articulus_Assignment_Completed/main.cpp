#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
#include <iomanip>

struct Point {
    double x, y;
    bool selected;
};

struct Circle {
    double x = 0, y = 0, r = 0;
    bool valid = false;
};

static const int WINDOW_W = 800;
static const int WINDOW_H = 800;
static const int GRID_N = 20;
static const double PI = 3.14159265358979323846;

enum Mode { RASTER_MODE, FIT_MODE };
Mode mode = RASTER_MODE;

std::vector<Point> grid;
std::vector<int> rasterPoints;
Circle userCircle, fittedCircle;
bool dragging = false;
double dragX = 0, dragY = 0, previewRadius = 0;
std::string statusMessage = "Problem 1: drag with left mouse button";
int windowW = WINDOW_W, windowH = WINDOW_H;

double distance2D(double x1, double y1, double x2, double y2) {
    const double dx = x1 - x2, dy = y1 - y2;
    return std::sqrt(dx * dx + dy * dy);
}

void makeGrid() {
    grid.clear();
    const double margin = 90.0;
    const double sx = (windowW - 2.0 * margin) / (GRID_N - 1);
    const double sy = (windowH - 2.0 * margin) / (GRID_N - 1);
    for (int row = 0; row < GRID_N; ++row) {
        for (int col = 0; col < GRID_N; ++col) {
            grid.push_back({margin + col * sx, margin + row * sy, false});
        }
    }
}

void resetRaster() {
    rasterPoints.clear();
    userCircle.valid = false;
    previewRadius = 0;
}

void resetFit() {
    for (auto &p : grid) p.selected = false;
    fittedCircle.valid = false;
    statusMessage = "Grid cleared. Select points, then press G.";
}

void drawCircle(double cx, double cy, double radius, float r, float g, float b, float width) {
    if (radius <= 0 || !std::isfinite(radius)) return;
    glColor3f(r, g, b);
    glLineWidth(width);
    glBegin(GL_LINE_LOOP);
    const int segments = 120;
    for (int i = 0; i < segments; ++i) {
        const double a = 2.0 * PI * i / segments;
        glVertex2d(cx + radius * std::cos(a), cy + radius * std::sin(a));
    }
    glEnd();
    glLineWidth(1.0f);
}

void drawText(double x, double y, const std::string &s) {
    glColor3f(0.12f, 0.12f, 0.12f);
    glRasterPos2d(x, y);
    for (unsigned char c : s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    // Base grid: gray; selected/rasterized points: blue.
    glPointSize(5.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < (int)grid.size(); ++i) {
        bool blue = (mode == FIT_MODE && grid[i].selected);
        if (mode == RASTER_MODE &&
            std::find(rasterPoints.begin(), rasterPoints.end(), i) != rasterPoints.end())
            blue = true;
        if (blue) glColor3f(0.05f, 0.25f, 0.9f);
        else glColor3f(0.62f, 0.62f, 0.62f);
        glVertex2d(grid[i].x, grid[i].y);
    }
    glEnd();

    if (mode == RASTER_MODE) {
        if (dragging) drawCircle(dragX, dragY, previewRadius, 0.05f, 0.25f, 0.9f, 3.0f);
        if (userCircle.valid) {
            drawCircle(userCircle.x, userCircle.y, userCircle.r, 0.05f, 0.25f, 0.9f, 4.0f);
            drawCircle(userCircle.x, userCircle.y, userCircle.r == 0 ? 0 : 
                       [&](){ double m=1e100; for(int i:rasterPoints) m=std::min(m,distance2D(grid[i].x,grid[i].y,userCircle.x,userCircle.y)); return m==1e100?0.0:m; }(),
                       0.9f, 0.1f, 0.1f, 1.2f);
            drawCircle(userCircle.x, userCircle.y, userCircle.r == 0 ? 0 :
                       [&](){ double m=0; for(int i:rasterPoints) m=std::max(m,distance2D(grid[i].x,grid[i].y,userCircle.x,userCircle.y)); return m; }(),
                       0.9f, 0.1f, 0.1f, 1.2f);
        }
        drawText(18, windowH - 25, "Problem 1 - Circle Rasterization | Drag left mouse to draw | Press 1/2 to switch");
    } else {
        if (fittedCircle.valid)
            drawCircle(fittedCircle.x, fittedCircle.y, fittedCircle.r, 0.05f, 0.25f, 0.9f, 3.0f);
        drawText(18, windowH - 25, "Problem 2 - Best-Fit Circle | Select/deselect points | G: fit | C: clear | 1/2: switch");
    }
    drawText(18, 18, statusMessage);
    glutSwapBuffers();
}

int nearestGridPoint(double x, double y) {
    int best = -1;
    double bestD = 1e100;
    for (int i = 0; i < (int)grid.size(); ++i) {
        double d = distance2D(x, y, grid[i].x, grid[i].y);
        if (d < bestD) { bestD = d; best = i; }
    }
    const double threshold = std::min(windowW, windowH) / 20.0;
    return bestD <= threshold ? best : -1;
}

void rasterizeCircle() {
    rasterPoints.clear();
    if (userCircle.r <= 0.5) {
        statusMessage = "Circle radius is too small to rasterize.";
        return;
    }

    // Divide the circumference into angular sectors and choose the closest
    // grid point in each sector. This avoids large visual gaps.
    const int sectors = 72;
    std::vector<double> bestError(sectors, 1e100);
    std::vector<int> bestIndex(sectors, -1);
    for (int i = 0; i < (int)grid.size(); ++i) {
        double dx = grid[i].x - userCircle.x;
        double dy = grid[i].y - userCircle.y;
        double d = std::sqrt(dx*dx + dy*dy);
        double angle = std::atan2(dy, dx);
        if (angle < 0) angle += 2.0 * PI;
        int sector = std::min(sectors - 1, (int)(angle * sectors / (2.0 * PI)));
        double error = std::fabs(d - userCircle.r);
        if (error < bestError[sector]) {
            bestError[sector] = error;
            bestIndex[sector] = i;
        }
    }
    const double tolerance = std::min(windowW, windowH) / 20.0 * 0.85;
    for (int i : bestIndex) {
        if (i >= 0) {
            double d = distance2D(grid[i].x, grid[i].y, userCircle.x, userCircle.y);
            if (std::fabs(d - userCircle.r) <= tolerance) rasterPoints.push_back(i);
        }
    }
    std::sort(rasterPoints.begin(), rasterPoints.end());
    rasterPoints.erase(std::unique(rasterPoints.begin(), rasterPoints.end()), rasterPoints.end());
    std::ostringstream out;
    out << "Rasterized circle. Highlighted points: " << rasterPoints.size();
    statusMessage = out.str();
}

bool solve3x3(double a[3][4], double result[3]) {
    for (int col = 0; col < 3; ++col) {
        int pivot = col;
        for (int row = col + 1; row < 3; ++row)
            if (std::fabs(a[row][col]) > std::fabs(a[pivot][col])) pivot = row;
        if (std::fabs(a[pivot][col]) < 1e-10) return false;
        for (int j = col; j < 4; ++j) std::swap(a[col][j], a[pivot][j]);
        double div = a[col][col];
        for (int j = col; j < 4; ++j) a[col][j] /= div;
        for (int row = 0; row < 3; ++row) {
            if (row == col) continue;
            double factor = a[row][col];
            for (int j = col; j < 4; ++j) a[row][j] -= factor * a[col][j];
        }
    }
    for (int i = 0; i < 3; ++i) result[i] = a[i][3];
    return true;
}

bool fitCircle(Circle &circle) {
    double n = 0, sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
    double sxxx = 0, syyy = 0, sxxy = 0, sxyy = 0;
    for (const auto &p : grid) if (p.selected) {
        double x=p.x, y=p.y, xx=x*x, yy=y*y;
        n++; sx+=x; sy+=y; sxx+=xx; syy+=yy; sxy+=x*y;
        sxxx+=xx*x; syyy+=yy*y; sxxy+=xx*y; sxyy+=x*yy;
    }
    if (n < 3) { statusMessage = "Select at least 3 non-collinear points."; return false; }

    // Normal equations for x^2 + y^2 + A*x + B*y + C = 0.
    double m[3][4] = {
        {sxx, sxy, sx, -(sxxx + sxyy)},
        {sxy, syy, sy, -(sxxy + syyy)},
        {sx,  sy,  n,  -(sxx + syy)}
    };
    double abc[3];
    if (!solve3x3(m, abc)) {
        statusMessage = "Selected points are collinear or numerically unstable.";
        return false;
    }
    double A=abc[0], B=abc[1], C=abc[2];
    double r2=(A*A+B*B)/4.0-C;
    if (!(r2 > 0) || !std::isfinite(r2)) {
        statusMessage = "The selected points do not define a valid circle.";
        return false;
    }
    circle.x=-A/2.0; circle.y=-B/2.0; circle.r=std::sqrt(r2); circle.valid=true;
    std::ostringstream out;
    out << std::fixed << std::setprecision(1)
        << "Best-fit circle: center=(" << circle.x << ", " << circle.y << "), radius=" << circle.r;
    statusMessage=out.str();
    return true;
}

void mouse(int button, int state, int x, int y) {
    double px = x;
    double py = windowH - y;
    if (mode == RASTER_MODE) {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
            resetRaster();
            dragX = px; dragY = py; previewRadius = 0; dragging = true;
            statusMessage = "Dragging circle...";
        } else if (button == GLUT_LEFT_BUTTON && state == GLUT_UP && dragging) {
            previewRadius = distance2D(dragX, dragY, px, py);
            dragging = false;
            userCircle.x = dragX;
            userCircle.y = dragY;
            userCircle.r = previewRadius;
            userCircle.valid = true;
            rasterizeCircle();
        }
    } else if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int idx = nearestGridPoint(px, py);
        if (idx >= 0) {
            grid[idx].selected = !grid[idx].selected;
            fittedCircle.valid = false;
            statusMessage = grid[idx].selected ? "Point selected." : "Point deselected.";
        }
    }
    glutPostRedisplay();
}

void motion(int x, int y) {
    if (mode == RASTER_MODE && dragging) {
        previewRadius = distance2D(dragX, dragY, x, windowH - y);
        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
    if (key == '1') { mode=RASTER_MODE; dragging=false; resetRaster(); statusMessage="Problem 1: drag with left mouse button"; }
    if (key == '2') { mode=FIT_MODE; dragging=false; resetFit(); }
    if (mode == FIT_MODE) {
        if (key == 'g' || key == 'G') fitCircle(fittedCircle);
        if (key == 'c' || key == 'C') resetFit();
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    windowW = std::max(1, w); windowH = std::max(1, h);
    glViewport(0, 0, windowW, windowH);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluOrtho2D(0, windowW, 0, windowH);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    makeGrid();
    glutPostRedisplay();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_W, WINDOW_H);
    glutCreateWindow("Articulus C++ Assignment - Circle Rasterization and Best-Fit Circle");
    glClearColor(1, 1, 1, 1);
    makeGrid();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
