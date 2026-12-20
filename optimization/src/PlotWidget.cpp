#include "PlotWidget.h"

#include <QMouseEvent>
#include <QPainter>

#include <algorithm>
#include <cmath>
#include <utility>

#include "Function.h"

PlotWidget::PlotWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(600, 480);
    setCursor(Qt::CrossCursor);
}

void PlotWidget::setSurface(const Vector& lo, const Vector& hi, const Function& function,
    const QString& heading) {
    lo_ = lo;
    hi_ = hi;
    heading_ = heading;
    heatmap_ = QImage(300, 300, QImage::Format_RGB32);
    const int w = heatmap_.width();
    const int h = heatmap_.height();
    std::vector<double> levels(w * h);
    double minLevel = 0.0, maxLevel = 0.0;
    for (int row = 0; row < h; ++row) {
        for (int col = 0; col < w; ++col) {
            const Vector point{
                lo_[0] + (col + 0.5) / w * (hi_[0] - lo_[0]),
                hi_[1] - (row + 0.5) / h * (hi_[1] - lo_[1])
            };
            const double value = function.value(point);
            const double level = std::copysign(std::log10(1.0 + std::abs(value)), value);
            minLevel = std::min(minLevel, level);
            levels[row * w + col] = level;
            maxLevel = std::max(maxLevel, level);
        }
    }

    for (int row = 0; row < h; ++row) {
        for (int col = 0; col < w; ++col) {
            const double level = levels[row * w + col];
            const double t = maxLevel > minLevel ? (level - minLevel) / (maxLevel - minLevel) : 0.0;
            QColor color(235 + int(13 * t), 245 - int(19 * t), 255 - int(45 * t));
            // Mark contours on the signed logarithmic scale.
            if ((col > 0 && int(level) != int(levels[row * w + col - 1])) ||
                (row > 0 && int(level) != int(levels[(row - 1) * w + col]))) {
                color = QColor(176, 175, 169);
            }
            heatmap_.setPixelColor(col, row, color);
        }
    }
}

void PlotWidget::setStartCallback(std::function<void(double, double)> callback) {
    startCallback_ = std::move(callback);
}

int PlotWidget::beginRun(double x, double y, double f) {
    ++runId_;
    trace_.clear();
    trace_.append(QPointF(x, y));
    status_ = QString("Start (%1, %2)    f = %3    Running...")
        .arg(x, 0, 'g', 7).arg(y, 0, 'g', 7).arg(f, 0, 'g', 6);
    update();
    return runId_;
}

void PlotWidget::addPoints(const std::vector<QPointF>& points, int runId) {
    if (runId != runId_) return;
    for (const auto& point : points) trace_.append(point);
    update();
}

void PlotWidget::setResult(double f, int iterations, const QString& reason, int runId) {
    if (runId != runId_) return;
    status_ = QString("Result (%1, %2)    f = %3    Steps: %4\n%5")
        .arg(trace_.back().x(), 0, 'g', 7)
        .arg(trace_.back().y(), 0, 'g', 7)
        .arg(f, 0, 'g', 6)
        .arg(iterations)
        .arg(reason);
    update();
}

QRectF PlotWidget::plotRect() const {
    QRectF area(68, 96, width() - 92, height() - 180);
    if (hi_[0] - lo_[0] == hi_[1] - lo_[1]) {
        const double side = std::min(area.width(), area.height());
        const auto center = area.center();
        area.setSize(QSizeF(side, side));
        area.moveCenter(center);
    }
    return area;
}

QPointF PlotWidget::toScreen(const QPointF& point) const {
    const QRectF r = plotRect();
    return QPointF(r.left() + (point.x() - lo_[0]) / (hi_[0] - lo_[0]) * r.width(),
        r.bottom() - (point.y() - lo_[1]) / (hi_[1] - lo_[1]) * r.height());
}

void PlotWidget::paintEvent(QPaintEvent*) {
    if (heatmap_.isNull()) return;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.fillRect(rect(), QColor(250, 251, 253));
    p.setPen(QColor(35, 44, 58));
    QFont heading = p.font();
    heading.setPointSize(13);
    heading.setBold(true);
    p.setFont(heading);
    p.drawText(QRectF(24, 12, width() - 48, 28),
        heading_);

    QFont label = p.font();
    label.setPointSize(9);
    label.setBold(false);
    p.setFont(label);
    p.setPen(QColor(75, 85, 100));
    p.drawText(QRectF(24, 43, width() - 48, 19),
        "Background: signed log10(1 + |f|)     Lines: equal function values");
    p.drawText(QRectF(24, 64, width() - 48, 19),
        "Green: start     Blue: search path     Red: current point     Click the plot to restart");

    const QRectF r = plotRect();
    p.drawImage(r, heatmap_);
    p.setPen(QPen(QColor(150, 158, 169, 120), 1, Qt::DashLine));
    for (int i = 1; i < 5; ++i) {
        const double x = r.left() + i * r.width() / 5.0;
        const double y = r.top() + i * r.height() / 5.0;
        p.drawLine(QPointF(x, r.top()), QPointF(x, r.bottom()));
        p.drawLine(QPointF(r.left(), y), QPointF(r.right(), y));
    }
    p.setPen(QPen(QColor(75, 85, 100), 1));
    p.drawRect(r);
    for (int i = 0; i <= 5; ++i) {
        const double x = r.left() + i * r.width() / 5.0;
        const double y = r.bottom() - i * r.height() / 5.0;
        p.drawText(QRectF(x - 30, r.bottom() + 5, 60, 18), Qt::AlignCenter,
            QString::number(lo_[0] + i * (hi_[0] - lo_[0]) / 5.0, 'g', 3));
        p.drawText(QRectF(r.left() - 64, y - 10, 58, 20), Qt::AlignRight | Qt::AlignVCenter,
            QString::number(lo_[1] + i * (hi_[1] - lo_[1]) / 5.0, 'g', 3));
    }
    p.drawText(QRectF(r.right() - 16, r.bottom() + 26, 22, 18), "x");
    p.drawText(QRectF(r.left() - 21, r.top() - 23, 18, 18), "y");

    p.save();
    p.setClipRect(r);
    if (trace_.size() >= 2) {
        QPolygonF path;
        path.reserve(trace_.size());
        for (const auto& point : trace_) path << toScreen(point);
        p.setPen(QPen(QColor(28, 91, 190), 2));
        p.drawPolyline(path);
    }
    if (!trace_.isEmpty()) {
        p.setPen(QPen(Qt::white, 2));
        p.setBrush(QColor(35, 150, 86));
        p.drawEllipse(toScreen(trace_.front()), 7, 7);
        if (trace_.size() > 1) {
            p.setBrush(QColor(220, 49, 55));
            p.drawEllipse(toScreen(trace_.back()), 6, 6);
        }
    }
    p.restore();

    p.setPen(QColor(35, 44, 58));
    p.drawText(QRectF(24, height() - 46, width() - 48, 44), Qt::AlignLeft, status_);
}

void PlotWidget::mousePressEvent(QMouseEvent* event) {
    if (!heatmap_.isNull() && event->button() == Qt::LeftButton && plotRect().contains(event->position())) {
        const QRectF r = plotRect();
        const double x = lo_[0] + (event->position().x() - r.left()) / r.width() * (hi_[0] - lo_[0]);
        const double y = lo_[1] + (r.bottom() - event->position().y()) / r.height() * (hi_[1] - lo_[1]);
        if (startCallback_) startCallback_(x, y);
    }
    else {
        QWidget::mousePressEvent(event);
    }
}
