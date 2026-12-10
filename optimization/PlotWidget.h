#pragma once
#include <QWidget>
#include <QVector>
#include <QPointF>
#include <vector>

using Vector = std::vector<double>;

class PlotWidget : public QWidget {
public:
    PlotWidget(const Vector& lo, const Vector& hi, QWidget* parent = nullptr);
    void addPoint(double x, double y);

protected:
    void paintEvent(QPaintEvent*) override;

private:
    Vector lo_, hi_;
    QVector<QPointF> trace_;
};