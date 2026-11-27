#include "glwidget.h"

int extent[EXTAMOUNT] = {EVENSMALLEREXTENT, SMALLEXTENT, MEDIUMEXTENT, BIGEXTENT, REALLYBIGEXTENT, HUGE};

GLWidget::GLWidget(QWidget *parent) :
    QGLWidget(parent),
    velocityWriteTex(1),
    velocityReadTex(0),
    pressureWriteTex(1),
    pressureReadTex(0),
    densityWriteTex(1),
    densityReadTex(0),
    smokeAdded(false),
    forceAdded(false),
    autoForce(false),
    drawVel(false),
    velDiff(false),
    smokeDiff(false),
    width(WIDTH),
    height(HEIGHT),
    displaywidth(WIDTH),
    displayheight(HEIGHT),
    fps(60),
    frames(0),
    smokeColor(QVector3D(0.5f, 0.5f, 1.0f))

{
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(updateGL()));
    timer->start(16);

    frameTimer = new QTimer(this);
    connect(frameTimer, SIGNAL(timeout()), this, SLOT(showFps()));
    frameTimer->start(1000);

    dt = (float)timer->interval() / 1000.0f,
    setMinimumSize(extent[1], extent[1]);

}

GLWidget::~GLWidget()
{
    destroyFBO();
    destroyShader();
    destroyTexture();
}

QSize GLWidget::sizeHint()
{
    return QSize(width, height);
}

void GLWidget::setSmokeColor(QVector3D c)
{
    smokeColor = c;
}

void GLWidget::showVelocity(bool b)
{
    drawVel = b;
}

void GLWidget::setVelocityDiffusion(bool b)
{
    velDiff = b;
}

void GLWidget::setSmokeDiffusion(bool b)
{
    smokeDiff = b;
}

void GLWidget::setAutoForce(bool b)
{
    autoForce = b;
}

void GLWidget::setExtent(int val)
{
    int mval = min(max(0, val), EXTAMOUNT - 1);
    width = extent[mval];
    height = extent[mval];

    reset();
}

void GLWidget::showFps()
{
    emit showFPS(frames);
    dt = 1.0f / (float)frames;
    frames = 0;
}

void GLWidget::initializeGL()
{
    const GLubyte* pGPU = glGetString(GL_RENDERER);
    const GLubyte* pVersion = glGetString(GL_VERSION);
    const GLubyte* pShaderVersion = glGetString(GL_SHADING_LANGUAGE_VERSION);

    qDebug() << "\nGPU: "    << QString((char*)pGPU).trimmed();
    qDebug() << "OpenGL: " << QString((char*)pVersion).trimmed();
    qDebug() << "GLSL: "   << QString((char*)pShaderVersion);

    glewInit();

    glEnable(GL_CULL_FACE);

    createShader();
    createTexture();
    createFBO();
}

void GLWidget::paintGL()
{
    glViewport(0, 0, width, height);

    glActiveTexture(GL_TEXTURE0);

    velocityStep();
    densityStep();
    glViewport(0, 0, displaywidth, displaywidth);

    display();
    frames++;
}

void GLWidget::resizeGL(int w, int h)
{
    int s = min(w, h);
    displaywidth = s;
    displayheight = s;
    resize(s, s);

}

void GLWidget::mousePressEvent(QMouseEvent *event)
{
    oldMouseEventPosition = processMousePosition(event);

    if(event->buttons() & Qt::RightButton) {
        smokeAdded = true;
        smokePosition = oldMouseEventPosition;
    }
}

void GLWidget::mouseMoveEvent(QMouseEvent *event)
{
    QPointF newMouseEventPosition = processMousePosition(event);

    if(event->buttons() & Qt::RightButton) {
        smokeAdded = true;
        smokePosition = newMouseEventPosition;
    }

    if(event->buttons() & Qt::LeftButton) {
        forceAdded = true;
        forcePosition = oldMouseEventPosition;
        forceAmount = 200.0f * (newMouseEventPosition - oldMouseEventPosition);
    }

    oldMouseEventPosition = newMouseEventPosition;
}

