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

private:
    void loadAssets();
    void TimerTick();
    void syncToggleButton();
    void setupToggleButton();
    TimerButton toggle_button;

    static constexpr int kWindowSize = 512;

    FocusCore core;
    QPixmap bg_pixmap;
    QPixmap play_pixmap;
    QPixmap pause_pixmap;
    QTimer focus_timer;
    QFont timer_font;
    int remaining = 20;
};