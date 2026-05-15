# İşletim Sistemleri Projesi - Üretici ve Tüketici Problemi

**Hazırlayanlar:** Ayşe Dönmez, Ümit Ak, Burak Çalışgan
**Öğrenci No:** B251202350, B241202351, B251202351

## Proje Hakkında

Bu proje, İşletim Sistemleri dersi kapsamında "Sınırlı Tampon (Bounded Buffer)" problemini Çoklu İş Parçacığı (Multithreading) ve Senkronizasyon (Mutex, Semaphore) kilitleri kullanarak çözmeyi amaçlamaktadır. Proje, dinamik olarak yapılandırılabilen üretici (producer) ve tüketici (consumer) iş parçacıklarının güvenli bir şekilde aynı bellek alanlarına (A ve B tamponlarına) erişimini yönetir.

Ayrıca projede, sistemdeki kaynakların tükenmesi veya yönlendirme döngüleri (örn: A>B ve B>A) sonucu oluşabilecek **Kilitlenme (Deadlock)** durumlarını arka planda sürekli izleyen ve tespit eden bir "Monitor" iş parçacığı bulunmaktadır.

## Klasör Yapısı

Proje, istenilen standartlara uygun modüler bir yapıda tasarlanmıştır:

- `src/`: Ana program (`main.c`), üretici (`producer.c`), tüketici (`consumer.c`) ve deadlock dedektifine (`monitor.c`) ait kaynak kodları içerir.
- `common/`: Sistem genelinde kullanılan `struct` yapılarını, bellek yönetimi ve config okuma fonksiyonlarını barındıran `utils.c` ve `utils.h` dosyalarını içerir.
- `config.txt`: Sistemdeki tampon kapasitelerini, thread hızlarını ve çalışma senaryolarını belirleyen yapılandırma dosyasıdır.
- `Makefile`: Projenin Linux tabanlı sistemlerde tek tuşla derlenmesini sağlayan yapılandırma dosyasıdır.

## Derleme (Compilation) Talimatları

Proje standart C (C99/C11) kütüphaneleri ve POSIX (pthread) standartları ile yazılmıştır.

**Seçenek 1: Makefile ile Derleme (Linux/WSL Önerilen)**
Terminal veya komut satırında proje ana dizinine giderek şu komutu çalıştırmanız yeterlidir:

```bash
make
```
