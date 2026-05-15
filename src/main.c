#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include "../common/utils.h"

// utils.c, producer.c ve consumer.c içindeki fonksiyonlarımızı tanıtıyoruz
extern Config parse_config(const char *filename);
extern void *producer_routine(void *arg);
extern void *consumer_routine(void *arg);
extern Config parse_config(const char *filename);
extern void *producer_routine(void *arg);
extern void *consumer_routine(void *arg);
extern void *monitor_routine(void *arg); // <-- BUNU EKLE

// A ve B tamponlarımız
BoundedBuffer buffer_A;
BoundedBuffer buffer_B;

int main()
{
    printf("--- Isletim Sistemleri Projesi Basliyor ---\n");

    // 1. Ayarları Oku
    Config app_config = parse_config("config.txt");
    printf("Config okundu. Buffer A: %d, Buffer B: %d kapasiteli.\n",
           app_config.buffer_A_size, app_config.buffer_B_size);
    printf("Calisma suresi (Runtime): %d saniye\n", app_config.runtime);

    // 2. Tamponları (Buffer) ve Kilitleri Başlat
    init_buffer(&buffer_A, app_config.buffer_A_size, 'A');
    init_buffer(&buffer_B, app_config.buffer_B_size, 'B');

    // 3. İş Parçacıklarını (Thread) Oluştur
    // Pthread kütüphanesi ile her bir görev için bir kimlik (ID) oluşturuyoruz
    pthread_t thread_ids[MAX_THREADS];

    printf("\n--- Threadler Calismaya Basliyor ---\n");
    for (int i = 0; i < app_config.thread_count; i++)
    {
        if (app_config.threads[i].type == 'P')
        {
            // Üretici thread oluştur
            pthread_create(&thread_ids[i], NULL, producer_routine, &app_config.threads[i]);
        }
        else if (app_config.threads[i].type == 'C')
        {
            // Tüketici thread oluştur
            pthread_create(&thread_ids[i], NULL, consumer_routine, &app_config.threads[i]);
        }
    }

    // Dedektif (Monitor) thread'ini başlatıyoruz
    pthread_t monitor_thread;
    pthread_create(&monitor_thread, NULL, monitor_routine, NULL); // <-- BUNU EKLE

    // 4. Config dosyasındaki süre (örn: 20 saniye) kadar bekle
    sleep(app_config.runtime);

    // 4. Config dosyasındaki süre (örn: 20 saniye) kadar bekle
    sleep(app_config.runtime);

    // 5. Süre doldu, programı bitir
    printf("\n--- Belirlenen %d saniyelik sure doldu! Sistemin fisi cekiliyor... ---\n", app_config.runtime);

    free_buffer(&buffer_A);
    free_buffer(&buffer_B);
    printf("Hafiza temizlendi. Program kapaniyor.\n");

    return 0;
}