/* Processes the coordinates of a mouseevent.
 * The coordinates of a mouseclick are mapped to [0,1]x[0,1], y direction is inverted
 */
QPointF GLWidget::processMousePosition(QMouseEvent *event) {
    return QPointF(event->posF().x() / displaywidth,
                   1.0 - event->posF().y() / displayheight);
}
void GLWidget::createShader()
{

    quadVertexShader = new QGLShader(QGLShader::Vertex);
    quadVertexShader->compileSourceFile(QUAD_VERTEX_SHADER_PATH);

    // advection
    advectionShaderProgram = new QGLShaderProgram();
    advectionFragmentShader = new QGLShader(QGLShader::Fragment);

    advectionFragmentShader->compileSourceFile(ADVECTION_FRAGMENT_SHADER_PATH);

    advectionShaderProgram->addShader(quadVertexShader);
    advectionShaderProgram->addShader(advectionFragmentShader);
    advectionShaderProgram->link();

    // display
    displayShaderProgram = new QGLShaderProgram();
    displayFragmentShader = new QGLShader(QGLShader::Fragment);

    displayFragmentShader->compileSourceFile(DISPLAY_FRAGMENT_SHADER_PATH);

    displayShaderProgram->addShader(quadVertexShader);
    displayShaderProgram->addShader(displayFragmentShader);
    displayShaderProgram->link();

    // divergence
    divergenceShaderProgram = new QGLShaderProgram();
    divergenceFragmentShader = new QGLShader(QGLShader::Fragment);

    divergenceFragmentShader->compileSourceFile(DIVERGENCE_FRAGMENT_SHADER_PATH);

    divergenceShaderProgram->addShader(quadVertexShader);
    divergenceShaderProgram->addShader(divergenceFragmentShader);
    divergenceShaderProgram->link();

    // force
    forceShaderProgram = new QGLShaderProgram();
    forceFragmentShader = new QGLShader(QGLShader::Fragment);

    forceFragmentShader->compileSourceFile(FORCE_FRAGMENT_SHADER_PATH);

    forceShaderProgram->addShader(quadVertexShader);
    forceShaderProgram->addShader(forceFragmentShader);
    forceShaderProgram->link();

    // jacobi
    jacobiShaderProgram = new QGLShaderProgram();
    jacobiFragmentShader = new QGLShader(QGLShader::Fragment);

    jacobiFragmentShader->compileSourceFile(JACOBI_FRAGMENT_SHADER_PATH);

    jacobiShaderProgram->addShader(quadVertexShader);
    jacobiShaderProgram->addShader(jacobiFragmentShader);
    jacobiShaderProgram->link();

    // gradient subtraction
    subtractgradientShaderProgram = new QGLShaderProgram();
    subtractgradientFragmentShader = new QGLShader(QGLShader::Fragment);

    subtractgradientFragmentShader->compileSourceFile(SUBTRACTGRADIENT_FRAGMENT_SHADER_PATH);

    subtractgradientShaderProgram->addShader(quadVertexShader);
    subtractgradientShaderProgram->addShader(subtractgradientFragmentShader);
    subtractgradientShaderProgram->link();

    // boundary
    boundaryShaderProgram = new QGLShaderProgram();
    boundaryFragmentShader = new QGLShader(QGLShader::Fragment);

    boundaryFragmentShader->compileSourceFile(BOUNDARY_FRAGMENT_SHADER_PATH);

    boundaryShaderProgram->addShader(quadVertexShader);
    boundaryShaderProgram->addShader(boundaryFragmentShader);
    boundaryShaderProgram->link();

    //velocity
    velocityShaderProgram = new QGLShaderProgram();
    velocityVertexShader = new QGLShader(QGLShader::Vertex);
    velocityFragmentShader = new QGLShader(QGLShader::Fragment);

    velocityVertexShader->compileSourceFile(VELOCITY_VERTEX_SHADER_PATH);
    velocityFragmentShader->compileSourceFile(VELOCITY_FRAGMENT_SHADER_PATH);

    velocityShaderProgram->addShader(velocityVertexShader);
    velocityShaderProgram->addShader(velocityFragmentShader);
    velocityShaderProgram->link();

}

