#include "../include/mainwindow.hpp"
#include "../include/core.hpp"
#include"../include/buttons.hpp"

#include <algorithm>
#include <QPainter>
#include <QFont>
#include <QRect>
#include <QString>
#include <QStringList>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QMouseEvent>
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
    setupToggleButton();
    core.startFocus();
    syncToggleButton();

    connect(&focus_timer, &QTimer::timeout, this, &MainWindow::TimerTick);
    focus_timer.start(1000);
}

void MainWindow::loadAssets() {
    bg_pixmap = QPixmap(":/src/assets/bg_green.png");
    if (!bg_pixmap.isNull()) {
        bg_pixmap = bg_pixmap.scaled(size(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    play_pixmap = QPixmap(":/src/assets/play_green.png");
    pause_pixmap = QPixmap(":/src/assets/pause_green.png");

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

void MainWindow::setupToggleButton() {
    constexpr int kBoxHeight = 64;
    constexpr int kGap = 16;

    const QSize sprite_size = !play_pixmap.isNull()
        ? play_pixmap.size() * 4
        : QSize(48, 48);

    const int box_y = height() / 5;
    const int button_x = (width() - sprite_size.width()) / 2;
    const int button_y = box_y + kBoxHeight + kGap;
    toggle_button.setGeometry(QRect(QPoint(button_x, button_y), sprite_size));
}

void MainWindow::syncToggleButton() {
    const bool ok = (core.timer() == TimerState::Focus || core.timer() == TimerState::Break);
    toggle_button.setAssets(ok ? pause_pixmap : play_pixmap);
}

void MainWindow::TimerTick() {
    core.tick(1);
    syncToggleButton();
    update();
}

void MainWindow::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) {
        QMainWindow::mousePressEvent(event);
        return;
    }
    if (toggle_button.contains(event->pos())) {
        if (const bool ok = (core.timer() == TimerState::Focus || core.timer() == TimerState::Break)) {
            core.stopTimer();
        }
        else {
            core.resumeTimer();
        }
        syncToggleButton();
        update();
        return;
    }
    QMainWindow::mousePressEvent(event);
}

void MainWindow::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    if (!bg_pixmap.isNull()) {
        painter.drawPixmap(rect(), bg_pixmap);
    }

    remaining = std::max(0, core.remaining());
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

    toggle_button.paint(&painter);
}
