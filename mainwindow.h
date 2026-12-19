// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QPushButton>
#include "orderdialog.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);

private slots:
    void clickNewOrder();     // "Оформить заказ"
    void clickSaveToFile();   // "Сохранить в файл"
    void clickLoadFromFile(); // "Загрузить из файла"

private:
    QTextEdit*   textResult;   // сюда выводим данные
    QPushButton* btnNewOrder;
    QPushButton* btnSave;
    QPushButton* btnLoad;

    // Показать заказ в QTextEdit
    void showOrder(OrderData d);

    // Сохранить заказ в файл (возвращает true, если всё ок)
    bool saveOrderToFile(OrderData d, QString fileName);

    // Загрузить заказ из файла
    bool loadOrderFromFile(OrderData& d, QString fileName);
};

#endif // MAINWINDOW_H
