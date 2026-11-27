#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtGui>
#include "glwidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public slots:
    void color();
    void setFps(int val);
    void setExtent(int val);
    
public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

protected:

    void setStatusBarText();

    QMenuBar *menuBar;
    QToolBar *toolBar;
    QStatusBar *statusBar;
    QLabel *statusBarLabel;

    QCheckBox *showVelocity;
    QCheckBox *velocityDiffusion;
    QCheckBox *smokeDiffusion;
    QCheckBox *autoForce;

    QSlider *setExtentSlider;

    QAction *chooseColor;
    QAction *reset;

    GLWidget *mainWidget;

    int fps, ext;


};

#endif // MAINWINDOW_H
