#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../common/utils.h"

// main.c'de oluşturduğumuz global tamponlara buradan erişiyoruz
extern BoundedBuffer buffer_A;
extern BoundedBuffer buffer_B;

// Üretici (Producer) iş parçacığının yapacağı görev
void *producer_routine(void *arg)
{
    ThreadConfig *config = (ThreadConfig *)arg;

    // Hangi tampona yazacağını bul (A mı B mi?)
    BoundedBuffer *dest = (config->dest_buffer == 'A') ? &buffer_A : &buffer_B;

    int item = 1; // Üretilecek temsili veri

    // Şimdilik sonsuz döngü (Daha sonra t:20 süresi dolunca ana program bunları durduracak)
    while (1)
    {
        // 1. Üretim süresi kadar bekle (ms cinsinden geldiği için 1000 ile çarpıp mikrosaniyeye çeviriyoruz)
        usleep(config->interval * 1000);

        // 2. Tamponda BOŞ yer var mı diye bekle (Yoksa burada uyur)
        sem_wait(&dest->empty);

        // 3. Kritik bölgeye girmek için Mutex kilidini al
        pthread_mutex_lock(&dest->mutex);
        printf("Thread %s has Lock %c...\n", config->id, dest->name);

        // 4. Veriyi tampona ekle
        dest->data[dest->in] = item;
        dest->in = (dest->in + 1) % dest->size;
        dest->count++;

        // İşlem logu
        printf("--> Thread %s uretti: %d -> Tampon %c\n", config->id, item, dest->name);
        item++;

        // 5. Kritik bölgeden çık, Mutex kilidini bırak
        printf("Thread %s released Lock %c\n", config->id, dest->name);
        pthread_mutex_unlock(&dest->mutex);

        // 6. Tampondaki DOLU yer sayısını 1 artır (Tüketicilere haber ver)
        sem_post(&dest->full);
    }

    return NULL;
}