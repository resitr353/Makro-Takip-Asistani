#pragma once

#include <QMainWindow>
#include <QList>

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

struct Kayit
{

    QString tur;
    QString aciklama;
    QString deger;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void kayitEkle();
    void kayitSil();
    void turDegisti(const QString &tur);

private:
    Ui::MainWindow *ui;
    QList<Kayit> kayitListesi;
    void verileriYukle();
    void dosyayaKaydet(const QString &tur, const QString &aciklama, const QString &deger);

    void ozetiGuncelle();
    void dosyayiGuncelle();
};
