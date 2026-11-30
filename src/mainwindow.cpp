#include "mainwindow.hpp"

#include <QPainter>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setFixedSize(kWindowSize, kWindowSize);
    setWindowTitle("Focus Pet");
    setWindowFlags(Qt::Window | Qt::CustomizeWindowHint | Qt::WindowTitleHint |
                   Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint | Qt::WindowCloseButtonHint);
    setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    setWindowFlag(Qt::WindowFullscreenButtonHint, false);

    loadAssets();
}
void MainWindow::loadAssets() {
    bg_pixmap_ = QPixmap(":/src/assets/bg.png");
}

void MainWindow::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    if (!bg_pixmap_.isNull()) {
        QPixmap scaled_bg = bg_pixmap_.scaled(size(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
        painter.drawPixmap(rect(), scaled_bg);
    }
}