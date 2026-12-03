#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tblKayitlar->setHorizontalHeaderLabels({"Tür", "Açıklama", "Değer"});
    ui->tblKayitlar->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    setWindowTitle("Makro & Antrenman Takip Asistanı");
    connect(ui->btnEkle, &QPushButton::clicked, this, &MainWindow::kayitEkle);

    connect(ui->btnSil, &QPushButton::clicked, this, &MainWindow::kayitSil);
    verileriYukle();

    connect(ui->cmbTur, &QComboBox::currentTextChanged, this, &MainWindow::turDegisti);
    turDegisti(ui->cmbTur->currentText()); // Program ilk açıldığında da kutuları ayarlasın

    // Tablo satır seçimi ve görünüm iyileştirmeleri
    ui->tblKayitlar->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tblKayitlar->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tblKayitlar->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tblKayitlar->verticalHeader()->setVisible(false);

    // Modern Koyu Tema (QSS)
    this->setStyleSheet(R"(
        QMainWindow {
            background-color: #181a1f;
        }
        QLineEdit, QComboBox {
            background-color: #23272e;
            color: #e6e6e6;
            border: 1px solid #353b45;
            border-radius: 6px;
            padding: 7px 10px;
            font-size: 13px;
        }
        QLineEdit:focus, QComboBox:focus {
            border: 1px solid #3b82f6;
        }
        QLineEdit:disabled {
            background-color: #1c1f24;
            color: #5c6370;
        }
        QPushButton#btnEkle {
            background-color: #2563eb;
            color: #ffffff;
            border: none;
            border-radius: 6px;
            padding: 7px 16px;
            font-weight: bold;
            font-size: 13px;
        }
        QPushButton#btnEkle:hover {
            background-color: #1d4ed8;
        }
        QPushButton#btnSil {
            background-color: #dc2626;
            color: #ffffff;
            border: none;
            border-radius: 6px;
            padding: 7px 14px;
            font-weight: bold;
            font-size: 13px;
        }
        QPushButton#btnSil:hover {
            background-color: #b91c1c;
        }
        QTableWidget {
            background-color: #21252b;
            color: #e6e6e6;
            gridline-color: #2c313a;
            border: 1px solid #353b45;
            border-radius: 6px;
            font-size: 13px;
            selection-background-color: #2b4c7e;
            selection-color: #ffffff;
        }
        QHeaderView::section {
            background-color: #1b1e23;
            color: #9da5b4;
            padding: 8px;
            border: none;
            border-bottom: 1px solid #353b45;
            font-weight: bold;
            font-size: 13px;
        }
        QLabel#lblOzet {
            color: #d1d5db;
            font-size: 13px;
            font-weight: bold;
            padding: 4px;
        }
    )");
}

MainWindow::~MainWindow()

{
    delete ui;
}

void MainWindow::kayitEkle()
{
    QString tur = ui->cmbTur->currentText();

    QString aciklama = ui->txtAciklama->text().trimmed();

    QString deger = ui->txtDeger->text().trimmed();
    QString protein = ui->txtProtein->text().trimmed();

    if (aciklama.isEmpty() || deger.isEmpty())
    {
        QMessageBox::warning(this, "Eksik Bilgi", "Lütfen tüm alanları doldurun.");
        return;
    }

    if (!protein.isEmpty())
    {
        deger += " | " + protein + "g protein";
    }

    int yeniSatir = ui->tblKayitlar->rowCount();
    ui->tblKayitlar->insertRow(yeniSatir);

    ui->tblKayitlar->setItem(yeniSatir, 0, new QTableWidgetItem(tur));

    ui->tblKayitlar->setItem(yeniSatir, 1, new QTableWidgetItem(aciklama));

    ui->tblKayitlar->setItem(yeniSatir, 2, new QTableWidgetItem(deger));

    kayitListesi.append({tur, aciklama, deger});

    dosyayaKaydet(tur, aciklama, deger);
    ozetiGuncelle();

    ui->txtAciklama->clear();
    ui->txtDeger->clear();
    ui->txtAciklama->setFocus();
    ui->txtProtein->clear();
}

