// =============================================================
// GUI_KI_25_07 — Uyga vazifa 2: Kafe buyurtmasi
// KI_25_07 — MAMADALIYEV JAVLONBEK
// Alohida (mustaqil) dastur. Qt Widgets.
// =============================================================

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QRadioButton>
#include <QCheckBox>
#include <QPushButton>
#include <QMessageBox>
#include <QStringList>
#include <QtGlobal>

static QWidget *task2()
{
    QWidget *w = new QWidget;
    auto *root = new QVBoxLayout(w);

    auto *combo = new QComboBox;
    combo->addItems(QStringList() << "— Taom tanlang —" << "Osh" << "Manti"
                    << "Samsa" << "Shashlik");
    const int prices[] = {0, 25000, 30000, 15000, 45000};

    auto *spin = new QSpinBox; spin->setRange(1, 10); spin->setValue(1);
    auto *qtyRow = new QHBoxLayout;
    qtyRow->addWidget(new QLabel("Miqdor (1–10):")); qtyRow->addWidget(spin);
    qtyRow->addStretch();

    auto *size = new QGroupBox("Porsiya o'lchami");
    auto *small = new QRadioButton("Kichik (x1)");
    auto *mid   = new QRadioButton("O'rta (x1.2)");
    auto *big   = new QRadioButton("Katta (x1.5)");
    auto *sizeL = new QVBoxLayout(size);
    sizeL->addWidget(small); sizeL->addWidget(mid); sizeL->addWidget(big);

    auto *extra = new QGroupBox("Qo'shimchalar");
    auto *sauce = new QCheckBox("Sous — 5 000 so'm");
    auto *drink = new QCheckBox("Ichimlik — 10 000 so'm");
    auto *bread = new QCheckBox("Non — 3 000 so'm");
    auto *extraL = new QVBoxLayout(extra);
    extraL->addWidget(sauce); extraL->addWidget(drink); extraL->addWidget(bread);

    auto *calc = new QPushButton("Hisoblash");
    auto *result = new QLabel("Buyurtma tanlanmagan.");
    result->setWordWrap(true);

    root->addWidget(new QLabel("KAFE BUYURTMASI"));
    root->addWidget(combo); root->addLayout(qtyRow);
    root->addWidget(size); root->addWidget(extra);
    root->addWidget(calc); root->addWidget(result);

    QObject::connect(calc, &QPushButton::clicked, [=]() {
        int idx = combo->currentIndex();
        if (idx <= 0 || (!small->isChecked() && !mid->isChecked() && !big->isChecked())) {
            QMessageBox::warning(w, "Ogohlantirish",
                                 "Avval taom va porsiya o'lchamini tanlang.");
            return;
        }
        double mul = small->isChecked() ? 1.0 : (mid->isChecked() ? 1.2 : 1.5);
        int add = (sauce->isChecked() ? 5000 : 0)
                + (drink->isChecked() ? 10000 : 0)
                + (bread->isChecked() ? 3000 : 0);
        int total = qRound(prices[idx] * mul * spin->value()) + add;
        QString extras;
        if (sauce->isChecked()) extras += "sous, ";
        if (drink->isChecked()) extras += "ichimlik, ";
        if (bread->isChecked()) extras += "non, ";
        if (extras.isEmpty()) extras = "yo'q"; else extras.chop(2);
        result->setText(QString("Taom: %1\nPorsiya: %2\nMiqdor: %3\n"
                                "Qo'shimchalar: %4\n\nJAMI: %5 so'm")
                        .arg(combo->currentText())
                        .arg(small->isChecked() ? "Kichik" : (mid->isChecked() ? "O'rta" : "Katta"))
                        .arg(spin->value()).arg(extras)
                        .arg(total));
    });
    return w;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget *w = task2();
    w->setWindowTitle("2-vazifa — Kafe buyurtmasi");
    w->resize(560, 700);
    w->show();
    return app.exec();
}
