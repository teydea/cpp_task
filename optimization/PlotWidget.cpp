#include "PlotWidget.h"
#include <QPainter>

PlotWidget::PlotWidget(const Vector& lo, const Vector& hi, QWidget* parent)
    : QWidget(parent), lo_(lo), hi_(hi)
{
    setMinimumSize(600, 600);
}

void PlotWidget::addPoint(double x, double y) {
    trace_.append(QPointF(x, y));
    update();
}

void PlotWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), Qt::white);

    const double margin = 40.0;
    const double W = width() - 2.0 * margin;
    const double H = height() - 2.0 * margin;

    auto to_screen = [&](const QPointF& v) {
        return QPointF(
            margin + (v.x() - lo_[0]) / (hi_[0] - lo_[0]) * W,
            height() - margin - (v.y() - lo_[1]) / (hi_[1] - lo_[1]) * H);
    };

    p.setPen(QPen(Qt::black, 1));
    p.drawRect(QRectF(margin, margin, W, H));

    if (trace_.size() >= 2) {
        QPolygonF poly;
        poly.reserve(trace_.size());
        for (const auto& pt : trace_) poly << to_screen(pt);
        p.setPen(QPen(QColor(60, 110, 200), 1.5));
        p.drawPolyline(poly);
    }

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(150, 190, 255));
    for (const auto& pt : trace_)
        p.drawEllipse(to_screen(pt), 3, 3);

    if (!trace_.isEmpty()) {
        p.setBrush(QColor(220, 30, 30));
        p.drawEllipse(to_screen(trace_.back()), 7, 7);
    }
}