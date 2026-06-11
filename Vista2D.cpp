#include "Vista2D.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsRectItem>
#include <QGraphicsPolygonItem>
#include <QGraphicsTextItem>
#include <QBrush>
#include <QPen>
#include <cmath>

Vista2D::Vista2D(ParqueEolico *parque, QWidget *parent)
	: QGraphicsView(parent), m_parque(parque)
{
	m_scene = new QGraphicsScene(this);
	setScene(m_scene);
	setRenderHint(QPainter::Antialiasing);
	setSceneRect(-220, -220, 440, 440);
	setBackgroundBrush(QBrush(QColor(135, 206, 235))); // cielo celeste
	
	// Suelo (césped)
	m_scene->addRect(-220, -30, 440, 250, Qt::NoPen, QBrush(QColor(34, 139, 34)));
	
	m_timer = new QTimer(this);
	connect(m_timer, &QTimer::timeout, this, &Vista2D::actualizarVista);
	m_timer->start(50); // 20 fps
	
	connect(m_parque, &ParqueEolico::datosActualizados, this, &Vista2D::actualizarVista);
	actualizarVista();
}

void Vista2D::actualizarVista()
{
	// Limpiar todos los items excepto el suelo (rectángulo grande de fondo)
	QList<QGraphicsItem*> items = m_scene->items();
	for (auto *item : items) {
		// No eliminar el suelo
		if (item->type() == QGraphicsRectItem::Type && item->boundingRect().height() == 250)
			continue;
		delete item;
	}
	m_aspasItems.clear();
	
	const auto &turbinas = m_parque->getTurbinas();
	int n = turbinas.size();
	for (int i = 0; i < n; ++i) {
		double angulo = i * 2 * M_PI / qMax(1, n);
		float radio = 140.0f;
		QPointF pos(radio * cos(angulo), radio * sin(angulo));
		TurbinaEolica *t = turbinas[i];
		dibujarTurbina(t->getId(), pos, t->getVelocidadViento(), t->getEstado());
	}
}

void Vista2D::dibujarTurbina(int id, const QPointF &pos, double velViento, const QString &estado)
{
	// Torre
	QGraphicsRectItem *torre = new QGraphicsRectItem(-6, 0, 12, 50);
	torre->setBrush(Qt::gray);
	torre->setPen(Qt::NoPen);
	torre->setPos(pos);
	m_scene->addItem(torre);
	
	// Góndola
	QGraphicsEllipseItem *gondola = new QGraphicsEllipseItem(-12, -12, 24, 16);
	gondola->setBrush(Qt::darkGray);
	gondola->setPen(Qt::NoPen);
	gondola->setPos(pos);
	m_scene->addItem(gondola);
	
	// Aspas (polígono con forma de hélice)
	QPolygonF aspa;
	aspa << QPointF(0, -35) << QPointF(5, -10) << QPointF(0, 0) << QPointF(-5, -10);
	QGraphicsPolygonItem *rotor = new QGraphicsPolygonItem(aspa);
	rotor->setBrush(estado == "Encendido" ? Qt::white : Qt::red);
	rotor->setPen(Qt::NoPen);
	rotor->setPos(pos);
	rotor->setTransformOriginPoint(0, 0);
	m_scene->addItem(rotor);
	
	// Ángulo de giro (acumulativo según velocidad)
	double angulo = m_angulos.value(id, 0.0);
	angulo += velViento * 2.8; // factor visual de giro
	rotor->setRotation(angulo);
	m_angulos[id] = angulo;
	m_aspasItems[id] = rotor;
	
	// Etiqueta con ID y potencia (calculada)
	double potencia = 0.5 * velViento * velViento * velViento;
	QString texto = QString("ID %1\n%2 kW").arg(id).arg(potencia, 0, 'f', 1);
	QGraphicsTextItem *textoItem = new QGraphicsTextItem(texto);
	textoItem->setDefaultTextColor(Qt::white);
	textoItem->setFont(QFont("Arial", 8));
	textoItem->setPos(pos.x() - 25, pos.y() + 35);
	m_scene->addItem(textoItem);
}
