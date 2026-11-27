#include "mainwindow.h"

int simextent[EXTAMOUNT] = {EVENSMALLEREXTENT, SMALLEXTENT, MEDIUMEXTENT, BIGEXTENT, REALLYBIGEXTENT, HUGE};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    fps = 60;
    ext = 512;

    menuBar = new QMenuBar(this);
    statusBar = new QStatusBar(this);
    statusBarLabel = new QLabel(statusBar);
    statusBarLabel->setMinimumWidth(256);
    setStatusBarText();
    toolBar = new QToolBar(this);

    mainWidget = new GLWidget(this);

    showVelocity = new QCheckBox("show velocity", toolBar);
    velocityDiffusion = new QCheckBox("velocity diffusion", toolBar);
    smokeDiffusion = new QCheckBox("smoke diffusion", toolBar);
    autoForce = new QCheckBox("static force", toolBar);

    chooseColor = new QAction("color", toolBar);
    reset = new QAction("reset", toolBar);

    setExtentSlider = new QSlider(Qt::Horizontal, toolBar);
    setExtentSlider->setRange(0, EXTAMOUNT - 1);
    setExtentSlider->setSingleStep(1);
    setExtentSlider->setPageStep(1);
    setExtentSlider->setTickPosition(QSlider::TicksBelow);
    setExtentSlider->setSizePolicy(QSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum));
    setExtentSlider->setValue(1);

    toolBar->addWidget(showVelocity);
    toolBar->addWidget(velocityDiffusion);
    toolBar->addWidget(smokeDiffusion);
    toolBar->addWidget(autoForce);
    toolBar->addAction(chooseColor);
    toolBar->addWidget(setExtentSlider);
    toolBar->addAction(reset);

    addToolBar(toolBar);
    setMenuBar(menuBar);
    setStatusBar(statusBar);
    setCentralWidget(mainWidget);

    connect(showVelocity, SIGNAL(toggled(bool)), mainWidget, SLOT(showVelocity(bool)));
    connect(velocityDiffusion, SIGNAL(toggled(bool)), mainWidget, SLOT(setVelocityDiffusion(bool)));
    connect(smokeDiffusion, SIGNAL(toggled(bool)), mainWidget, SLOT(setSmokeDiffusion(bool)));
    connect(autoForce, SIGNAL(toggled(bool)), mainWidget, SLOT(setAutoForce(bool)));
    connect(setExtentSlider, SIGNAL(valueChanged(int)), mainWidget, SLOT(setExtent(int)));
    connect(setExtentSlider, SIGNAL(valueChanged(int)), this, SLOT(setExtent(int)));
    connect(chooseColor, SIGNAL(triggered()), this, SLOT(color()));
    connect(reset, SIGNAL(triggered()), mainWidget, SLOT(reset()));
    connect(mainWidget, SIGNAL(showFPS(int)), this, SLOT(setFps(int)));
}

MainWindow::~MainWindow()
{
    
}

void MainWindow::setStatusBarText()
{
    statusBarLabel->setText("FPS: " + QString::number(fps) + " | simulation size: " + QString::number(ext) + "x" + QString::number(ext));
}

void MainWindow::color()
{
    QColor c = QColorDialog::getColor();
    mainWidget->setSmokeColor(QVector3D(c.redF(), c.greenF(), c.blueF()));
}

void MainWindow::setFps(int val)
{
    fps = val;
    setStatusBarText();
}

void MainWindow::setExtent(int val)
{
    ext = simextent[val];
    setStatusBarText();
}
