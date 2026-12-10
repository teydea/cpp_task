#include "qt_plot.h"
#include <QPainter>

PlotWidget::PlotWidget(const ClosedRectangle& box, QWidget* parent)
    : QWidget(parent), box_(box)
{
    setMinimumSize(500, 500);
}

void PlotWidget::addPoint(const QPointF& pt) {
    trace_.append(pt);
    update();   // перерисовать Ч Qt сам вызовет paintEvent
}

void PlotWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), Qt::white);

    const auto& lo = box_.lower();
    const auto& hi = box_.upper();
    const double margin = 40.0;
    const double W = width() - 2.0 * margin;
    const double H = height() - 2.0 * margin;

    auto to_screen = [&](const QPointF& v) {
        return QPointF(
            margin + (v.x() - lo[0]) / (hi[0] - lo[0]) * W,
            height() - margin - (v.y() - lo[1]) / (hi[1] - lo[1]) * H);
    };

    // рамка домена
    p.setPen(QPen(Qt::black, 1));
    p.drawRect(QRectF(margin, margin, W, H));

    // траектори€ одним полилайном Ч главный бонус Qt
    if (trace_.size() >= 2) {
        QPolygonF poly;
        poly.reserve(trace_.size());
        for (const auto& pt : trace_) poly << to_screen(pt);
        p.setPen(QPen(QColor(60, 110, 200), 1.5));
        p.drawPolyline(poly);
    }

    // точки истории
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(150, 190, 255));
    for (const auto& pt : trace_)
        p.drawEllipse(to_screen(pt), 3, 3);

    // текуща€ точка
    if (!trace_.isEmpty()) {
        p.setBrush(QColor(220, 30, 30));
        p.drawEllipse(to_screen(trace_.back()), 7, 7);
    }
}