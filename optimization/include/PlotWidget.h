#pragma once
#include <QWidget>
#include <QVector>
#include <QPointF>
#include <QImage>
#include <functional>
#include <vector>

using Vector = std::vector<double>;
class Function;

class PlotWidget : public QWidget {
public:
    explicit PlotWidget(QWidget* parent = nullptr);
    void setSurface(const Vector& lo, const Vector& hi, const Function& function,
        const QString& heading);
    void setStartCallback(std::function<void(double, double)> callback);
    int beginRun(double x, double y, double f);
    void addPoints(const std::vector<QPointF>& points, int runId);
    void setResult(double f, int iterations, const QString& reason, int runId);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    QRectF plotRect() const;
    QPointF toScreen(const QPointF& point) const;
    Vector lo_, hi_;
    QString heading_;
    QImage heatmap_;
    QVector<QPointF> trace_;
    std::function<void(double, double)> startCallback_;
    QString status_;
    int runId_ = 0;
};
