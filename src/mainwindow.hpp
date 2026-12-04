#pragma once

#include <QMainWindow>
#include <QPixmap>
#include <QTimer>
#include <QFont>

class QPaintEvent;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void loadAssets();
    void TimerTick();

    static constexpr int kWindowSize = 512;

    QPixmap bg_pixmap;
    QTimer focus_timer;
    QFont timer_font;
    int remaining = 20;
};