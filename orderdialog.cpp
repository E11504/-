// orderdialog.cpp
#include "orderdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QMessageBox>

OrderDialog::OrderDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Оформление заказа обучающих курсов");
    resize(520, 620);

    // ---------- Поле ФИО ----------
    editFullName = new QLineEdit(this);
    editFullName->setPlaceholderText("Иванов Иван Иванович");

    // ---------- Поле пароль ----------
    editPassword = new QLineEdit(this);
    editPassword->setEchoMode(QLineEdit::Password);   // звёздочки вместо букв
    editPassword->setPlaceholderText("не менее 6 символов");

    // ---------- Группа "Носитель" ----------
    QGroupBox* mediaBox = new QGroupBox("На каком носителе Вы хотите получить обучающий курс?", this);

    radioDVD    = new QRadioButton("DVD-диск", this);
    radioFlash  = new QRadioButton("flash", this);
    radioYandex = new QRadioButton("ссылка на Yandex.Диск", this);

    radioDVD->setChecked(true);   // пусть по умолчанию будет DVD

    QVBoxLayout* mediaLayout = new QVBoxLayout(mediaBox);
    mediaLayout->addWidget(radioDVD);
    mediaLayout->addWidget(radioFlash);
    mediaLayout->addWidget(radioYandex);

    // ---------- Группа "Курсы" ----------
    QGroupBox* coursesBox = new QGroupBox("Какие обучающие курсы Вы хотите видеть на носителе?", this);

    checkCpp    = new QCheckBox("Основы программирования на языке C++", this);
    checkPython = new QCheckBox("Основы программирования на языке Python", this);
    checkDeep   = new QCheckBox("Глубокое обучение", this);

    QVBoxLayout* coursesLayout = new QVBoxLayout(coursesBox);
    coursesLayout->addWidget(checkCpp);
    coursesLayout->addWidget(checkPython);
    coursesLayout->addWidget(checkDeep);

    // ---------- Выпадающий список способов доставки ----------
    comboDelivery = new QComboBox(this);
    comboDelivery->addItem("Почта России");
    comboDelivery->addItem("Курьерская служба");
    comboDelivery->addItem("Самовывоз");

    // ---------- Многострочное поле "адрес доставки" ----------
    editAddress = new QTextEdit(this);
    editAddress->setPlaceholderText("Введите адрес доставки...");
    editAddress->setFixedHeight(120);

    // ---------- Кнопки ----------
    buttonMakeOrder = new QPushButton("Сделать заказ", this);
    buttonCancel    = new QPushButton("Отмена", this);

    // Связываем кнопки с действиями
    connect(buttonMakeOrder, &QPushButton::clicked, this, &OrderDialog::clickMakeOrder);
    connect(buttonCancel,    &QPushButton::clicked, this, &OrderDialog::clickCancel);

    QHBoxLayout* buttonsLayout = new QHBoxLayout;
    buttonsLayout->addWidget(buttonMakeOrder);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(buttonCancel);

    // ---------- Собираем всё в кучу ----------
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    mainLayout->addWidget(new QLabel("Введите ФИО:", this));
    mainLayout->addWidget(editFullName);

    mainLayout->addWidget(new QLabel("Введите пароль:", this));
    mainLayout->addWidget(editPassword);

    mainLayout->addWidget(mediaBox);
    mainLayout->addWidget(coursesBox);

    mainLayout->addWidget(new QLabel("Выберите способ доставки:", this));
    mainLayout->addWidget(comboDelivery);

    mainLayout->addWidget(new QLabel("Введите адрес доставки:", this));
    mainLayout->addWidget(editAddress);

    mainLayout->addLayout(buttonsLayout);
}

// ============================================================
//  Собрать все данные из полей диалога
// ============================================================
OrderData OrderDialog::getData() {
    OrderData d;

    d.fullName = editFullName->text();
    d.password = editPassword->text();

    // Какой носитель выбран
    if (radioDVD->isChecked() == true) {
        d.mediaType = "DVD-диск";
    } else if (radioFlash->isChecked() == true) {
        d.mediaType = "flash";
    } else {
        d.mediaType = "ссылка на Yandex.Диск";
    }

    // Какие курсы отмечены
    if (checkCpp->isChecked() == true) {
        d.courses.append("Основы программирования на языке C++");
    }
    if (checkPython->isChecked() == true) {
        d.courses.append("Основы программирования на языке Python");
    }
    if (checkDeep->isChecked() == true) {
        d.courses.append("Глубокое обучение");
    }

    d.deliveryMethod  = comboDelivery->currentText();
    d.deliveryAddress = editAddress->toPlainText();

    return d;
}

//  Заполнить поля диалога готовыми данными
// ============================================================
void OrderDialog::setData(OrderData d) {
    editFullName->setText(d.fullName);
    editPassword->setText(d.password);

    // Восстанавливаем носитель
    if (d.mediaType == "DVD-диск") {
        radioDVD->setChecked(true);
    } else if (d.mediaType == "flash") {
        radioFlash->setChecked(true);
    } else {
        radioYandex->setChecked(true);
    }

    // Сначала снимаем все галочки
    checkCpp->setChecked(false);
    checkPython->setChecked(false);
    checkDeep->setChecked(false);

    // Потом ставим нужные
    for (int i = 0; i < d.courses.size(); i++) {
        QString c = d.courses[i];
        if (c == "Основы программирования на языке C++") {
            checkCpp->setChecked(true);
        }
        if (c == "Основы программирования на языке Python") {
            checkPython->setChecked(true);
        }
        if (c == "Глубокое обучение") {
            checkDeep->setChecked(true);
        }
    }

    // Способ доставки
    int index = comboDelivery->findText(d.deliveryMethod);
    if (index != -1) {
        comboDelivery->setCurrentIndex(index);
    }

    // Адрес
    editAddress->setPlainText(d.deliveryAddress);
}

// ============================================================
//  Кнопка "Сделать заказ"
// ============================================================
void OrderDialog::clickMakeOrder() {
    OrderData d = getData();

    // Проверяем, что ФИО не пустое
    if (d.fullName.trimmed().isEmpty() == true) {
        QMessageBox::warning(this, "Ошибка", "Введите ФИО!");
        return;
    }

    // Проверяем, что выбран хотя бы один курс
    if (d.courses.isEmpty() == true) {
        QMessageBox::warning(this, "Ошибка", "Выберите хотя бы один курс!");
        return;
    }

    accept();   // закрыть диалог с результатом "OK"
}

// ============================================================
//  Кнопка "Отмена"
// ============================================================
void OrderDialog::clickCancel() {
    reject();   // закрыть диалог с результатом "Отмена"
}
