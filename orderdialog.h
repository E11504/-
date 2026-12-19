// orderdialog.h
#ifndef ORDERDIALOG_H
#define ORDERDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QRadioButton>
#include <QCheckBox>
#include <QComboBox>
#include <QTextEdit>
#include <QPushButton>
#include <QStringList>

//  Структура — "коробка" для данных заказа.
// ============================================================
struct OrderData {
    QString fullName;         // ФИО
    QString password;         // пароль
    QString mediaType;        // носитель
    QStringList courses;      // выбранные курсы
    QString deliveryMethod;   // способ доставки
    QString deliveryAddress;  // адрес доставки
};

// ============================================================
//  Диалог "Оформление заказа" — форма из варианта 11
// ============================================================
class OrderDialog : public QDialog {
    Q_OBJECT

public:
    OrderDialog(QWidget* parent = nullptr);

    // Получить данные, которые ввёл пользователь
    OrderData getData();

    // Заполнить поля диалога готовыми данными (для редактирования)
    void setData(OrderData data);

private slots:
    void clickMakeOrder();   // нажата кнопка "Сделать заказ"
    void clickCancel();      // нажата кнопка "Отмена"

private:
    QLineEdit*    editFullName;
    QLineEdit*    editPassword;

    QRadioButton* radioDVD;
    QRadioButton* radioFlash;
    QRadioButton* radioYandex;

    QCheckBox*    checkCpp;
    QCheckBox*    checkPython;
    QCheckBox*    checkDeep;

    QComboBox*    comboDelivery;
    QTextEdit*    editAddress;

    QPushButton*  buttonMakeOrder;
    QPushButton*  buttonCancel;
};

#endif // ORDERDIALOG_H
