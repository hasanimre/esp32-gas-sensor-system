# esp32-gas-sensor-system

# Agrisafe Rot Spotter 🥬🔍

## 📌 Proje Hakkında
Agrisafe Rot Spotter, sebze ve meyvelerin bozulma ve çürüme sürecini erken aşamada tespit etmek amacıyla geliştirilmiş akıllı bir IoT sistemidir. Bu proje, depolama alanlarındaki ürünlerin yaydığı gaz emisyonlarını analiz ederek gıda israfını önlemeyi ve ürünlerin raf ömrünü optimize etmeyi hedefler.

## 🚀 Özellikler
* **Gerçek Zamanlı Çürüme Tespiti:** Ortamdaki gaz salınımlarının anlık olarak izlenmesi ve analiz edilmesi.
* **Erken Uyarı Mekanizması:** Kritik eşik değerleri aşıldığında sistemin uyarı vermesi.
* **Sanal Donanım Simülasyonu:** Wokwi platformu üzerinden fiziksel bileşenlere ihtiyaç duymadan tam simülasyon desteği.

## 🛠️ Kullanılan Donanımlar ve Araçlar
* **Mikrodenetleyici:** ESP32
* **Sensörler:** Gaz Sensörleri (Çürüme sırasında ortaya çıkan gazları algılamak için)
* **Geliştirme Ortamı:** Arduino IDE / C++
* **Simülasyon Platformu:** [Wokwi](https://wokwi.com)

## 📂 Devre Şeması ve Çalışma Mantığı
Aşağıda sistemin Wokwi üzerinde modellenmiş pin bağlantıları ve devre şeması yer almaktadır:

Gaz sensörlerinden alınan analog/dijital veriler ESP32 tarafından işlenir. Sebzelerin çürüme evresinde açığa çıkan gaz yoğunluğu arttıkça, sistem bu değişimi yakalar ve seri port üzerinden (veya entegre edilecek bir UI üzerinden) durum bildirimi yapar.

## 💻 Kurulum ve Çalıştırma
Projeyi kendi ortamınızda test etmek veya fiziksel olarak kurmak için aşağıdaki adımları izleyebilirsiniz:

1. Bu depoyu bilgisayarınıza klonlayın veya `.zip` olarak indirin.
2. `diagram.json` dosyasını kendi Wokwi projenize aktararak devre haritasını otomatik olarak oluşturun.
3. Kodu çalıştırabilmek için gereken kütüphanelerin (eğer varsa `libraries.txt` içindekiler) yüklü olduğundan emin olun.
4. Wokwi üzerinde simülasyonu başlatın ve gaz sensörü parametreleriyle oynayarak sistemin tepkilerini **Serial Monitor** (Seri Port Ekranı) üzerinden gözlemleyin.

*Bu proje, gömülü sistemler ve sensör teknolojileri kullanılarak tarımsal verimliliği artırmak amacıyla geliştirilmiştir.*
