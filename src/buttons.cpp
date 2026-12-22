#include "../include/buttons.hpp"

#include <QPainter>

TimerButton::TimerButton() = default;

void TimerButton::setGeometry(const QRect &rect) {
    button_rect = rect;
}

const QRect& TimerButton::rect() const noexcept {
    return button_rect;
}

void TimerButton::loadAssets(const int scale) {
    const QPixmap raw(":/assets/button.png");
    if (raw.isNull()) {
        button_pixmap = QPixmap();
        return;
    }

    const int scaling = (scale > 0) ? scale : 1;
    button_pixmap = raw.scaled(raw.size() * scaling, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}

void TimerButton::setAssets(const QPixmap &asset) {
    button_pixmap = asset;
}

bool TimerButton::contains(const QPoint &pos) const noexcept {
    return button_rect.contains(pos);
}

void TimerButton::paint(QPainter *painter) const {
    if (!painter || !button_rect.isValid() || button_pixmap.isNull()) {
        return;
    }

    const QPixmap scaled = button_pixmap.scaled(
        button_rect.size(),
        Qt::KeepAspectRatio,
        Qt::FastTransformation
    );
    const int draw_x = button_rect.x() + (button_rect.width() - scaled.width()) / 2;
    const int draw_y = button_rect.y() + (button_rect.height() - scaled.height()) / 2;
    painter->drawPixmap(draw_x, draw_y, scaled);
}

