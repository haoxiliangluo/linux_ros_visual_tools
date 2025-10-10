/**
 * @file /src/main.cpp
 *
 * @brief Qt based gui.
 *
 * @date November 2010
 **/
/*****************************************************************************
** Includes
*****************************************************************************/

#include <QtGui>
#include <QApplication>
#include "../include/demo04_ros_qt/main_window.hpp"
#include "../include/demo04_ros_qt/loginwidget.hpp"

/*****************************************************************************
** Main
*****************************************************************************/

int main(int argc, char **argv) {

    /*********************
    ** Qt
    **********************/
    QApplication app(argc, argv);
    demo04_ros_qt::MainWindow w(argc,argv);
//    LoginWidget w1;
//    w1.show();
//    app.connect(&w1,&LoginWidget::login,&w,&QMainWindow::show);
    w.show();
    app.connect(&app, SIGNAL(lastWindowClosed()), &app, SLOT(quit()));
    int result = app.exec();

	return result;
}