void GLWidget::destroyShader()
{
    makeCurrent();
    displayShaderProgram->release();
    displayShaderProgram->removeAllShaders();
    delete displayShaderProgram;
    delete displayFragmentShader;

    divergenceShaderProgram->release();
    divergenceShaderProgram->removeAllShaders();
    delete divergenceShaderProgram;
    delete divergenceFragmentShader;

    forceShaderProgram->release();
    forceShaderProgram->removeAllShaders();
    delete forceShaderProgram;
    delete forceFragmentShader;

    jacobiShaderProgram->release();
    jacobiShaderProgram->removeAllShaders();
    delete jacobiShaderProgram;
    delete jacobiFragmentShader;

    subtractgradientShaderProgram->release();
    subtractgradientShaderProgram->removeAllShaders();
    delete subtractgradientShaderProgram;
    delete subtractgradientFragmentShader;

    boundaryShaderProgram->release();
    boundaryShaderProgram->removeAllShaders();
    delete boundaryShaderProgram;
    delete boundaryFragmentShader;

    velocityShaderProgram->release();
    velocityShaderProgram->removeAllShaders();
    delete velocityShaderProgram;
    delete velocityVertexShader;
    delete velocityFragmentShader;


    advectionShaderProgram->release();
    advectionShaderProgram->removeAllShaders();
    delete advectionShaderProgram;
    delete advectionFragmentShader;

    delete quadVertexShader;
}

void GLWidget::createTexture()
{
    float *zeroes = new float[3 * width * height];

    for(int i = 0; i < 3 * width * height; i++) zeroes[i] = 0.0f;

    createTex(velocityTexture,     width, height, zeroes);
    createTex(velocityTexture + 1, width, height, zeroes);
    createTex(&divergenceTexture,  width, height, zeroes);
    createTex(pressureTexture,     width, height, zeroes);
    createTex(pressureTexture + 1, width, height, zeroes);
    createTex(densityTexture,      width, height, zeroes);
    createTex(densityTexture + 1,  width, height, zeroes);

    switch(glGetError()) {
    case GL_NO_ERROR:
        qDebug() << "Texture: ok";
        break;
    case GL_INVALID_ENUM:
        qDebug() << "Texture: invalid enum";
        break;
    case GL_INVALID_VALUE:
        qDebug() << "Texture: invalid value";
        break;
    case GL_INVALID_OPERATION:
        qDebug() << "Texture: invalid operation";
        break;
    }

    delete zeroes;
}

void GLWidget::createTex(GLuint* id, int w, int h, float *values)
{
    glGenTextures(1, id);
    glBindTexture(GL_TEXTURE_2D, *id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, w, h, 0, GL_RGB, GL_FLOAT, values);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
}

void GLWidget::destroyTexture()
{
    glDeleteTextures(2, velocityTexture);
    glDeleteTextures(2, densityTexture);
    glDeleteTextures(2, pressureTexture);
    glDeleteTextures(1, &divergenceTexture);
}

void GLWidget::createFBO()
{
    glGenFramebuffersEXT(1, &fbo);

}

void GLWidget::destroyFBO()
{
    glDeleteFramebuffersEXT(1, &fbo);
}

void GLWidget::velocityStep()
{
    glBindFramebufferEXT(GL_FRAMEBUFFER, fbo);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);
    addForce();
    velocityDiffusion();
    velocityAdvection();
    project();
    glBindFramebufferEXT(GL_FRAMEBUFFER, 0);
}

