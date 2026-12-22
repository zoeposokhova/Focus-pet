#pragma once

#include <QPixmap>
#include <QPoint>
#include <QRect>
#include <QString>

class QPainter;

class TimerButton {
    public:
        TimerButton();

        void setGeometry(const QRect& rect);
        [[nodiscard]] const QRect& rect() const noexcept;

        void loadAssets(int scale);
        void setAssets(const QPixmap& asset);
        [[nodiscard]] bool contains(const QPoint& pos) const noexcept;
        void paint(QPainter *painter) const;

private:
    QRect button_rect;
    QPixmap button_pixmap;
};