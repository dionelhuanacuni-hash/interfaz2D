#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include "ParqueEolico.h"
#include "Vista2D.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void agregarTurbina();
    void eliminarTurbina();
    void actualizarInterfaz();

private:
    void setupUI();

    ParqueEolico *parque;

    // Widgets de la GUI de control
    QListWidget *listaTurbinas;
    QLabel *labelInfoGeneral;
    QPushButton *btnAgregar;
    QPushButton *btnEliminar;

    QSpinBox *spinId;
    QDoubleSpinBox *spinVelInicial;

    // Vista 2D
    Vista2D *m_vista2D;
};

#endif // MAINWINDOW_H