void GLWidget::densityStep()
{
    glBindFramebufferEXT(GL_FRAMEBUFFER, fbo);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);
    addDensity();
    densityDiffusion();
    densityAdvection();
    glBindFramebufferEXT(GL_FRAMEBUFFER, 0);
}

void GLWidget::display()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    displayShaderProgram->bind();
    displayShaderProgram->setUniformValue("densityTexture", 0);
    displayShaderProgram->setUniformValue("rwidth", 1.0f / WIDTHF);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, densityTexture[densityReadTex]);

//    glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);
//    glBindTexture(GL_TEXTURE_2D, pressureTexture[pressureReadTex]);
//    glBindTexture(GL_TEXTURE_2D, divergenceTexture);

    drawQuad(WIDTHF);

    displayShaderProgram->release();

    if(drawVel) drawVelocity();

}

void GLWidget::velocityAdvection()
{
    glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, velocityTexture[velocityWriteTex], 0);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);

    advectionShaderProgram->bind();
    advectionShaderProgram->setUniformValue("dt", dt);
    advectionShaderProgram->setUniformValue("velocity", 0);
    advectionShaderProgram->setUniformValue("x", 0);
    advectionShaderProgram->setUniformValue("rwidth", 1.0f / WIDTHF);

    drawQuad(WIDTHF);

    advectionShaderProgram->release();

    boundaryShaderProgram->bind();
    boundaryShaderProgram->setUniformValue("tex", 0);
    boundaryShaderProgram->setUniformValue("scale", -1.0f);

    boundary();

    boundaryShaderProgram->release();

    swapTex(&velocityReadTex, &velocityWriteTex);
}

void GLWidget::velocityDiffusion()
{
    if(!velDiff || (frames * fps / 60) % 3) return;

    jacobiShaderProgram->bind();
    jacobiShaderProgram->setUniformValue("x", 0);
    jacobiShaderProgram->setUniformValue("b", 0);
    jacobiShaderProgram->setUniformValue("alpha", ALPHA);
    jacobiShaderProgram->setUniformValue("rBeta", RBETA);

    for(int i = 0; i < JACOBI_ITERATIONS; i++) {

        glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, velocityTexture[velocityWriteTex], 0);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);
        drawQuad(WIDTHF);
        swapTex(&velocityReadTex, &velocityWriteTex);
    }

    jacobiShaderProgram->release();

    boundaryShaderProgram->bind();
    boundaryShaderProgram->setUniformValue("tex", 0);
    boundaryShaderProgram->setUniformValue("scale", -1.0f);

    boundary();

    boundaryShaderProgram->release();
}

void GLWidget::addForce()
{
    if((!autoForce || (frames * fps / 60) % 10) && !forceAdded) return;

    glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, velocityTexture[velocityWriteTex], 0);
    static int b = 0;
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);

    forceShaderProgram->bind();
    forceShaderProgram->setUniformValue("dt", dt * 60.0f);
    forceShaderProgram->setUniformValue("pos", WIDTHF * forcePosition.x(), HEIGHTF * forcePosition.y());
    forceShaderProgram->setUniformValue("velocity", 0);

    forceShaderProgram->setUniformValue("f", WIDTHF * forceAmount.x(), HEIGHTF * forceAmount.y(), 0.0f);

    drawQuad(WIDTHF);

    forceShaderProgram->release();


    boundaryShaderProgram->bind();
    boundaryShaderProgram->setUniformValue("tex", 0);
    boundaryShaderProgram->setUniformValue("scale", -1.0f);

    boundary();

    boundaryShaderProgram->release();

    swapTex(&velocityReadTex, &velocityWriteTex);

    forceAdded = false;
}

