#include "mainwindow.hpp"

#include <QPainter>
#include <QFont>
#include <QRect>
#include <QString>
#include <QStringList>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QPainterPath>
#include <QPen>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setFixedSize(kWindowSize, kWindowSize);
    setWindowTitle("Focus Pet");
    setWindowFlags(Qt::Window | Qt::CustomizeWindowHint | Qt::WindowTitleHint |
                   Qt::WindowSystemMenuHint | Qt::WindowMinimizeButtonHint | Qt::WindowCloseButtonHint);
    setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    setWindowFlag(Qt::WindowFullscreenButtonHint, false);

    loadAssets();
    connect(&focus_timer, &QTimer::timeout, this, &MainWindow::TimerTick);
    focus_timer.start(1000);
}
void MainWindow::loadAssets() {
    bg_pixmap = QPixmap(":/src/assets/bg.png");
    if (!bg_pixmap.isNull()) {
        bg_pixmap = bg_pixmap.scaled(size(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (const int font_id = QFontDatabase::addApplicationFont(":/src/assets/fredoka-one.one-regular.ttf"); font_id != -1) {
        if (const QStringList families = QFontDatabase::applicationFontFamilies(font_id); !families.isEmpty()) {
            timer_font = QFont(families.first());
            timer_font.setPixelSize(48);
            timer_font.setWeight(QFont::Normal);
            timer_font.setLetterSpacing(QFont::PercentageSpacing, 115.0);
            timer_font.setStyleStrategy(QFont::PreferAntialias);
        }
    }
}

void MainWindow::TimerTick() {
    if (remaining > 0) {
        --remaining;
    }
    else {
        focus_timer.stop();
    }
    update();
}

void MainWindow::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    if (!bg_pixmap.isNull()) {
        painter.drawPixmap(rect(), bg_pixmap);
    }

    const int minutes = remaining / 60;
    const int seconds = remaining % 60;

    const QString left_text = QString("%1:").arg(minutes, 2, 10, '0');
    const QString right_text = QString("%1").arg(seconds, 2, 10, '0');

    constexpr int kBoxWidth = 240;
    constexpr int kBoxHeight = 64;
    constexpr int kExtraGap = 3;

    const int box_x = (width() - kBoxWidth) / 2;
    const int box_y = height() / 5;
    const QRect timer_rect(box_x, box_y, kBoxWidth, kBoxHeight);

    const QFontMetricsF metrics(timer_font);
    const double left_w = metrics.horizontalAdvance(left_text);
    const double right_w = metrics.horizontalAdvance(right_text);
    const double total_w = left_w + right_w + kExtraGap;
    const double start_x = timer_rect.x() + (timer_rect.width() - total_w) / 2.0;
    const double right_x = start_x + left_w + kExtraGap;
    const double baseline_y = timer_rect.y() + (timer_rect.height() + metrics.ascent() - metrics.descent()) / 2.0;

    QPainterPath path;
    path.addText(QPointF(start_x, baseline_y), timer_font, left_text);
    path.addText(QPointF(right_x, baseline_y), timer_font, right_text);

    const QPen outline(Qt::black, 4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.strokePath(path, outline);
    painter.fillPath(path, Qt::white);
}
