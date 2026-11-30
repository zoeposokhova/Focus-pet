#pragma once

#include <QMainWindow>
#include <QPixmap>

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

    static constexpr int kWindowSize = 512;

    QPixmap bg_pixmap_;
};