void GLWidget::project()
{
    glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, divergenceTexture, 0);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);

    divergenceShaderProgram->bind();
    divergenceShaderProgram->setUniformValue("velocity", 0);
    divergenceShaderProgram->setUniformValue("halfrdx", 0.5f * WIDTHF);

    drawQuad(WIDTHF);

    divergenceShaderProgram->release();

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, divergenceTexture);
    glActiveTexture(GL_TEXTURE0);
    for(int i = 0; i < JACOBI_ITERATIONS; i++) {

        jacobiShaderProgram->bind();
        jacobiShaderProgram->setUniformValue("x", 0);
        jacobiShaderProgram->setUniformValue("b", 1);
        jacobiShaderProgram->setUniformValue("alpha", -1.0f / (WIDTHF * WIDTHF));
        jacobiShaderProgram->setUniformValue("rBeta", 0.25f);


        glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, pressureTexture[pressureWriteTex], 0);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindTexture(GL_TEXTURE_2D, pressureTexture[pressureReadTex]);
        drawQuad(WIDTHF);
        swapTex(&pressureReadTex, &pressureWriteTex);


        jacobiShaderProgram->release();

        boundaryShaderProgram->bind();
        boundaryShaderProgram->setUniformValue("tex", 0);
        boundaryShaderProgram->setUniformValue("scale", 1.0f);

        boundary();

        boundaryShaderProgram->release();
    }

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, pressureTexture[pressureReadTex]);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);
    glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, velocityTexture[velocityWriteTex], 0);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    subtractgradientShaderProgram->bind();
    subtractgradientShaderProgram->setUniformValue("pressure", 1);
    subtractgradientShaderProgram->setUniformValue("velocity", 0);
    subtractgradientShaderProgram->setUniformValue("halfrdx", 0.5f * WIDTHF);

    drawQuad(WIDTHF);

    subtractgradientShaderProgram->release();

    boundaryShaderProgram->bind();
    boundaryShaderProgram->setUniformValue("tex", 0);
    boundaryShaderProgram->setUniformValue("scale", -1.0f);

    boundary();

    boundaryShaderProgram->release();

    swapTex(&velocityReadTex, &velocityWriteTex);

}

void GLWidget::densityAdvection()
{
    glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, densityTexture[densityWriteTex], 0);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, densityTexture[densityReadTex]);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);

    advectionShaderProgram->bind();
    advectionShaderProgram->setUniformValue("dt", dt);
    advectionShaderProgram->setUniformValue("velocity", 0);
    advectionShaderProgram->setUniformValue("x", 1);
    advectionShaderProgram->setUniformValue("rwidth", 1.0f / WIDTHF);

    drawQuad(WIDTHF);

    advectionShaderProgram->release();

    swapTex(&densityReadTex, &densityWriteTex);
}

void GLWidget::densityDiffusion()
{
    if(!smokeDiff || (frames * fps / 60) % 5) return;

    jacobiShaderProgram->bind();
    jacobiShaderProgram->setUniformValue("x", 0);
    jacobiShaderProgram->setUniformValue("b", 0);
    jacobiShaderProgram->setUniformValue("alpha", ALPHA);
    jacobiShaderProgram->setUniformValue("rBeta", RBETA);

    for(int i = 0; i < JACOBI_ITERATIONS; i++) {

        glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, densityTexture[densityWriteTex], 0);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindTexture(GL_TEXTURE_2D, densityTexture[densityReadTex]);
        drawQuad(WIDTHF);
        swapTex(&densityReadTex, &densityWriteTex);
    }

    jacobiShaderProgram->release();
}

void GLWidget::addDensity()
{
    if(!smokeAdded) return;

    glFramebufferTexture2DEXT(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, densityTexture[densityWriteTex], 0);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glBindTexture(GL_TEXTURE_2D, densityTexture[densityReadTex]);

    forceShaderProgram->bind();
    forceShaderProgram->setUniformValue("dt", dt * 60.0f);
    forceShaderProgram->setUniformValue("pos", WIDTHF * smokePosition.x(), HEIGHTF * smokePosition.y());
    forceShaderProgram->setUniformValue("velocity", 0);

    forceShaderProgram->setUniformValue("f", smokeColor.x(), smokeColor.y(), smokeColor.z());

    drawQuad(WIDTHF);

    forceShaderProgram->release();

    swapTex(&densityReadTex, &densityWriteTex);

    smokeAdded = false;
}