void MainWindow::dosyayaKaydet(const QString &tur, const QString &aciklama, const QString &deger)
{
    QFile dosya("takip_verileri.txt");

    if (dosya.open(QIODevice::Append | QIODevice::Text))
    {
        QTextStream out(&dosya);
        out << tur << ";" << aciklama << ";" << deger << "\n";

        dosya.close();
    }
}

void MainWindow::verileriYukle()
{
    QFile dosya("takip_verileri.txt");

    if (!dosya.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        ozetiGuncelle();

        return;
    }
    else
    {
        QTextStream in(&dosya);

        while (!in.atEnd())
        {
            QString satir = in.readLine();
            QStringList parcalar = satir.split(";");

            if (parcalar.size() == 3)
            {
                int s = ui->tblKayitlar->rowCount();
                ui->tblKayitlar->insertRow(s);
                ui->tblKayitlar->setItem(s, 0, new QTableWidgetItem(parcalar[0]));
                ui->tblKayitlar->setItem(s, 1, new QTableWidgetItem(parcalar[1]));
                ui->tblKayitlar->setItem(s, 2, new QTableWidgetItem(parcalar[2]));
                kayitListesi.append({parcalar[0], parcalar[1], parcalar[2]});
            }
        }
        dosya.close();
        ozetiGuncelle();
    }
}

void MainWindow::ozetiGuncelle()
{
    int toplamKalori = 0;
    int toplamProtein = 0;
    int hedefKalori = 1850;
    int hedefProtein = 140;

    QRegularExpression sayiBul("(\\d+)");

    for (const Kayit &k : kayitListesi)
    {
        if (k.tur == "Besin")
        {
            QStringList bolumler = k.deger.split("|");

            QRegularExpressionMatch eslesmeKcal = sayiBul.match(bolumler[0]);
            if (eslesmeKcal.hasMatch())
            {
                toplamKalori += eslesmeKcal.captured(1).toInt();
            }

            if (bolumler.size() > 1)
            {
                QRegularExpressionMatch eslesmeProt = sayiBul.match(bolumler[1]);
                if (eslesmeProt.hasMatch())
                {
                    toplamProtein += eslesmeProt.captured(1).toInt();
                }
            }
        }
    }

    int kalanKalori = hedefKalori - toplamKalori;
    int kalanProtein = hedefProtein - toplamProtein;

    ui->lblOzet->setText(
        "Kayıt: " + QString::number(kayitListesi.size()) +
        "  |  Kalori: " + QString::number(toplamKalori) + " / " + QString::number(hedefKalori) + " kcal (Kalan: " + QString::number(kalanKalori) + ")" +
        "  |  Protein: " + QString::number(toplamProtein) + " / " + QString::number(hedefProtein) + " g (Kalan: " + QString::number(kalanProtein) + " g)");
}

void MainWindow::kayitSil()
{
    int seciliSatir = ui->tblKayitlar->currentRow();

    if (seciliSatir < 0)
    {
        QMessageBox::warning(this, "Seçim Yok", "Lütfen silmek istediğiniz satırı tablodan seçin.");
        return;
    }

    ui->tblKayitlar->removeRow(seciliSatir);
    kayitListesi.removeAt(seciliSatir);

    dosyayiGuncelle();
    ozetiGuncelle();
}

void MainWindow::dosyayiGuncelle()
{
    QFile dosya("takip_verileri.txt");

    if (dosya.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
    {
        QTextStream out(&dosya);
        for (const Kayit &k : kayitListesi)
        {
            out << k.tur << ";" << k.aciklama << ";" << k.deger << "\n";
        }
        dosya.close();
    }
}

void MainWindow::turDegisti(const QString &tur)
{
    if (tur == "Besin")
    {
        ui->txtAciklama->setPlaceholderText("Besin adı (örn: Haşlanmış yumurta)");
        ui->txtDeger->setPlaceholderText("Kalori (kcal)");
        ui->txtProtein->setEnabled(true);
        ui->txtProtein->setPlaceholderText("Protein (g)");
    }
    else
    {
        ui->txtAciklama->setPlaceholderText("Hareket adı (örn: Dambıl Omuz Press)");
        ui->txtDeger->setPlaceholderText("Set x Tekrar / Süre (örn: 3x12)");
        ui->txtProtein->clear();
        ui->txtProtein->setEnabled(false);
        ui->txtProtein->setPlaceholderText("Antrenmanda kullanılmaz");
    }
}