/* see http://http.developer.nvidia.com/GPUGems/gpugems_ch38.html */

#ifndef GLWIDGET_H
#define GLWIDGET_H

#include "GL/glew.h"
#include <QGLWidget>
#include <QTimer>
#include <QGLShaderProgram>
#include <QMouseEvent>

#define EXTAMOUNT 6

#define EVENSMALLEREXTENT 256
#define SMALLEXTENT 512
#define MEDIUMEXTENT 768
#define BIGEXTENT 1024
#define REALLYBIGEXTENT 1536
#define HUGE 2048

#define WIDTH MEDIUMEXTENT
#define HEIGHT WIDTH
#define WIDTHF (float)width
#define HEIGHTF (float)height

#define DISPLAY_WIDTH WIDTH
#define DISPLAY_HEIGHT HEIGHT

#define QUAD_VERTEX_SHADER_PATH ":/quad.vert"

#define DISPLAY_FRAGMENT_SHADER_PATH ":/display.frag"

#define ADVECTION_FRAGMENT_SHADER_PATH ":/advection.frag"

#define DIVERGENCE_FRAGMENT_SHADER_PATH ":/divergence.frag"

#define FORCE_FRAGMENT_SHADER_PATH ":/force.frag"

#define JACOBI_FRAGMENT_SHADER_PATH ":/jacobi.frag"

#define SUBTRACTGRADIENT_FRAGMENT_SHADER_PATH ":/subtractgradient.frag"

#define BOUNDARY_FRAGMENT_SHADER_PATH ":/boundary.frag"

#define VELOCITY_VERTEX_SHADER_PATH ":/velocity.vert"
#define VELOCITY_FRAGMENT_SHADER_PATH ":/velocity.frag"


#define JACOBI_ITERATIONS 40
#define NUSCALE 0.000001f
#define ALPHA 1.0f / (NUSCALE * WIDTHF * WIDTHF * dt)
#define RBETA 1.0f / (4.0f + ALPHA)



class GLWidget : public QGLWidget
{
    Q_OBJECT
public:
    explicit GLWidget(QWidget *parent = 0);
    ~GLWidget();
    QSize sizeHint();
signals:
    void showFPS(int val);
    
public slots:
    void setSmokeColor(QVector3D c);
    void showVelocity(bool b);
    void setVelocityDiffusion(bool b);
    void setSmokeDiffusion(bool b);
    void setAutoForce(bool b);
    void setExtent(int val);
    void reset();
    void showFps();
protected:
    void initializeGL();
    void paintGL();
    void resizeGL(int w, int h);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    QPointF processMousePosition(QMouseEvent *event);

    void createShader();
    void destroyShader();

    void createTexture();
    void createTex(GLuint *id, int w, int h, float *values);
    void destroyTexture();

    void createFBO();
    void destroyFBO();

    void velocityStep();
    void densityStep();

    void display();

    void velocityAdvection();
    void velocityDiffusion();
    void addForce();
    void project();

    void densityAdvection();
    void densityDiffusion();
    void addDensity();

    void drawQuad(float tex);
    void drawVelocity();
    void boundary();

    void swapTex(GLuint *read, GLuint *write);

    QTimer *timer; // simulation steps
    QTimer *frameTimer; // measure fps
    float dt; // time between simulation steps

    GLuint fbo;
    GLuint velocityTexture[2];
    GLuint divergenceTexture;
    GLuint pressureTexture[2];
    GLuint densityTexture[2];

    // position of the textures in the arrays above, used for swapping, e {0,1}
    GLuint velocityWriteTex;
    GLuint velocityReadTex;
    GLuint pressureWriteTex;
    GLuint pressureReadTex;
    GLuint densityWriteTex;
    GLuint densityReadTex;

    QGLShader *quadVertexShader;

    QGLShader *advectionFragmentShader;
    QGLShaderProgram *advectionShaderProgram;

    QGLShader *divergenceFragmentShader;
    QGLShaderProgram *divergenceShaderProgram;

    QGLShader *displayFragmentShader;
    QGLShaderProgram *displayShaderProgram;

    QGLShader *forceFragmentShader;
    QGLShaderProgram *forceShaderProgram;

    QGLShader *jacobiFragmentShader;
    QGLShaderProgram *jacobiShaderProgram;

    QGLShader *subtractgradientFragmentShader;
    QGLShaderProgram *subtractgradientShaderProgram;

    QGLShader *boundaryFragmentShader;
    QGLShaderProgram *boundaryShaderProgram;

    QGLShader *velocityVertexShader;
    QGLShader *velocityFragmentShader;
    QGLShaderProgram *velocityShaderProgram;


    QPointF oldMouseEventPosition;
    QPointF smokePosition;
    QVector3D smokeColor;
    QPointF forcePosition;
    QPointF forceAmount;

    bool smokeAdded;
    bool forceAdded;
    bool autoForce;

    bool drawVel; // draw velocity vectors
    bool velDiff; // compute velocity diffusion
    bool smokeDiff; // compute density diffusion

    int frames;
    int fps;

    int width, height;
    int displaywidth, displayheight;
};

#endif // GLWIDGET_H
