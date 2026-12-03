# Makro-Takip-Asistani
C++ ve Qt 6 ile geliştirilmiş masaüstü kalori, protein ve antrenman takip uygulaması
<img width="982" height="668" alt="image" src="https://github.com/user-attachments/assets/daf7acf7-e80b-4ce1-8490-3877d1b58201" />

# Makro & Antrenman Takip Asistanı

C++ ve Qt 6 (Widgets) kullanılarak geliştirilmiş, günlük kalori, protein ve antrenman kayıtlarını yerel veritabanında saklayan modern koyu temalı (Dark Mode) masaüstü uygulaması.

## Özellikler
- **Dinamik Form Yapısı:** Seçilen kayıt türüne (`Besin` veya `Antrenman`) göre giriş alanlarını ve aktif/pasif durumlarını otomatik uyarlar.
- **Canlı Makro & Hedef Takibi:** `QRegularExpression` kullanarak girilen kayıtlardan kalori ve protein değerlerini otomatik ayrıştırır, günlük hedeflere kalan miktarı anlık hesaplar.
- **Kalıcı Veri Depolama:** Kayıt ekleme ve silme işlemlerini yerel `.txt` dosyasıyla senkronize tutar; uygulama kapatılıp açıldığında verileri korur.
- **Modern Koyu Tema (QSS):** Göz yormayan özel Qt Style Sheets (QSS) arayüz tasarımı.

## Kullanılan Teknolojiler
- **Dil:** C++17
- **Arayüz Çatısı:** Qt 6.11 (Qt Widgets, QSS)
- **Derleme Sistemi:** CMake & MinGW-w64
- **Düzenli İfadeler:** `QRegularExpression`

## Kurulum ve Çalıştırma
- **Hazır Windows Sürümü:** Sağ taraftaki **Releases / Yayınlar** bölümünden `.zip` paketini indirip klasöre çıkarttıktan sonra `TakipAsistani.exe` dosyasını kurulum gerektirmeden doğrudan çalıştırabilirsiniz.
- **Kaynak Koddan Derleme:** Projeyi Qt Creator veya CMake destekli bir IDE (VS Code vb.) ile açıp `CMakeLists.txt` üzerinden derleyebilirsiniz.
