#ifndef VISTA2D_H
#define VISTA2D_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMap>
#include <QTimer>
#include "ParqueEolico.h"

class Vista2D : public QGraphicsView
{
    Q_OBJECT
public:
    explicit Vista2D(ParqueEolico *parque, QWidget *parent = nullptr);

public slots:
    void actualizarVista();

private:
    void dibujarTurbina(int id, const QPointF &pos, double velViento, const QString &estado);

    ParqueEolico *m_parque;
    QGraphicsScene *m_scene;
    QMap<int, QGraphicsPolygonItem*> m_aspasItems;
    QMap<int, double> m_angulos;
    QTimer *m_timer;
};

#endif // VISTA2D_H