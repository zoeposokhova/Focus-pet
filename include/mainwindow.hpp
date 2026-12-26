#pragma once

#include "core.hpp"
#include "buttons.hpp"

#include <QMainWindow>
#include <QPixmap>
#include <QTimer>
#include <QFont>
#include <QMouseEvent>

class QPaintEvent;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    static constexpr int kScale = 4;
    static constexpr int kFrameW = 134 * kScale;
    static constexpr int kFrameH = 142 * kScale;
    static constexpr int kContentW = 128 * kScale;
    static constexpr int kContentH = 128 * kScale;
    static constexpr int kWindowSize = 512;

    void loadAssets();
    void TimerTick();
    void syncToggleButton();
    void setupToggleButton();
    void setupFrame();
    void paintFrame(QPainter& painter) const;

    TimerButton toggle_button;

    FocusCore core;
    QPixmap frame_pixmap;
    QPixmap bg_pixmap;
    QPixmap play_pixmap;
    QPixmap pause_pixmap;
    QTimer focus_timer;
    QFont timer_font;
    int remaining = 20;

    QRect content_rect;
    QRect title_bar_rect;
    QRect minimize_rect;
    QRect close_rect;
    bool dragging_window = false;
    QPoint drag_offset;
};