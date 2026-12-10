#pragma once
#include <QWidget>
#include <QVector>
#include <QPointF>
#include "Domain.h"

class PlotWidget : public QWidget {
public:
    explicit PlotWidget(const ClosedRectangle& box, QWidget* parent = nullptr);
    void addPoint(const QPointF& pt);

protected:
    void paintEvent(QPaintEvent*) override;

private:
    const ClosedRectangle& box_;
    QVector<QPointF> trace_;
};