void GLWidget::drawQuad(float tex)
{

    glLoadIdentity();

    float quadMax =  1.0f;
    float quadMin = -1.0f;
    float texMax = tex;
    float texMin = 0.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(texMax, texMax);
    glVertex3f(quadMax, quadMax, 0.0f);
    glTexCoord2f(texMin, texMax);
    glVertex3f(quadMin, quadMax, 0.0f);
    glTexCoord2f(texMin, texMin);
    glVertex3f(quadMin, quadMin, 0.0f);
    glTexCoord2f(texMax, texMin);
    glVertex3f(quadMax, quadMin, 0.0f);
    glEnd();
}

void GLWidget::drawVelocity()
{
    glBindTexture(GL_TEXTURE_2D, velocityTexture[velocityReadTex]);
    velocityShaderProgram->bind();
    velocityShaderProgram->setUniformValue("velocity", 0);

    int amount = displaywidth / 8;
    for(int i = 0; i <= amount; i++) {
        for(int j = 0; j <= amount; j++) {
            glBegin(GL_LINES);
            glTexCoord2f((float)j / (float)(amount), (float)i / (float)(amount));
            glVertex3f(-1.0f + (float)j * 2.0f / (float)(amount), -1.0f +  (float)i * 2.0f / (float)(amount), 0.0f);
            glTexCoord2f((float)j / (float)(amount), (float)i / (float)(amount));
            glVertex3f(-1.0f + (float)j * 2.0f / (float)(amount), -1.0f + (float)i * 2.0f / (float)(amount), 1.0f / (1024.0f));
            glEnd();
        }
    }
    velocityShaderProgram->release();
}

void GLWidget::boundary()
{
    float quadMax =  1.0f - 1.0f / WIDTHF;
    float quadMin = -1.0f + 1.0f / WIDTHF;
    float texMax = WIDTHF - 1.0f;
    float texMin = 1.0f;

    boundaryShaderProgram->setUniformValue("offset", 0,-1);
    glBegin(GL_LINES);

    glTexCoord2f(texMax, texMax);
    glVertex3f(quadMax, quadMax, 0.0f);
    glTexCoord2f(texMin, texMax);
    glVertex3f(quadMin, quadMax, 0.0f);

    glEnd();

    boundaryShaderProgram->setUniformValue("offset", 0, 1);

    glBegin(GL_LINES);

    glTexCoord2f(texMax, texMin);
    glVertex3f( quadMax, quadMin, 0.0);
    glTexCoord2f(texMin,      texMin);
    glVertex3f(quadMin, quadMin, 0.0);

    glEnd();

    boundaryShaderProgram->setUniformValue("offset",-1, 0);

    glBegin(GL_LINES);

    glTexCoord2f(texMax, texMax);
    glVertex3f( quadMax,  quadMax, 0.0);
    glTexCoord2f(texMax, texMin);
    glVertex3f( quadMax, quadMin, 0.0);

    glEnd();

    boundaryShaderProgram->setUniformValue("offset", 1, 0);

    glBegin(GL_LINES);

    glTexCoord2f(texMin, texMax);
    glVertex3f(quadMin,  quadMax, 0.0);
    glTexCoord2f(texMin, texMin);
    glVertex3f(quadMin, quadMin, 0.0);

    glEnd();
}

void GLWidget::swapTex(GLuint *read, GLuint *write)
{
    if(*read) {
        *read = 0;
        *write = 1;
    } else {
        *read = 1;
        *write = 0;
    }
}

void GLWidget::reset()
{
    destroyTexture();
    destroyFBO();

    createFBO();
    createTexture();


    updateGL();
}
