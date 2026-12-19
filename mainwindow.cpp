// mainwindow.cpp
#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Оформление заказа обучающих курсов");
    resize(600, 500);

    // ---------- Центральный виджет ----------
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    // ---------- Поле вывода результата ----------
    textResult = new QTextEdit(this);
    textResult->setReadOnly(true);
    textResult->setPlaceholderText("Здесь появится информация о заказе...");

    // ---------- Кнопки ----------
    btnNewOrder = new QPushButton("Оформить заказ...", this);
    btnSave     = new QPushButton("Сохранить в файл", this);
    btnLoad     = new QPushButton("Загрузить из файла", this);

    connect(btnNewOrder, &QPushButton::clicked, this, &MainWindow::clickNewOrder);
    connect(btnSave,     &QPushButton::clicked, this, &MainWindow::clickSaveToFile);
    connect(btnLoad,     &QPushButton::clicked, this, &MainWindow::clickLoadFromFile);

    QHBoxLayout* buttonsLayout = new QHBoxLayout;
    buttonsLayout->addWidget(btnNewOrder);
    buttonsLayout->addWidget(btnSave);
    buttonsLayout->addWidget(btnLoad);
    buttonsLayout->addStretch();

    // ---------- Общая компоновка ----------
    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->addWidget(textResult);
    mainLayout->addLayout(buttonsLayout);
}

//  Показать данные заказа в QTextEdit
// ============================================================
void MainWindow::showOrder(OrderData d) {
    QString s = "";

    s = s + "=== ДАННЫЕ ЗАКАЗА ===\n\n";
    s = s + "ФИО:            " + d.fullName + "\n";
    s = s + "Пароль:         " + d.password + "\n";
    s = s + "Носитель:       " + d.mediaType + "\n";
    s = s + "Курсы:\n";

    for (int i = 0; i < d.courses.size(); i++) {
        s = s + "   - " + d.courses[i] + "\n";
    }

    s = s + "Способ доставки: " + d.deliveryMethod + "\n";
    s = s + "Адрес доставки:\n" + d.deliveryAddress + "\n";

    textResult->setPlainText(s);
}

//  Кнопка "Оформить заказ"
// ============================================================
void MainWindow::clickNewOrder() {
    OrderDialog dlg(this);

    // exec() показывает диалог и ждёт нажатия кнопки
    // Accepted — нажали "Сделать заказ"
    if (dlg.exec() == QDialog::Accepted) {
        OrderData d = dlg.getData();
        showOrder(d);
    }
}


//  Сохранить данные в файл через QTextStream
// ============================================================
bool MainWindow::saveOrderToFile(OrderData d, QString fileName) {
    QFile file(fileName);

    // Открываем файл на запись (текстовый режим)
    if (file.open(QIODevice::WriteOnly | QIODevice::Text) == false) {
        QMessageBox::warning(this, "Ошибка",
                             "Не удалось открыть файл для записи:\n" + fileName);
        return false;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");   // чтобы русские буквы не ломались

    // Пишем каждое поле в виде "КЛЮЧ=значение"
    out << "FULLNAME=" << d.fullName << "\n";
    out << "PASSWORD=" << d.password << "\n";
    out << "MEDIA=" << d.mediaType << "\n";

    // Курсы пишем в одну строку через разделитель |
    out << "COURSES=";
    for (int i = 0; i < d.courses.size(); i++) {
        if (i > 0) {
            out << "|";
        }
        out << d.courses[i];
    }
    out << "\n";

    out << "DELIVERY=" << d.deliveryMethod << "\n";

    // Адрес может быть многострочным — оборачиваем в маркеры
    out << "ADDRESS_BEGIN\n";
    out << d.deliveryAddress << "\n";
    out << "ADDRESS_END\n";

    file.close();
    return true;
}

// ============================================================
//  Загрузить данные из файла через QTextStream
// ============================================================
bool MainWindow::loadOrderFromFile(OrderData& d, QString fileName) {
    QFile file(fileName);

    if (file.open(QIODevice::ReadOnly | QIODevice::Text) == false) {
        QMessageBox::warning(this, "Ошибка",
                             "Не удалось открыть файл для чтения:\n" + fileName);
        return false;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8");

    bool readingAddress = false;   // читаем ли сейчас адрес
    QString addressText = "";

    // Читаем файл построчно
    while (in.atEnd() == false) {
        QString line = in.readLine();

        // Если читаем адрес
        if (readingAddress == true) {
            if (line == "ADDRESS_END") {
                readingAddress = false;
            } else {
                if (addressText.isEmpty() == false) {
                    addressText = addressText + "\n";
                }
                addressText = addressText + line;
            }
            continue;
        }

        // Ищем строки с ключами
        if (line.startsWith("FULLNAME=")) {
            d.fullName = line.mid(9);   // "FULLNAME=" — 9 символов
        } else if (line.startsWith("PASSWORD=")) {
            d.password = line.mid(9);
        } else if (line.startsWith("MEDIA=")) {
            d.mediaType = line.mid(6);
        } else if (line.startsWith("COURSES=")) {
            QString raw = line.mid(8);
            d.courses = raw.split("|", QString::SkipEmptyParts);
        } else if (line.startsWith("DELIVERY=")) {
            d.deliveryMethod = line.mid(9);
        } else if (line == "ADDRESS_BEGIN") {
            readingAddress = true;
            addressText = "";
        }
    }

    d.deliveryAddress = addressText;

    file.close();
    return true;
}

// ============================================================
//  Кнопка "Сохранить в файл"
// ============================================================
void MainWindow::clickSaveToFile() {
    // Спрашиваем у пользователя имя файла
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Сохранить заказ",
        "order.txt",
        "Текстовые файлы (*.txt)"
    );

    if (fileName.isEmpty() == true) {
        return;   // пользователь нажал "Отмена"
    }

    // Сначала надо получить данные — открываем диалог заново
    OrderDialog dlg(this);
    dlg.setWindowTitle("Заполните форму для сохранения");

    if (dlg.exec() != QDialog::Accepted) {
        return;
    }

    OrderData d = dlg.getData();

    if (saveOrderToFile(d, fileName) == true) {
        showOrder(d);
        QMessageBox::information(this, "Готово",
                                 "Данные сохранены в файл:\n" + fileName);
    }
}

//  Кнопка "Загрузить из файла"
// ============================================================
void MainWindow::clickLoadFromFile() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Загрузить заказ",
        "",
        "Текстовые файлы (*.txt)"
    );

    if (fileName.isEmpty() == true) {
        return;
    }

    OrderData d;

    if (loadOrderFromFile(d, fileName) == false) {
        return;
    }

    // Показываем в главном окне
    showOrder(d);

    // И открываем диалог с этими данными, чтобы можно было отредактировать
    OrderDialog dlg(this);
    dlg.setWindowTitle("Редактирование загруженного заказа");
    dlg.setData(d);

    if (dlg.exec() == QDialog::Accepted) {
        OrderData edited = dlg.getData();
        showOrder(edited);
    }
}
